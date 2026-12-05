#pragma once

#include <string>

/** @brief Calendar date.
 * @ingroup core
 */
class Date {
private:
    int day;
    int month;
    int year;

public:
    Date(int dayOfMonth = 1, int monthNumber = 1, int calendarYear = 2024);
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    /** @brief Compare dates chronologically for scheduling.
     */
    bool operator<(const Date& other) const;
    std::string toString() const;

    bool operator==(const Date& other) const;
    bool isLeapYear() const;
    int daysInMonth() const;
    /** @brief Count completed years up to a date on or after this one.
     */
    int yearsUntil(const Date& later) const;
};
