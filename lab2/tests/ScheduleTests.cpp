#include "Fixtures.h"
#include "TestSupport.h"
#include "exceptions/InvalidPerformanceStateException.h"
#include "exceptions/PerformanceCancelledException.h"
#include "exceptions/ScheduleConflictException.h"
#include "operations/Shift.h"
#include "schedule/Repertoire.h"
#include "schedule/Season.h"
#include "schedule/TourStop.h"

void testTimeSlotsAndSchedule() {
    const TimeSlot evening(showDate, 1080, 100);
    const TimeSlot overlapping(showDate, 1100, 100);
    const TimeSlot adjacent(showDate, 1180, 100);
    CHECK(evening.endMinute() == 1180);
    CHECK(evening.overlaps(overlapping) && !evening.overlaps(adjacent));
    CHECK(evening.contains(1080) && !evening.contains(1180));
    CHECK(evening.startsBefore(overlapping));
    CHECK(!evening.startsBefore(TimeSlot(purchaseDate, 1200, 70)));
    THROWS(TheaterException, TimeSlot(showDate, 1440, 1));
    THROWS(TheaterException, TimeSlot(showDate, 1439, 2));

    Schedule schedule("City Theater");
    const auto production = play();
    const auto hall = mainHall();
    const Money price(25, currencyCode);
    const int eveningId = schedule.add(production, hall, evening, price);
    THROWS(ScheduleConflictException, schedule.add(production, hall, overlapping, price));
    const int todayId = schedule.add(production, hall, TimeSlot(purchaseDate, 730, 60), price);
    CHECK(todayId == eveningId + 1);
    const int adjacentId = schedule.add(production, hall, adjacent, price);
    const auto program = schedule.agenda();
    CHECK(program.size() == 3 && program.front()->getId() == todayId && program.back()->getId() == adjacentId);
    THROWS(TheaterException, schedule.find(99));
    THROWS(TheaterException, schedule.add(play(false), hall, TimeSlot(showDate, 1200, 110), price));
    THROWS(TheaterException, schedule.add(production, hall, TimeSlot(showDate, 1200, 39), price));
    THROWS(TheaterException, schedule.add(production, Hall("Empty", 5), TimeSlot(showDate, 1200, 80), price));
    THROWS(TheaterException, Performance(0, production, hall, evening, price));

    auto& show = schedule.find(eveningId);
    THROWS(InvalidPerformanceStateException, show.finish());
    THROWS(InvalidPerformanceStateException, show.cancel(""));
    show.start();
    CHECK(show.isRunning() && !show.canCancel());
    THROWS(InvalidPerformanceStateException, show.start());
    CHECK(schedule.cancelOn(showDate, "Snow") == 1);
    THROWS(TheaterException, schedule.cancelOn(showDate, ""));
    auto& cancelled = schedule.find(adjacentId);
    CHECK(cancelled.isCancelled());
    const auto error = THROWS(PerformanceCancelledException, cancelled.start());
    CHECK(error.getPerformanceName() == production.getTitle() && error.getReason() == "Snow");
    CHECK(schedule.add(production, hall, adjacent, price) == adjacentId + 1);
    show.finish();
    CHECK(!show.isRunning());
    THROWS(InvalidPerformanceStateException, show.finish());
}

void testRepertoireAndSeason() {
    const auto show = play();
    Repertoire repertoire("City", 2);
    THROWS(TheaterException, repertoire.add(play(false)));
    repertoire.add(show);
    THROWS(TheaterException, repertoire.add(show));
    CHECK(repertoire.search("Drama").size() == 1 && repertoire.search("Comedy").empty());
    CHECK(repertoire.retire(show.getTitle()) && !repertoire.retire(show.getTitle()));
    THROWS(TheaterException, Repertoire("Small", 0));

    Schedule schedule("City");
    const auto hall = mainHall();
    const Money price(25, currencyCode);
    schedule.add(show, hall, TimeSlot(purchaseDate, 730, 60), price);
    const int closing = schedule.add(show, hall, TimeSlot(showDate, 900, 60), price);
    const Season season("Spring", purchaseDate, showDate, 2);
    CHECK(season.covers(purchaseDate) && season.covers(showDate) && !season.covers(Date(16, 4, 2026)));
    CHECK(season.meetsTarget(schedule));
    schedule.find(closing).cancel("Repairs");
    CHECK(season.countShowings(schedule) == 1 && !season.meetsTarget(schedule));
    THROWS(TheaterException, Season("Bad calendar", showDate, purchaseDate, 2));
}

void testTourAndShifts() {
    const auto production = play();
    const auto hall = mainHall();
    const Address home("Minsk", "Stage St", "1");
    const TourStop stop(Address("Brest", "Stage St", "2"), hall, showDate, 90);
    CHECK(stop.accepts(home, production, 3));
    CHECK(!stop.accepts(home, production, 4) && !stop.accepts(Address("Brest", "Stage St", "1"), production, 3));
    CHECK(!stop.accepts(home, play(false), 3));
    CHECK(stop.travelCostPerViewer(3) == 30);
    THROWS(TheaterException, stop.travelCostPerViewer(0));
    THROWS(TheaterException, TourStop(Address("Brest", "", "2"), hall, showDate, 90));

    const TimeSlot time(showDate, 700, 120);
    Shift shift(time, "Usher", 2);
    CHECK(shift.shortage() == 2 && !shift.canOpenAt(700));
    THROWS(TheaterException, shift.assign(staff("Actor")));
    shift.assign(staff("Usher", "usher1@example.org"));
    THROWS(TheaterException, shift.assign(staff("Usher", "usher1@example.org")));
    THROWS(TheaterException, shift.assign(staff("Usher", "invalid")));
    CHECK(shift.shortage() == 1);
    shift.assign(staff("Usher", "usher2@example.org"));
    CHECK(shift.shortage() == 0 && shift.canOpenAt(700) && !shift.canOpenAt(820));
    THROWS(TheaterException, Shift(time, "", 0));
}
