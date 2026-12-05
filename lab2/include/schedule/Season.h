#pragma once

#include "schedule/Schedule.h"

/** @brief Date window and performance target for a theater season.
 * @ingroup schedule
 */
class Season {
private:
    std::string title;
    Date opensOn;
    Date closesOn;
    int targetShowCount;

public:
    Season(const std::string& name, const Date& start, const Date& end, int target);
    bool covers(const Date& date) const;
    int countShowings(const Schedule& schedule) const;
    bool meetsTarget(const Schedule& schedule) const;
};
