#include "schedule/Season.h"
#include "exceptions/TheaterException.h"

Season::Season(const std::string& name, const Date& start, const Date& end, int target)
    : title(name), opensOn(start), closesOn(end), targetShowCount(target) {
    if (end < start || target <= 0) throw TheaterException("Invalid season dates or target.", title);
}

bool Season::covers(const Date& date) const {
    return !(date < opensOn) && !(closesOn < date);
}

int Season::countShowings(const Schedule& schedule) const {
    int count = 0;
    for (const auto* performance : schedule.agenda()) {
        if (!performance->isCancelled() && covers(performance->getSlot().getDate())) ++count;
    }
    return count;
}

bool Season::meetsTarget(const Schedule& schedule) const {
    return countShowings(schedule) >= targetShowCount;
}
