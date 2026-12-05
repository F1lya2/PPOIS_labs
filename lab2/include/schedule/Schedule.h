#pragma once

#include "schedule/Performance.h"
#include <map>
#include <vector>

/** @brief Showings for a single venue, indexed by showing ID.
 * @ingroup schedule
 */
class Schedule {
private:
    std::string venueName;
    std::map<int, Performance> showings;
    int nextId;

    const Performance* conflictingWith(const Performance& candidate) const;

public:
    explicit Schedule(const std::string& venue);
    Schedule(const Schedule&) = delete;
    Schedule& operator=(const Schedule&) = delete;
    /** @brief Create a showing with its own seat map after checking for a hall conflict.
     */
    int add(const Production& production, const Hall& hall, const TimeSlot& slot, const Money& price);
    Performance& find(int performanceId);
    std::vector<const Performance*> agenda() const;
    int cancelOn(const Date& date, const std::string& reason);
};
