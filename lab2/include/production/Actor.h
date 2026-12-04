#pragma once

#include "core/Employee.h"
#include "infrastructure/Costume.h"
#include <vector>

/** @brief Performer and availability calendar.
 * @ingroup production
 */
class Actor {
private:
    std::string performerId;
    Employee employee;
    std::vector<Date> unavailableDates;
    std::string costumeSize;

public:
    Actor(const std::string& id, const Employee& details, const std::string& size);
    const std::string& getId() const;
    const Employee& getEmployee() const;
    std::string displayName() const;
    /** @brief Check the performer calendar for the given date.
     */
    bool isAvailable(const Date& date) const;
    void markUnavailable(const Date& date);
    bool restoreAvailability(const Date& date);
    bool canWear(const Costume& costume, const std::string& character) const;
    const std::string& getCostumeSize() const;
};
