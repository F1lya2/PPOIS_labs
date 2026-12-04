#include "infrastructure/Prop.h"
#include "exceptions/TheaterException.h"

namespace {
constexpr const char* storageLocation = "Склад";
}
Prop::Prop(const std::string& propName, const std::string& propMaterial)
    : name(propName), material(propMaterial), currentLocation(storageLocation) {
    if (name.empty() || material.empty()) throw TheaterException("A prop needs a name and material.");
}
const std::string& Prop::getName() const { return name; }
void Prop::movetTo(const std::string& location) {
    moveTo(location);
}
std::string Prop::getInfo() const {
    return "Реквизит " + name + " (" + material + "), находится на " + currentLocation;
}

void Prop::moveTo(const std::string& location) {
    if (location.empty()) throw TheaterException("A prop must have a location.");
    currentLocation = location;
}

bool Prop::isAt(const std::string& location) const {
    return currentLocation == location;
}

void Prop::returnToStorage() {
    moveTo(storageLocation);
}
