#include "production/RehearsalPlan.h"
#include "exceptions/TheaterException.h"
#include "exceptions/ScheduleConflictException.h"
#include <algorithm>

RehearsalPlan::RehearsalPlan(const std::string& title, int minimumMinutes)
    : production(title), targetMinutes(minimumMinutes) {
    if (targetMinutes <= 0) throw TheaterException("Rehearsal target must be positive.");
}

void RehearsalPlan::add(const Rehearsal& rehearsal) {
    const auto& newSlot = rehearsal.getSlot();
    for (const auto& existing : rehearsals) {
        if (existing.getSlot().overlaps(newSlot)) throw ScheduleConflictException(existing.getSceneTitle(), rehearsal.getSceneTitle());
    }
    rehearsals.push_back(rehearsal);
}

long long RehearsalPlan::remainingMinutes() const {
    long long credited = 0;
    for (const auto& rehearsal : rehearsals) credited += rehearsal.creditedMinutes();
    return std::max(0LL, targetMinutes - credited);
}

void RehearsalPlan::completeOn(const TimeSlot& slot, Director& director) {
    for (auto& rehearsal : rehearsals) {
        const auto& planned = rehearsal.getSlot();
        if (planned.getDate() == slot.getDate() && planned.getStartMinute() == slot.getStartMinute()) {
            director.review(rehearsal);
            return;
        }
    }
    throw TheaterException("No rehearsal at this time.", production);
}

const std::vector<Rehearsal>& RehearsalPlan::getRehearsals() const { return rehearsals; }

Rehearsal& RehearsalPlan::at(int id) {
    if (id <= 0 || static_cast<std::size_t>(id) > rehearsals.size()) {
        throw TheaterException("Unknown rehearsal number.");
    }
    return rehearsals[static_cast<std::size_t>(id - 1)];
}
