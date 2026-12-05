#pragma once

#include "core/Date.h"

/** @brief Time interval within one calendar day.
 * @ingroup schedule
 */
class TimeSlot {
private:
    Date date;
    int startMinute;
    int durationMinutes;

public:
    TimeSlot(const Date& day, int start, int duration);
    const Date& getDate() const;
    int getStartMinute() const;
    int getDuration() const;
    int endMinute() const;
    /** @brief Test whether two slots on the same date share any minutes.
     */
    bool overlaps(const TimeSlot& other) const;
    bool contains(int minute) const;
    bool startsBefore(const TimeSlot& other) const;
};
