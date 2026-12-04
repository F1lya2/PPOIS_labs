#include "core/Address.h"

Address::Address(const std::string& cityName, const std::string& streetName, const std::string& buildingNumber)
    : city(cityName), street(streetName), building(buildingNumber) {}
const std::string& Address::getCity() const { return city; }
const std::string& Address::getStreet() const { return street; }
const std::string& Address::getBuilding() const { return building; }
std::string Address::getFullAddress() const {
    return city + ", ул. " + street + ", д. " + building;
}

bool Address::isInCity(const std::string& cityName) const {
    return !cityName.empty() && city == cityName;
}

bool Address::isComplete() const {
    return !city.empty() && !street.empty() && !building.empty();
}
