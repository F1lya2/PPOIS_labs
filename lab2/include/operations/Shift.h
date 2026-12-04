#pragma once

#include "schedule/TimeSlot.h"
#include "core/Employee.h"
#include <vector>

/** @brief Personnel shift with a required position and staffing target.
 * @ingroup operations
 */
class Shift {
private:
    TimeSlot slot;
    std::string requiredPosition;
    std::size_t targetStaff;
    std::vector<Employee> workers;

public:
    Shift(const TimeSlot& shiftTime, const std::string& position, std::size_t needed);
    void assign(const Employee& employee);
    std::size_t shortage() const;
    bool canOpenAt(int minute) const;
};
