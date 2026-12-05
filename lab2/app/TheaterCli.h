#pragma once

#include "infrastructure/Theater.h"
#include "operations/PropInventory.h"
#include "operations/Wardrobe.h"
#include "production/RehearsalPlan.h"
#include "sales/BoxOffice.h"
#include <iosfwd>
#include <map>
#include <tuple>
#include <vector>

/** @brief Interactive theater simulation with a single production and venue.
 * @ingroup console
 */
class TheaterCli {
public:
    TheaterCli();
    /** @brief Read and execute console commands until the user quits or input ends.
     */
    void run(std::istream& input, std::ostream& output);

private:
    Theater theater;
    std::map<std::string, Actor> actors;
    std::map<std::string, Role> roles;
    Director director;
    Production production;
    Wardrobe wardrobe;
    RehearsalPlan rehearsals;
    PropInventory props;
    BoxOffice boxOffice;
    Spectator spectator;
    Wallet wallet;

    using Command = void (TheaterCli::*)(std::istream&, std::ostream&);
    using MenuEntry = std::tuple<const char*, const char*, const char*, Command>;
    static const std::vector<MenuEntry>& menu();
    static Command commandFor(const std::string& name);
    bool execute(const std::string& line, std::ostream& output);

    void showMenu(std::istream& args, std::ostream& output);
    void showProgram(std::istream& args, std::ostream& output);
    void addPerformance(std::istream& args, std::ostream& output);
    void showSeats(std::istream& args, std::ostream& output);
    void buyTicket(std::istream& args, std::ostream& output);
    void refundTicket(std::istream& args, std::ostream& output);
    void startPerformance(std::istream& args, std::ostream& output);
    void admitSpectator(std::istream& args, std::ostream& output);
    void finishPerformance(std::istream& args, std::ostream& output);
    void cancelPerformance(std::istream& args, std::ostream& output);
    void showReport(std::istream& args, std::ostream& output);
    void showBalance(std::istream& args, std::ostream& output);

    Actor& findActor(const std::string& id);
    const Role& findRole(const std::string& name) const;
    void changeAvailability(std::istream& args, std::ostream& output, bool available);
    void showActors(std::istream& args, std::ostream& output);
    void showActor(std::istream& args, std::ostream& output);
    void markUnavailable(std::istream& args, std::ostream& output);
    void markAvailable(std::istream& args, std::ostream& output);
    void showCast(std::istream& args, std::ostream& output);
    void assignActor(std::istream& args, std::ostream& output);

    void showWardrobe(std::istream& args, std::ostream& output);
    void addCostume(std::istream& args, std::ostream& output);
    void selectCostume(std::istream& args, std::ostream& output);
    void damageCostume(std::istream& args, std::ostream& output);
    void repairCostumes(std::istream& args, std::ostream& output);
    void showProps(std::istream& args, std::ostream& output);
    void addProp(std::istream& args, std::ostream& output);
    void moveProp(std::istream& args, std::ostream& output);
    void checkProps(std::istream& args, std::ostream& output);

    void showRehearsals(std::istream& args, std::ostream& output);
    void addRehearsal(std::istream& args, std::ostream& output);
    void inviteActor(std::istream& args, std::ostream& output);
    void finishRehearsal(std::istream& args, std::ostream& output);
    void rehearsalReport(std::istream& args, std::ostream& output);

    void showStaff(std::istream& args, std::ostream& output);
    void showTheater(std::istream& args, std::ostream& output);
    void showEquipment(std::istream& args, std::ostream& output);
    void evacuate(std::istream& args, std::ostream& output);
    void resetTheater(std::istream& args, std::ostream& output);
};
