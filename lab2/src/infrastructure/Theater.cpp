#include "infrastructure/Theater.h"

#include "exceptions/TheaterException.h"
#include <algorithm>
#include <cmath>
#include <limits>

Theater::Theater(const std::string& theaterName, const Address& venueAddress, const Stage& mainStage)
    : name(theaterName), address(venueAddress), stage(mainStage), dailyExpenses(0), evacuating(false) {
    if (name.empty() || !address.isComplete()) throw TheaterException("The venue must have a name and complete address.");
}

void Theater::addHall(const Hall& hall) {
    const auto found = std::find_if(halls.begin(), halls.end(), [&](const Hall& existing) {
        return existing.getName() == hall.getName();
    });
    if (found != halls.end()) throw TheaterException("Hall name already exists.");
    halls.push_back(hall);
}

void Theater::hireEmployee(const Employee& employee) {
    const auto& contact = employee.getContact();
    if (!contact.canBeContacted()) throw TheaterException("Employee must have a valid contact channel.");
    staff.push_back(employee);
}

void Theater::fireEmployeesByPosition(const std::string& position) {
    const auto retainedEnd = std::remove_if(staff.begin(), staff.end(), [&](const Employee& employee) {
        return employee.getPosition() == position;
    });
    staff.erase(retainedEnd, staff.end());
}

void Theater::prepareForShow() {
    if (evacuating) throw TheaterException("The venue is in evacuation mode.", name);
    lighting.turnOn();
    sound.turnOn();
    stage.openCurtain();
}

void Theater::shutdownAfterShow() {
    if (evacuating) throw TheaterException("Reset evacuation mode first.", name);
    stage.closeCurtain();
    sound.turnOff();
    lighting.turnOff();
}

bool Theater::hasHallWithCapacity(int requiredCapacity) const {
    return requiredCapacity > 0 && std::any_of(halls.begin(), halls.end(), [&](const Hall& hall) {
        return hall.availableSeatCount() >= requiredCapacity;
    });
}

int Theater::getTotalCapacity() const {
    int total = 0;
    for (const auto& hall : halls) {
        if (hall.getCapacity() > std::numeric_limits<int>::max() - total) throw TheaterException("Venue capacity is too large.");
        total += hall.getCapacity();
    }
    return total;
}

void Theater::addExpense(double amount) {
    const double total = dailyExpenses + amount;
    if (!std::isfinite(total) || amount < 0) throw TheaterException("Invalid venue expense.");
    dailyExpenses = total;
}

double Theater::getDailyExpenses() const { return dailyExpenses; }

void Theater::triggerEmergencyEvacuation() {
    sound.turnOff();
    lighting.turnOn();
    evacuating = true;
}

void Theater::resetAfterEvacuation() {
    evacuating = false;
    shutdownAfterShow();
}

const Hall& Theater::findHall(const std::string& hallName) const {
    for (const auto& hall : halls) {
        if (hall.getName() == hallName) return hall;
    }
    throw TheaterException("Hall does not exist.", hallName);
}

Money Theater::payrollForMonths(int months, const std::string& currency) const {
    if (months < 0) throw TheaterException("Payroll period cannot be negative.");
    Money total(0, currency);
    for (const auto& employee : staff) total = total + employee.earningsForMonths(months);
    return total;
}

const std::string& Theater::getName() const { return name; }
const Address& Theater::getAddress() const { return address; }
const std::vector<Employee>& Theater::getStaff() const { return staff; }
const LightningSystem& Theater::getLighting() const { return lighting; }
const SoundSystem& Theater::getSound() const { return sound; }
bool Theater::isEvacuating() const { return evacuating; }
