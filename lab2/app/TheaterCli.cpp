#include "TheaterCli.h"
#include "exceptions/InvalidDiscountException.h"
#include "operations/AttendanceReport.h"
#include "sales/SalesReport.h"
#include <charconv>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
constexpr const char* venueName = "City Theater";
constexpr const char* hallName = "Main Hall";
constexpr const char* currency = "BYN";
constexpr const char* customerEmail = "visitor@example.org";
constexpr const char* demoPromo = "STAGE";
constexpr int demoRows = 2;
constexpr int seatsPerRow = 3;
constexpr int showHour = 18;
constexpr int minutesPerHour = 60;
constexpr int hoursPerDay = 24;
constexpr int audienceAge = 16;
constexpr int leadActorAge = 18;
constexpr double startingBalance = 120;
constexpr double seatPrice = 25;
constexpr double promoPercent = 20;
const Date demoDate(15, 1, 2027);

Theater demoTheater() {
    Theater theater(venueName, Address("Minsk", "Theater Street", "1"), Stage(10, 8, true));
    Hall hall(hallName, demoRows * seatsPerRow);
    for (int row = 1; row <= demoRows; ++row) {
        for (int seat = 1; seat <= seatsPerRow; ++seat) {
            hall.addSeat(Seat(row, seat, "Standard"));
        }
    }
    theater.addHall(hall);
    return theater;
}

constexpr const char* productionTitle = "Hamlet";
constexpr const char* storage = "Storage";
constexpr int sceneMinutes = 45;
constexpr int rehearsalTarget = 90;
constexpr std::size_t inventoryCapacity = 24;
const Genre tragedy("Tragedy", "Classical theater");

Employee demoEmployee(const std::string& first, const std::string& last, int year, const std::string& position, int salary) {
    return Employee(Name(first, last), Date(1, 1, year), ContactInfo("", "staff@example.org"),
                    Money(salary, currency), Date(1, 1, 2020), position);
}

std::map<std::string, Actor> demoActors() {
    return {{"A1", Actor("A1", demoEmployee("Alex", "Brown", 1995, "Actor", 1000), "M")},
            {"A2", Actor("A2", demoEmployee("Jamie", "Stone", 1997, "Actor", 1000), "S")},
            {"A3", Actor("A3", demoEmployee("Taylor", "Reed", 1990, "Actor", 1000), "L")}};
}

std::map<std::string, Role> demoRoles() {
    return {{"Hamlet", Role("Hamlet", "Prince of Denmark", leadActorAge)},
            {"Ophelia", Role("Ophelia", "Daughter of Polonius", leadActorAge)},
            {"Claudius", Role("Claudius", "King of Denmark", leadActorAge)}};
}

Script demoScript() {
    Script script(Name("William", "Shakespeare"), 10, 1);
    Scene ghost("The ghost", sceneMinutes, 1);
    ghost.requireProp(Prop("Lantern", "metal"));
    script.appendScene(ghost);
    Scene duel("The duel", sceneMinutes, 1);
    duel.requireProp(Prop("Sword", "wood"));
    script.appendScene(duel);
    return script;
}

Production demoProduction(const Director& director, const std::map<std::string, Actor>& actors,
                          const std::map<std::string, Role>& roles) {
    Cast cast(productionTitle, demoDate);
    director.assignActor(cast, roles.at("Hamlet"), actors.at("A1"), demoDate);
    director.assignActor(cast, roles.at("Ophelia"), actors.at("A2"), demoDate);
    director.assignActor(cast, roles.at("Claudius"), actors.at("A3"), demoDate);
    Production production(productionTitle, tragedy, AgeRestriction(audienceAge), demoScript(), cast);
    production.publish(demoDate);
    return production;
}

void requireEnd(std::istream& args) {
    std::string extra;
    if (args >> extra) throw std::invalid_argument("Too many arguments.");
}

int requireInt(std::istream& args) {
    std::string token;
    if (!(args >> token)) throw std::invalid_argument("Expected an integer argument.");
    int value = 0;
    const char* end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) throw std::invalid_argument("Expected an integer argument.");
    return value;
}

int readId(std::istream& args) {
    const int id = requireInt(args);
    requireEnd(args);
    return id;
}

void printTime(std::ostream& output, int minute) {
    const char previousFill = output.fill('0');
    output << std::setw(2) << minute / minutesPerHour << ':' << std::setw(2) << minute % minutesPerHour;
    output.fill(previousFill);
}

