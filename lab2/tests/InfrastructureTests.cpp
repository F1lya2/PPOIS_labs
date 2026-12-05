#include "Fixtures.h"
#include "TestSupport.h"
#include "exceptions/HallOvercrowdedException.h"
#include "exceptions/PropNotFoundException.h"
#include "exceptions/SeatNotAvailableException.h"
#include "infrastructure/MakeupRoom.h"
#include "infrastructure/Theater.h"
#include "operations/LightCue.h"
#include "operations/PropInventory.h"
#include "operations/SoundCue.h"
#include "operations/StageSetup.h"
#include "operations/Wardrobe.h"

void testHallAndVenue() {
    Hall hall = mainHall();
    CHECK(hall.getName() == "Main Hall" && hall.getCapacity() == 4);
    CHECK(hall.getSeats().size() == 3 && hall.availableSeatCount() == 3);
    CHECK(hall.countSeatsInCategory("Standard") == 2);
    CHECK(hall.countSeatsInCategory("Premium") == 1);
    THROWS(TheaterException, hall.addSeat(Seat(1, 1, "Standard")));
    THROWS(TheaterException, Seat(0, 1, "Standard"));
    THROWS(TheaterException, Hall("", 0));
    hall.addSeat(Seat(2, 2, "Premium"));
    const auto capacityError = THROWS(HallOvercrowdedException, hall.addSeat(Seat(3, 1, "Standard")));
    CHECK(capacityError.getCapacity() == 4 && capacityError.getSoldTickets() == 5);

    auto* seat = hall.findAvailableSeat(1);
    CHECK(seat && seat->matchesPosition(1, 1));
    seat->book();
    CHECK(hall.findSeat(1, 1)->getIsBooked());
    CHECK(hall.findAvailableSeat(1)->getNumber() == 2);
    CHECK(!hall.findSeat(4, 1) && !hall.findAvailableSeat(4));
    CHECK(seat->getRow() == 1);
    THROWS(SeatNotAvailableException, seat->book());
    const auto occupied = THROWS(SeatNotAvailableException, hall.reserveSeat(1, 1));
    CHECK(occupied.getSeatNumber() == 1 && occupied.getHallName() == "Main Hall");
    THROWS(SeatNotAvailableException, hall.releaseSeat(4, 1));
    hall.releaseSeat(1, 1);
    CHECK(!seat->getIsBooked());

    Theater venue("City", Address("Minsk", "Street", "1"), Stage(10, 8, true));
    THROWS(TheaterException, Theater("City", Address("Minsk", "", "1"), Stage(10, 8, true)));
    venue.addHall(hall);
    venue.addHall(Hall("Second Hall", 2));
    CHECK(venue.findHall("Main Hall").availableSeatCount() == 4);
    CHECK(venue.hasHallWithCapacity(4) && !venue.hasHallWithCapacity(5));
    CHECK(venue.getTotalCapacity() == 6);
    THROWS(TheaterException, venue.addHall(hall));
    THROWS(TheaterException, venue.findHall("Missing"));
    venue.hireEmployee(staff("Actor"));
    venue.hireEmployee(staff("Usher"));
    CHECK(venue.payrollForMonths(2, currencyCode) == Money(4000, currencyCode));
    venue.fireEmployeesByPosition("Actor");
    CHECK(venue.payrollForMonths(1, currencyCode) == Money(1000, currencyCode));
    THROWS(TheaterException, venue.payrollForMonths(-1, currencyCode));
    const Employee invalid(Name("No", "Contact"), showDate, ContactInfo("bad", ""), Money(1, currencyCode), showDate, "Actor");
    THROWS(TheaterException, venue.hireEmployee(invalid));
    venue.addExpense(45);
    THROWS(TheaterException, venue.addExpense(-1));
    CHECK(venue.getDailyExpenses() == 45);
    venue.prepareForShow();
    venue.triggerEmergencyEvacuation();
    const auto evacuation = THROWS(TheaterException, venue.prepareForShow());
    CHECK(evacuation.getContext() == "City");
    THROWS(TheaterException, venue.shutdownAfterShow());
    venue.resetAfterEvacuation();
    venue.prepareForShow();
    venue.shutdownAfterShow();
}

