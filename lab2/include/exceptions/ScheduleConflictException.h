#pragma once

#include "exceptions/TheaterException.h"

/** @brief Two scheduled events overlap.
 * @ingroup exceptions
 */
class ScheduleConflictException : public TheaterException {
private:
    std::string event1;
    std::string event2;

public:
    ScheduleConflictException(const std::string& firstEvent, const std::string& secondEvent);
    const std::string& getEvent1() const;
    const std::string& getEvent2() const;
};