const char* statusOf(const Performance& show) {
    if (show.isCancelled()) return "cancelled";
    if (show.isRunning()) return "running";
    return show.canCancel() ? "scheduled" : "finished";
}

Date readDate(std::istream& args) {
    const int day = requireInt(args);
    const int month = requireInt(args);
    const int year = requireInt(args);
    return Date(day, month, year);
}

std::string readText(std::istream& args) {
    std::string value;
    if (!(args >> std::quoted(value)) || value.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Expected a name or other text argument.");
    }
    return value;
}

TimeSlot readSlot(std::istream& args, int duration) {
    const Date date = readDate(args);
    const int hour = requireInt(args);
    const int minute = requireInt(args);
    requireEnd(args);
    if (hour < 0 || hour >= hoursPerDay || minute < 0 || minute >= minutesPerHour) {
        throw std::invalid_argument("Enter a time from 00:00 to 23:59.");
    }
    if (date < demoDate) throw std::invalid_argument("The date precedes the demonstration date.");
    return TimeSlot(date, hour * minutesPerHour + minute, duration);
}

std::optional<Discount> readPromotion(std::istream& args) {
    std::string code;
    if (!(args >> code)) return std::nullopt;
    requireEnd(args);
    if (code != demoPromo) throw InvalidDiscountException(code);
    return Discount(demoPromo, promoPercent, demoDate);
}
}

TheaterCli::TheaterCli()
    : theater(demoTheater()), actors(demoActors()), roles(demoRoles()),
      director(demoEmployee("Robin", "Green", 1985, "Director", 1200), tragedy),
      production(demoProduction(director, actors, roles)), wardrobe("Wardrobe", inventoryCapacity),
      rehearsals(productionTitle, rehearsalTarget), props(storage, inventoryCapacity), boxOffice(venueName),
      spectator(Name("Sam", "White"), Date(1, 1, 2000), ContactInfo("", customerEmail)),
      wallet(customerEmail, Money(startingBalance, currency)) {
    for (const auto& entry : actors) theater.hireEmployee(entry.second.getEmployee());
    theater.hireEmployee(demoEmployee("Robin", "Green", 1985, "Director", 1200));
    wardrobe.store(Costume("Ophelia", "S"));
    wardrobe.store(Costume("Claudius", "L"));
    wardrobe.damage("Claudius", "L");
    props.registerProp(Prop("Lantern", "metal"));
    props.registerProp(Prop("Sword", "wood"));
    const auto& hall = theater.findHall(hallName);
    const TimeSlot slot(demoDate, showHour * minutesPerHour, production.requiredMinutes());
    boxOffice.getSchedule().add(production, hall, slot, Money(seatPrice, currency));
}

void TheaterCli::run(std::istream& input, std::ostream& output) {
    output << venueName << " (simulation date: " << demoDate.toString() << ")\n";
    std::istringstream noArgs;
    showMenu(noArgs, output);
    std::string line;
    while (output << "> " && std::getline(input, line)) {
        if (!execute(line, output)) return;
    }
}

bool TheaterCli::execute(const std::string& line, std::ostream& output) {
    std::istringstream args(line);
    std::string name;
    if (!(args >> name)) return true;
    try {
        if (name == "quit") {
            requireEnd(args);
            return false;
        }
        const Command command = commandFor(name);
        (this->*command)(args, output);
    } catch (const std::exception& error) {
        output << "Error: " << error.what() << '\n';
    }
    return true;
}

