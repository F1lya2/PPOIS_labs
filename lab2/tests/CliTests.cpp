#include "TestSupport.h"
#include "TheaterCli.h"
#include <sstream>

namespace {
std::string runCli(const std::string& commands) {
    TheaterCli app;
    std::istringstream input(commands);
    std::ostringstream output;
    app.run(input, output);
    return output.str();
}
}

void testCliCommands() {
    const auto output = runCli(
        "help\nprogram\nschedule 15 1 2027 20 0\nseats 1\nbalance\nbuy 1 1 1 STAGE\nseats 1\nrefund 1\n"
        "buy 1 1 2\nstart 1\nprogram\nadmit 2\nreport 1\nfinish 1\ncancel 2 Snow warning\nprogram\nquit\n");
    CHECK(output.find("Hamlet 15.1.2027 18:00 (scheduled)") != std::string::npos);
    CHECK(output.find("Scheduled showing #2") != std::string::npos);
    CHECK(output.find("Row 1, seat 1: sold") != std::string::npos);
    CHECK(output.find("Ticket #1 purchased for 20 BYN") != std::string::npos);
    CHECK(output.find("Ticket #1 refunded. Balance: 120 BYN") != std::string::npos);
    CHECK(output.find("Showing #1 started") != std::string::npos);
    CHECK(output.find("(running)") != std::string::npos);
    CHECK(output.find("Ticket #2 admitted") != std::string::npos);
    CHECK(output.find("Sold: 1, revenue: 25 BYN, admitted: 1") != std::string::npos);
    CHECK(output.find("Showing #1 finished") != std::string::npos);
    CHECK(output.find("Showing #2 cancelled") != std::string::npos);
    CHECK(output.find("(finished)") != std::string::npos && output.find("(cancelled)") != std::string::npos);
    CHECK(output.find("Error:") == std::string::npos);
}

void testCliInputErrors() {
    const auto output = runCli(
        "\nquit extra\nunknown\nbalance extra\nbuy 1 1 1STAGE\nbuy one 1 1\nbuy 1 1 1 NOPE\nschedule 15 1 2027 24 0\n"
        "schedule 14 1 2027 18 0\nschedule 15 1 2027 18 0\ncancel 1\nseats 99\nprogram\n");
    CHECK(output.find("Конфликт расписания") != std::string::npos);
    CHECK(output.find("Unknown command") != std::string::npos);
    CHECK(output.find("Too many arguments") != std::string::npos);
    CHECK(output.find("Expected an integer") != std::string::npos);
    CHECK(output.find("NOPE") != std::string::npos);
    CHECK(output.find("00:00 to 23:59") != std::string::npos);
    CHECK(output.find("precedes the demonstration date") != std::string::npos);
    CHECK(output.find("Performance state prevents operation: cancel") != std::string::npos);
    CHECK(output.find("Performance ID not found") != std::string::npos);
    CHECK(output.find("18:00 (scheduled)") != std::string::npos);
}

void testCliCasting() {
    const auto output = runCli(
        "actors\nactor A1\nunavailable A1 16 1 2027\nactor A1 16 1 2027\n"
        "schedule 16 1 2027 19 30\navailable A1 16 1 2027\nschedule 16 1 2027 19 30\n"
        "unavailable A1 15 1 2027\nstart 1\nassign A1 Hamlet\ncast\n"
        "assign A2 Hamlet\ncast\nstart 1\nfinish 1\nactor A9\nassign A2 Ghost\nquit\n");
    CHECK(output.find("Name: Alex Brown") != std::string::npos);
    CHECK(output.find("Status: Unavailable") != std::string::npos);
    CHECK(output.find("Error: Production is not ready") != std::string::npos);
    CHECK(output.find("Scheduled showing #2") != std::string::npos);
    CHECK(output.find("Error: Cast is unavailable on the show date.") != std::string::npos);
    const auto afterFailedAssignment = output.find("Production: Hamlet\nClaudius");
    CHECK(afterFailedAssignment != std::string::npos);
    CHECK(output.find("Hamlet -> Alex Brown (A1)", afterFailedAssignment) != std::string::npos);
    CHECK(output.find("Hamlet -> Jamie Stone (A2)") != std::string::npos);
    CHECK(output.find("Showing #1 started") != std::string::npos);
    CHECK(output.find("Unknown actor: A9") != std::string::npos && output.find("Unknown role: Ghost") != std::string::npos);
}

