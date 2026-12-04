#include "core/Date.h"
#include "exceptions/TheaterException.h"
#include <array>
#include <tuple>

namespace {
constexpr std::array<int, 12> monthLengths{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
constexpr int february = 2;
}
Date::Date(int dayOfMonth, int monthNumber, int calendarYear)
    : day(dayOfMonth), month(monthNumber), year(calendarYear) {
    if (year < 1 || month < 1 || month > static_cast<int>(monthLengths.size()) || day < 1 || day > daysInMonth()) {
        throw TheaterException("Invalid calendar date.");
    }
}
int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }
bool Date::operator<(const Date& other) const {
    return std::tie(year, month, day) < std::tie(other.year, other.month, other.day);
}
std::string Date::toString() const {
    return std::to_string(day) + "." + std::to_string(month) + "." + std::to_string(year);
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::isLeapYear() const {
    constexpr int regularCycle = 4;
    constexpr int century = 100;
    constexpr int leapCenturyCycle = 400;
    return year % regularCycle == 0 && (year % century != 0 || year % leapCenturyCycle == 0);
}

int Date::daysInMonth() const {
    return monthLengths[static_cast<std::size_t>(month - 1)] + (month == february && isLeapYear() ? 1 : 0);
}

int Date::yearsUntil(const Date& later) const {
    if (later < *this) throw TheaterException("End date precedes start date.");
    const bool beforeAnniversary = std::tie(later.month, later.day) < std::tie(month, day);
    return later.year - year - (beforeAnniversary ? 1 : 0);
}