const std::vector<TheaterCli::MenuEntry>& TheaterCli::menu() {
    static const std::vector<MenuEntry> commands{
        {"REPERTOIRE AND SCHEDULE", "program", "", &TheaterCli::showProgram},
        {"REPERTOIRE AND SCHEDULE", "schedule", "DAY MONTH YEAR H M", &TheaterCli::addPerformance},
        {"REPERTOIRE AND SCHEDULE", "start", "SHOW", &TheaterCli::startPerformance},
        {"REPERTOIRE AND SCHEDULE", "finish", "SHOW", &TheaterCli::finishPerformance},
        {"REPERTOIRE AND SCHEDULE", "cancel", "SHOW REASON", &TheaterCli::cancelPerformance},
        {"TICKETS AND BOX OFFICE", "seats", "SHOW", &TheaterCli::showSeats},
        {"TICKETS AND BOX OFFICE", "buy", "SHOW ROW SEAT [PROMO]", &TheaterCli::buyTicket},
        {"TICKETS AND BOX OFFICE", "refund", "TICKET", &TheaterCli::refundTicket},
        {"TICKETS AND BOX OFFICE", "admit", "TICKET", &TheaterCli::admitSpectator},
        {"TICKETS AND BOX OFFICE", "balance", "", &TheaterCli::showBalance},
        {"ACTORS AND PRODUCTIONS", "actors", "", &TheaterCli::showActors},
        {"ACTORS AND PRODUCTIONS", "actor", "ACTOR [DAY MONTH YEAR]", &TheaterCli::showActor},
        {"ACTORS AND PRODUCTIONS", "unavailable", "ACTOR DAY MONTH YEAR", &TheaterCli::markUnavailable},
        {"ACTORS AND PRODUCTIONS", "available", "ACTOR DAY MONTH YEAR", &TheaterCli::markAvailable},
        {"ACTORS AND PRODUCTIONS", "cast", "", &TheaterCli::showCast},
        {"ACTORS AND PRODUCTIONS", "assign", "ACTOR ROLE", &TheaterCli::assignActor},
        {"COSTUMES AND PROPS", "wardrobe", "", &TheaterCli::showWardrobe},
        {"COSTUMES AND PROPS", "costume-add", "ROLE SIZE", &TheaterCli::addCostume},
        {"COSTUMES AND PROPS", "costume-select", "ACTOR ROLE", &TheaterCli::selectCostume},
        {"COSTUMES AND PROPS", "costume-damage", "ROLE SIZE", &TheaterCli::damageCostume},
        {"COSTUMES AND PROPS", "costume-repair", "", &TheaterCli::repairCostumes},
        {"COSTUMES AND PROPS", "props", "", &TheaterCli::showProps},
        {"COSTUMES AND PROPS", "prop-add", "NAME MATERIAL", &TheaterCli::addProp},
        {"COSTUMES AND PROPS", "prop-move", "NAME LOCATION", &TheaterCli::moveProp},
        {"COSTUMES AND PROPS", "prop-use", "SCENE LOCATION", &TheaterCli::checkProps},
        {"REHEARSALS", "rehearsals", "", &TheaterCli::showRehearsals},
        {"REHEARSALS", "rehearsal-add", "SCENE DAY MONTH YEAR H M", &TheaterCli::addRehearsal},
        {"REHEARSALS", "rehearsal-invite", "REHEARSAL ACTOR", &TheaterCli::inviteActor},
        {"REHEARSALS", "rehearsal-finish", "REHEARSAL", &TheaterCli::finishRehearsal},
        {"THEATER MANAGEMENT", "staff", "", &TheaterCli::showStaff},
        {"THEATER MANAGEMENT", "theater", "", &TheaterCli::showTheater},
        {"THEATER MANAGEMENT", "equipment", "", &TheaterCli::showEquipment},
        {"THEATER MANAGEMENT", "evacuate", "", &TheaterCli::evacuate},
        {"THEATER MANAGEMENT", "reset", "", &TheaterCli::resetTheater},
        {"REPORTS", "report", "SHOW", &TheaterCli::showReport},
        {"REPORTS", "rehearsal-report", "", &TheaterCli::rehearsalReport},
        {"HELP", "help", "", &TheaterCli::showMenu},
    };
    return commands;
}

TheaterCli::Command TheaterCli::commandFor(const std::string& name) {
    for (const auto& entry : menu()) {
        if (std::get<1>(entry) == name) return std::get<3>(entry);
    }
    throw std::invalid_argument("Unknown command. Type help.");
}

void TheaterCli::showMenu(std::istream& args, std::ostream& output) {
    requireEnd(args);
    std::string section;
    for (const auto& entry : menu()) {
        const auto& [group, command, syntax, handler] = entry;
        if (section != group) {
            section = group;
            output << '\n' << section << '\n';
        }
        output << "  " << command;
        if (*syntax) output << ' ' << syntax;
        output << '\n';
    }
    output << "  quit\nQuote names with spaces. Demo promo: " << demoPromo << '\n';
}

void TheaterCli::showProgram(std::istream& args, std::ostream& output) {
    requireEnd(args);
    const auto& schedule = boxOffice.getSchedule();
    for (const auto* show : schedule.agenda()) {
        const auto& slot = show->getSlot();
        output << '#' << show->getId() << ' ' << show->getTitle() << ' ' << slot.getDate().toString() << ' ';
        printTime(output, slot.getStartMinute());
        output << " (" << statusOf(*show) << ")\n";
    }
}

