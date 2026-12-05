#include "operations/Shift.h"
#include "exceptions/TheaterException.h"
#include <algorithm>

Shift::Shift(const TimeSlot& shiftTime, const std::string& position, std::size_t needed)
    : slot(shiftTime), requiredPosition(position), targetStaff(needed) {
    if (position.empty() || needed == 0) throw TheaterException("Invalid personnel shift.");
}

void Shift::assign(const Employee& employee) {
    if (employee.getPosition() != requiredPosition || slot.getDate() < employee.getHireDate()) {
        throw TheaterException("Employee cannot work this shift.", requiredPosition);
    }
    const auto& email = employee.getContact().getEmail();
    const auto duplicate = std::any_of(workers.begin(), workers.end(), [&](const Employee& existing) {
        return existing.getContact().getEmail() == email;
    });
    if (!employee.getContact().hasValidEmail() || duplicate) throw TheaterException("Shift assignment needs a unique employee email.");
    workers.push_back(employee);
}

std::size_t Shift::shortage() const {
    return workers.size() < targetStaff ? targetStaff - workers.size() : 0;
}

bool Shift::canOpenAt(int minute) const {
    return shortage() == 0 && slot.contains(minute);
}
