#include "exceptions/ScheduleConflictException.h"

ScheduleConflictException::ScheduleConflictException(const std::string& firstEvent, const std::string& secondEvent)
    : TheaterException("Конфликт расписания между '" + firstEvent + "' и '" + secondEvent + "'"), event1(firstEvent), event2(secondEvent) {}
const std::string& ScheduleConflictException::getEvent1() const { return event1; }
const std::string& ScheduleConflictException::getEvent2() const { return event2; }
