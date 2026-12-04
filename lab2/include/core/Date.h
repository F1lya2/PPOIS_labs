#pragma once

#include <string>

/// Calendar date.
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
    /// Compare dates chronologically for scheduling.
    bool operator<(const Date& other) const;
    std::string toString() const;

    bool operator==(const Date& other) const;
    bool isLeapYear() const;
    int daysInMonth() const;
    int yearsUntil(const Date& later) const;
};