void TheaterCli::addPerformance(std::istream& args, std::ostream& output) {
    const TimeSlot slot = readSlot(args, production.requiredMinutes());
    const auto& hall = theater.findHall(hallName);
    auto& schedule = boxOffice.getSchedule();
    const int id = schedule.add(production, hall, slot, Money(seatPrice, currency));
    output << "Scheduled showing #" << id << '\n';
}

void TheaterCli::showSeats(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    const auto& show = boxOffice.getSchedule().find(id);
    const auto& hall = show.getHall();
    for (const auto& seat : hall.getSeats()) {
        output << "Row " << seat.getRow() << ", seat " << seat.getNumber() << ": "
               << (seat.getIsBooked() ? "sold" : "available") << '\n';
    }
}

void TheaterCli::buyTicket(std::istream& args, std::ostream& output) {
    const int showId = requireInt(args);
    const int row = requireInt(args);
    const int seat = requireInt(args);
    const auto promotion = readPromotion(args);
    const Booking booking(showId, row, seat, promotion);
    const int id = boxOffice.sell(booking, spectator, wallet, demoDate);
    const auto& ticket = boxOffice.findTicket(id);
    output << "Ticket #" << id << " purchased for " << ticket.getPrice() << '\n';
}

void TheaterCli::refundTicket(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    boxOffice.refund(id, wallet);
    output << "Ticket #" << id << " refunded. Balance: " << wallet.getBalance() << '\n';
}

void TheaterCli::startPerformance(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    auto& show = boxOffice.getSchedule().find(id);
    if (theater.isEvacuating()) throw std::logic_error("Reset the evacuation before starting a showing.");
    for (const auto* scheduled : boxOffice.getSchedule().agenda()) {
        if (scheduled->isRunning()) throw std::logic_error("A showing is already running.");
    }
    if (!production.isReadyOn(show.getSlot().getDate())) throw std::logic_error("Cast is unavailable on the show date.");
    show.start();
    theater.prepareForShow();
    output << "Showing #" << id << " started\n";
}

void TheaterCli::admitSpectator(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    boxOffice.admit(id);
    output << "Ticket #" << id << " admitted\n";
}

void TheaterCli::finishPerformance(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    auto& show = boxOffice.getSchedule().find(id);
    show.finish();
    theater.shutdownAfterShow();
    output << "Showing #" << id << " finished\n";
}

void TheaterCli::cancelPerformance(std::istream& args, std::ostream& output) {
    const int id = requireInt(args);
    std::string reason;
    std::getline(args >> std::ws, reason);
    auto& show = boxOffice.getSchedule().find(id);
    show.cancel(reason);
    output << "Showing #" << id << " cancelled\n";
}

void TheaterCli::showReport(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    const auto& show = boxOffice.getSchedule().find(id);
    SalesReport sales(show);
    AttendanceReport attendance(show);
    sales.refresh(boxOffice);
    attendance.refresh(boxOffice);
    output << "Sold: " << sales.getSoldTickets() << ", revenue: " << sales.getRevenue()
           << ", admitted: " << attendance.getAdmissions()
           << ", occupancy: " << attendance.occupancyPercent() << "%\n";
}

void TheaterCli::showBalance(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << "Balance: " << wallet.getBalance() << '\n';
}

namespace {
std::string displayPerson(const Employee& employee) {
    const auto& name = employee.getName();
    return name.getFirstName() + " " + name.getLastName();
}

const char* onOff(bool enabled) { return enabled ? "on" : "off"; }
}

Actor& TheaterCli::findActor(const std::string& id) {
    const auto found = actors.find(id);
    if (found == actors.end()) throw std::invalid_argument("Unknown actor: " + id);
    return found->second;
}

const Role& TheaterCli::findRole(const std::string& name) const {
    const auto found = roles.find(name);
    if (found == roles.end()) throw std::invalid_argument("Unknown role: " + name);
    return found->second;
}

void TheaterCli::showActors(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << "Actors on " << demoDate.toString() << ":\n";
    for (const auto& [id, actor] : actors) {
        output << id << " | " << displayPerson(actor.getEmployee()) << " | size " << actor.getCostumeSize()
               << " | " << (actor.isAvailable(demoDate) ? "Available" : "Unavailable") << '\n';
    }
}

void TheaterCli::showActor(std::istream& args, std::ostream& output) {
    const auto& actor = findActor(readText(args));
    args >> std::ws;
    const Date date = args.eof() ? demoDate : readDate(args);
    requireEnd(args);
    const auto& employee = actor.getEmployee();
    output << "ID: " << actor.getId() << "\nName: " << displayPerson(employee)
           << "\nCostume size: " << actor.getCostumeSize() << "\nAge on " << date.toString()
           << ": " << employee.ageOn(date) << "\nStatus: "
           << (actor.isAvailable(date) ? "Available" : "Unavailable") << '\n';
}