void testCliCostumesAndProps() {
    const auto output = runCli(
        "wardrobe\ncostume-add Hamlet M\ncostume-select A1 Hamlet\ncostume-damage Hamlet M\n"
        "costume-select A1 Hamlet\ncostume-damage Hamlet M\ncostume-repair\ncostume-select A1 Hamlet\n"
        "props\nprop-use \"The ghost\" Stage\nprop-move Lantern Stage\nprop-use \"The ghost\" Stage\n"
        "prop-move Lantern Workshop\nprop-use \"The ghost\" Stage\nprop-move Lantern Storage\n"
        "prop-add \"Wooden shield\" \"Painted wood\"\nprops\nprop-add \"\" material\nprop-use Unknown Stage\nquit\n");
    CHECK(output.find("Claudius, L - Damaged") != std::string::npos);
    CHECK(output.find("Error: No undamaged costume matches this role and actor size.") != std::string::npos);
    CHECK(output.find("Error: No undamaged costume matches this role and size.") != std::string::npos);
    const auto repaired = output.find("Costumes repaired: 2");
    CHECK(repaired != std::string::npos && output.find("Costume selected: Hamlet, M", repaired) != std::string::npos);
    CHECK(output.find("The ghost at Stage: props missing") != std::string::npos);
    CHECK(output.find("The ghost at Stage: props ready") != std::string::npos);
    CHECK(output.find("Items in storage (Storage): 3") != std::string::npos);
    CHECK(output.find("Expected a name or other text argument.") != std::string::npos);
    CHECK(output.find("Unknown scene: Unknown") != std::string::npos);
}

void testCliRehearsalAndVenue() {
    const auto output = runCli(
        "rehearsals\nrehearsal-add \"The ghost\" 15 1 2027 16 0\nrehearsal-add \"The duel\" 15 1 2027 16 15\n"
        "rehearsals\nrehearsal-finish 99\nrehearsal-finish 1\nrehearsal-invite 1 A1\n"
        "unavailable A1 15 1 2027\nrehearsal-finish 1\navailable A1 15 1 2027\nrehearsal-finish 1\n"
        "rehearsals\nrehearsal-report\nstaff\ntheater\nequipment\nstart 1\nstart 1\nequipment\n"
        "evacuate\ntheater\nequipment\nstart 1\nreset\nreset\nequipment\nquit\n");
    CHECK(output.find("No rehearsals scheduled.") != std::string::npos);
    CHECK(output.find("Конфликт расписания") != std::string::npos);
    CHECK(output.find("Unknown rehearsal number.") != std::string::npos);
    CHECK(output.find("Rehearsal participant is unavailable: A1") != std::string::npos);
    CHECK(output.find("(finished) Actors: A1") != std::string::npos);
    CHECK(output.find("Remaining rehearsal minutes: 45") != std::string::npos);
    CHECK(output.find("Robin Green - Director") != std::string::npos);
    CHECK(output.find("Mode: normal") != std::string::npos && output.find("Mode: evacuation") != std::string::npos);
    CHECK(output.find("Lights: on (100%)\nSound: on (50%)") != std::string::npos);
    CHECK(output.find("Lights: on (100%)\nSound: off (0%)") != std::string::npos);
    CHECK(output.find("Showing #1 stopped.") != std::string::npos);
    CHECK(output.find("Reset the evacuation before starting a showing.") != std::string::npos);
    CHECK(output.find("Evacuation cleared.") != std::string::npos);
}

void testCliRejectedSaleKeepsBalance() {
    const auto output = runCli("buy 1 1 1\nbuy 1 1 1\nbalance\nreport 1\nquit\n");
    const auto rejected = output.find("Error:");
    CHECK(rejected != std::string::npos);
    CHECK(output.find("Balance: 95 BYN", rejected) != std::string::npos);
    CHECK(output.find("Sold: 1, revenue: 25 BYN", rejected) != std::string::npos);
}

void testCliRehearsalDuplicateInvitation() {
    const auto output = runCli(
        "rehearsal-add \"The ghost\" 15 1 2027 16 0\nrehearsal-invite 1 A1\nrehearsal-invite 1 A1\n"
        "rehearsal-finish 1\nrehearsal-finish 1\nrehearsal-report\nquit\n");
    CHECK(output.find("Actor already invited.") != std::string::npos);
    CHECK(output.find("Only an unfinished rehearsal with participants can be completed.") != std::string::npos);
    CHECK(output.find("Completed rehearsals: 1") != std::string::npos);
    CHECK(output.find("Remaining rehearsal minutes: 45") != std::string::npos);
}

void testCliFreshSession() {
    const auto first = runCli("buy 1 1 1\nbalance\nquit\n");
    CHECK(first.find("Balance: 95 BYN") != std::string::npos);
    const auto second = runCli("balance\nseats 1\nreport 1\nquit\n");
    CHECK(second.find("Balance: 120 BYN") != std::string::npos);
    CHECK(second.find("Row 1, seat 1: available") != std::string::npos);
    CHECK(second.find("Sold: 0") != std::string::npos);
}
