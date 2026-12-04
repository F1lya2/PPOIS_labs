#include "production/Actor.h"
#include "exceptions/TheaterException.h"
#include <algorithm>

Actor::Actor(const std::string& id, const Employee& details, const std::string& size)
    : performerId(id), employee(details), costumeSize(size) {
    if (id.empty() || size.empty()) throw TheaterException("Actor ID and costume size are required.");
}

const std::string& Actor::getId() const { return performerId; }

const Employee& Actor::getEmployee() const { return employee; }

std::string Actor::displayName() const {
    return employee.getName().getFullName();
}

bool Actor::isAvailable(const Date& date) const {
    return std::find(unavailableDates.begin(), unavailableDates.end(), date) == unavailableDates.end();
}

void Actor::markUnavailable(const Date& date) {
    if (isAvailable(date)) unavailableDates.push_back(date);
}

bool Actor::restoreAvailability(const Date& date) {
    const auto found = std::find(unavailableDates.begin(), unavailableDates.end(), date);
    if (found == unavailableDates.end()) return false;
    unavailableDates.erase(found);
    return true;
}

bool Actor::canWear(const Costume& costume, const std::string& character) const {
    return costume.canDressCharacter(character, costumeSize);
}

const std::string& Actor::getCostumeSize() const { return costumeSize; }