void TheaterCli::changeAvailability(std::istream& args, std::ostream& output, bool available) {
    auto& actor = findActor(readText(args));
    const Date date = readDate(args);
    requireEnd(args);
    if (available) actor.restoreAvailability(date);
    else actor.markUnavailable(date);
    production.getCast().updateActor(actor);
    output << "Actor " << actor.getId() << " is " << (available ? "available" : "unavailable")
           << " on " << date.toString() << ".\n";
}

void TheaterCli::markUnavailable(std::istream& args, std::ostream& output) {
    changeAvailability(args, output, false);
}

void TheaterCli::markAvailable(std::istream& args, std::ostream& output) {
    changeAvailability(args, output, true);
}

void TheaterCli::showCast(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << "Production: " << production.getTitle() << '\n';
    for (const auto& [role, actor] : production.getCast().getAssignments()) {
        output << role << " -> " << displayPerson(actor.getEmployee()) << " (" << actor.getId() << ")\n";
    }
}

void TheaterCli::assignActor(std::istream& args, std::ostream& output) {
    const auto& actor = findActor(readText(args));
    const auto& role = findRole(readText(args));
    requireEnd(args);
    auto proposed = production.getCast();
    proposed.unassign(role.getName());
    director.assignActor(proposed, role, actor, demoDate);
    production.getCast() = std::move(proposed);
    output << role.getName() << " -> " << displayPerson(actor.getEmployee()) << " (" << actor.getId() << ")\n";
}

void TheaterCli::showWardrobe(std::istream& args, std::ostream& output) {
    requireEnd(args);
    for (const auto& costume : wardrobe.getCostumes()) {
        output << costume.getCharacterName() << ", " << costume.getSize()
               << " - " << (costume.getIsDamage() ? "Damaged" : "Available") << '\n';
    }
}

void TheaterCli::addCostume(std::istream& args, std::ostream& output) {
    const auto& role = findRole(readText(args));
    const auto size = readText(args);
    requireEnd(args);
    wardrobe.store(Costume(role.getName(), size));
    output << "Costume added.\n";
}

void TheaterCli::selectCostume(std::istream& args, std::ostream& output) {
    const auto& actor = findActor(readText(args));
    const auto& role = findRole(readText(args));
    requireEnd(args);
    const auto* costume = wardrobe.selectFor(actor, role);
    if (!costume) throw std::logic_error("No undamaged costume matches this role and actor size.");
    output << "Costume selected: " << costume->getCharacterName() << ", " << costume->getSize()
           << "\nActor: " << displayPerson(actor.getEmployee()) << '\n';
}

void TheaterCli::damageCostume(std::istream& args, std::ostream& output) {
    const auto& role = findRole(readText(args));
    const auto size = readText(args);
    requireEnd(args);
    if (!wardrobe.damage(role.getName(), size)) throw std::logic_error("No undamaged costume matches this role and size.");
    output << "Costume marked damaged.\n";
}

void TheaterCli::repairCostumes(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << "Costumes repaired: " << wardrobe.repairAll() << '\n';
}

void TheaterCli::showProps(std::istream& args, std::ostream& output) {
    requireEnd(args);
    for (const auto& entry : props.getProps()) output << entry.second.getInfo() << '\n';
    output << "Items in storage (" << storage << "): " << props.countInStorage() << '\n';
    for (const auto& scene : production.getScript().getScenes()) {
        output << scene.getTitle() << " requires:";
        for (const auto& name : scene.getRequiredPropNames()) output << ' ' << name;
        output << '\n';
    }
}

void TheaterCli::addProp(std::istream& args, std::ostream& output) {
    const auto name = readText(args);
    const auto material = readText(args);
    requireEnd(args);
    props.registerProp(Prop(name, material));
    output << "Prop added: " << name << "\n";
}

void TheaterCli::moveProp(std::istream& args, std::ostream& output) {
    const auto name = readText(args);
    const auto location = readText(args);
    requireEnd(args);
    if (location == storage) props.receive(name);
    else if (props.isAt(name, storage)) props.dispatch(name, location);
    else props.move(name, location);
    output << name << " moved to " << location << ".\n";
}