void testEquipment() {
    Stage stage(10, 8, true);
    CHECK(stage.getArea() == 80 && stage.canFit(10, 8) && !stage.canFit(11, 7));
    stage.openCurtain();
    CHECK(stage.getIsCurtainOpen());
    stage.closeCurtain();
    CHECK(!stage.getIsCurtainOpen());
    Stage noCurtain(10, 8, false);
    noCurtain.openCurtain();
    CHECK(!noCurtain.getIsCurtainOpen());
    THROWS(TheaterException, Stage(0, 8, true));

    LightningSystem lights;
    CHECK(!lights.isReadyForShow(0));
    lights.turnOn();
    CHECK(lights.getIntensity() == LightningSystem::maximumIntensity);
    lights.blackout();
    CHECK(!lights.isReadyForShow(1));
    THROWS(TheaterException, lights.setIntensity(101));
    const auto scene = openingScene();
    const LightCue cue(scene, 5, 40, "Blue");
    CHECK(cue.isDue(scene, 5) && !cue.isDue(Scene("Closing", 30, 2), 5));
    lights.turnOff();
    CHECK(!cue.applyTo(lights, scene, 4) && !lights.getIsOn());
    CHECK(cue.applyTo(lights, scene, 5) && lights.isReadyForShow(40));
    THROWS(TheaterException, LightCue(scene, 30, 40, "Blue"));

    SoundSystem sound;
    CHECK(!sound.canSupport(0));
    sound.turnOn();
    CHECK(sound.getVolume() == 50);
    const SoundCue audio(scene, 5, 60);
    CHECK(audio.isDue(scene, 5) && !audio.applyTo(sound, scene, 5));
    sound.addMicrophones(2);
    CHECK(!audio.applyTo(sound, scene, 4));
    CHECK(audio.applyTo(sound, scene, 5) && sound.getVolume() == 60);
    sound.mute();
    CHECK(sound.getVolume() == 0);
    sound.turnOff();
    CHECK(!sound.canSupport(1));
    THROWS(TheaterException, sound.setVolume(-1));
    THROWS(TheaterException, sound.addMicrophones(0));
    THROWS(TheaterException, SoundCue(scene, 0, 101));

    MakeupRoom room(12, 3);
    CHECK(room.getRoomNumber() == 12 && room.canAccommodate(3) && !room.canAccommodate(4));
    room.reserveFor(3);
    CHECK(room.getIsOccupied() && !room.canAccommodate(1));
    THROWS(TheaterException, room.occupy());
    room.free();
    room.occupy();
    CHECK(room.getIsOccupied());
    THROWS(TheaterException, MakeupRoom(12, 0));
}

void testStageInventory() {
    Prop prop("Sword", "Wood");
    CHECK(prop.getName() == "Sword" && prop.getInfo().find("Wood") != std::string::npos);
    prop.movetTo("Main stage");
    CHECK(prop.isAt("Main stage"));
    prop.returnToStorage();
    CHECK(prop.isAt("Склад"));
    THROWS(TheaterException, prop.moveTo(""));
    THROWS(TheaterException, Prop("", "Wood"));
    PropInventory stock("Props Room", 2);
    stock.registerProp(prop);
    THROWS(TheaterException, stock.registerProp(prop));
    CHECK(stock.countInStorage() == 1);
    stock.dispatch("Sword", "Main Stage");
    CHECK(stock.countInStorage() == 0);
    THROWS(TheaterException, stock.dispatch("Sword", "Second Stage"));
    stock.receive("Sword");
    CHECK(stock.countInStorage() == 1);
    const auto missing = THROWS(PropNotFoundException, stock.receive("Shield"));
    CHECK(missing.getPropName() == "Shield");
    THROWS(TheaterException, PropInventory("Store", 0));

    Costume costume("Captain", "M");
    CHECK(costume.getCharacterName() == "Captain" && costume.fits("M") && !costume.fits("XL"));
    costume.markAsDamaged();
    CHECK(costume.getIsDamage() && !costume.fits("M"));
    Wardrobe wardrobe("Main", 1);
    wardrobe.store(costume);
    const Role role("Captain", "Lead", 18);
    CHECK(!wardrobe.selectFor(performer(), role));
    CHECK(wardrobe.repairAll() == 1 && wardrobe.repairAll() == 0);
    CHECK(wardrobe.selectFor(performer(), role));
    THROWS(TheaterException, wardrobe.store(costume));
    THROWS(TheaterException, Wardrobe("", 1));

    Scenery scenery("Gate", 60);
    CHECK(scenery.getWeight() == 60 && !scenery.isSetFor("Opening"));
    scenery.setScene("Closing");
    CHECK(scenery.getSceneName() == "Closing" && scenery.isSetFor("Closing"));
    CHECK(scenery.canBeHandledBy(3, 20) && !scenery.canBeHandledBy(2, 20));
    THROWS(TheaterException, Scenery("Gate", -1));
    StageSetup setup(Stage(10, 8, true), 3, 20);
    const auto scene = openingScene();
    setup.install(scene, scenery, 10, 8);
    THROWS(TheaterException, setup.install(scene, scenery, 11, 8));
    CHECK(setup.weightFor(scene) == 60);
    CHECK(setup.weightFor(Scene("Closing", 25, 0)) == 0);
    CHECK(setup.strike(scene) == 1 && setup.strike(scene) == 0);
    THROWS(TheaterException, StageSetup(Stage(10, 8, true), 0, 20));
}
