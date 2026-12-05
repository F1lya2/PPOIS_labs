#include "schedule/TimeSlot.h"
#include "exceptions/TheaterException.h"

namespace {
constexpr int minutesPerHour = 60;
constexpr int hoursPerDay = 24;
constexpr int minutesPerDay = hoursPerDay * minutesPerHour;
}

TimeSlot::TimeSlot(const Date& day, int start, int duration)
    : date(day), startMinute(start), durationMinutes(duration) {
    if (start < 0 || start >= minutesPerDay || duration <= 0 || duration > minutesPerDay - start) {
        throw TheaterException("Time slot must fit within its calendar day.");
    }
}

const Date& TimeSlot::getDate() const { return date; }

int TimeSlot::getStartMinute() const { return startMinute; }

int TimeSlot::getDuration() const { return durationMinutes; }

int TimeSlot::endMinute() const { return startMinute + durationMinutes; }

bool TimeSlot::overlaps(const TimeSlot& other) const {
    return date == other.date && startMinute < other.endMinute() && other.startMinute < endMinute();
}

bool TimeSlot::contains(int minute) const {
    return startMinute <= minute && minute < endMinute();
}

bool TimeSlot::startsBefore(const TimeSlot& other) const {
    return date == other.date ? startMinute < other.startMinute : date < other.date;
}