void TheaterCli::checkProps(std::istream& args, std::ostream& output) {
    const auto& scene = production.getScript().findScene(readText(args));
    const auto location = readText(args);
    requireEnd(args);
    const bool ready = scene.hasPropsAt(props, location);
    output << scene.getTitle() << " at " << location << ": " << (ready ? "props ready" : "props missing") << '\n';
}

void TheaterCli::showRehearsals(std::istream& args, std::ostream& output) {
    requireEnd(args);
    const auto& plan = rehearsals.getRehearsals();
    if (plan.empty()) output << "No rehearsals scheduled.\n";
    for (std::size_t index = 0; index < plan.size(); ++index) {
        const auto& rehearsal = plan[index];
        const auto& slot = rehearsal.getSlot();
        output << '#' << index + 1 << ' ' << rehearsal.getSceneTitle() << ' ' << slot.getDate().toString() << ' ';
        printTime(output, slot.getStartMinute());
        output << " (" << (rehearsal.creditedMinutes() ? "finished" : "scheduled") << ") Actors:";
        for (const auto& actor : rehearsal.getParticipants()) output << ' ' << actor.getId();
        output << '\n';
    }
    output << "Scenes:";
    for (const auto& scene : production.getScript().getScenes()) output << " \"" << scene.getTitle() << '"';
    output << '\n';
}

void TheaterCli::addRehearsal(std::istream& args, std::ostream& output) {
    const auto& scene = production.getScript().findScene(readText(args));
    const auto slot = readSlot(args, scene.getDuration());
    rehearsals.add(Rehearsal(scene, slot));
    output << "Scheduled rehearsal #" << rehearsals.getRehearsals().size() << '\n';
}

void TheaterCli::inviteActor(std::istream& args, std::ostream& output) {
    const int id = requireInt(args);
    const auto& actor = findActor(readText(args));
    requireEnd(args);
    rehearsals.at(id).invite(actor);
    output << "Actor " << actor.getId() << " invited to rehearsal #" << id << '\n';
}

void TheaterCli::finishRehearsal(std::istream& args, std::ostream& output) {
    const int id = readId(args);
    const auto& rehearsal = rehearsals.at(id);
    const auto& slot = rehearsal.getSlot();
    for (const auto& participant : rehearsal.getParticipants()) {
        if (!findActor(participant.getId()).isAvailable(slot.getDate())) {
            throw std::logic_error("Rehearsal participant is unavailable: " + participant.getId());
        }
    }
    rehearsals.completeOn(slot, director);
    output << "Rehearsal #" << id << " finished\n";
}

void TheaterCli::rehearsalReport(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << "Completed rehearsals: " << director.getAccreditedRehearsals()
           << "\nRemaining rehearsal minutes: " << rehearsals.remainingMinutes() << '\n';
}

void TheaterCli::showStaff(std::istream& args, std::ostream& output) {
    requireEnd(args);
    for (const auto& employee : theater.getStaff()) {
        output << displayPerson(employee) << " - " << employee.getPosition() << '\n';
    }
}

void TheaterCli::showTheater(std::istream& args, std::ostream& output) {
    requireEnd(args);
    output << theater.getName() << " | " << theater.getAddress().getFullAddress()
           << "\nCapacity: " << theater.getTotalCapacity() << "\nMode: "
           << (theater.isEvacuating() ? "evacuation" : "normal") << '\n';
}

void TheaterCli::showEquipment(std::istream& args, std::ostream& output) {
    requireEnd(args);
    const auto& light = theater.getLighting();
    const auto& sound = theater.getSound();
    output << "Lights: " << onOff(light.getIsOn()) << " (" << light.getIntensity() << "%)"
           << "\nSound: " << onOff(sound.getIsOn()) << " (" << sound.getVolume() << "%)\n";
}

void TheaterCli::evacuate(std::istream& args, std::ostream& output) {
    requireEnd(args);
    auto& schedule = boxOffice.getSchedule();
    for (const auto* show : schedule.agenda()) {
        if (!show->isRunning()) continue;
        schedule.find(show->getId()).finish();
        output << "Showing #" << show->getId() << " stopped.\n";
    }
    theater.triggerEmergencyEvacuation();
    output << "Evacuation active. Sound off; lights on.\n";
}

void TheaterCli::resetTheater(std::istream& args, std::ostream& output) {
    requireEnd(args);
    if (!theater.isEvacuating()) throw std::logic_error("Theater is not in evacuation mode.");
    theater.resetAfterEvacuation();
    output << "Evacuation cleared.\n";
}
