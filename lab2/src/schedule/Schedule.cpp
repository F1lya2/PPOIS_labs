#include "schedule/Schedule.h"
#include "exceptions/TheaterException.h"
#include "exceptions/ScheduleConflictException.h"
#include <algorithm>
#include <limits>
#include <utility>

Schedule::Schedule(const std::string& venue)
    : venueName(venue), nextId(1) {}

int Schedule::add(const Production& production, const Hall& hall, const TimeSlot& slot, const Money& price) {
    if (nextId == std::numeric_limits<int>::max()) throw TheaterException("Performance ID range exhausted.");
    Performance candidate(nextId, production, hall, slot, price);
    if (const auto* conflict = conflictingWith(candidate)) {
        throw ScheduleConflictException(candidate.getTitle(), conflict->getTitle());
    }
    const int assignedId = nextId;
    showings.emplace(assignedId, std::move(candidate));
    ++nextId;
    return assignedId;
}

Performance& Schedule::find(int performanceId) {
    const auto found = showings.find(performanceId);
    if (found == showings.end()) throw TheaterException("Performance ID not found.", venueName);
    return found->second;
}

std::vector<const Performance*> Schedule::agenda() const {
    std::vector<const Performance*> result;
    for (const auto& entry : showings) result.push_back(&entry.second);
    std::sort(result.begin(), result.end(), [](const Performance* first, const Performance* second) {
        if (first->getSlot().startsBefore(second->getSlot())) return true;
        if (second->getSlot().startsBefore(first->getSlot())) return false;
        return first->getId() < second->getId();
    });
    return result;
}

int Schedule::cancelOn(const Date& date, const std::string& reason) {
    if (reason.empty()) throw TheaterException("A cancellation reason is required.");
    int count = 0;
    for (auto& entry : showings) {
        auto& show = entry.second;
        const auto& slot = show.getSlot();
        if (!(slot.getDate() == date) || !show.canCancel()) continue;
        show.cancel(reason);
        ++count;
    }
    return count;
}

const Performance* Schedule::conflictingWith(const Performance& candidate) const {
    for (const auto& entry : showings) {
        if (entry.second.conflictsWith(candidate)) return &entry.second;
    }
    return nullptr;
}
