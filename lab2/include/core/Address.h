#pragma once

#include <string>

/** @brief Street address of a theater or employee.
 * @ingroup core
 */
class Address {
private:
    std::string city;
    std::string street;
    std::string building;

public:
    Address(const std::string& cityName, const std::string& streetName, const std::string& buildingNumber);
    const std::string& getCity() const;
    const std::string& getStreet() const;
    const std::string& getBuilding() const;
    std::string getFullAddress() const;

    bool isInCity(const std::string& cityName) const;
    bool isComplete() const;
};
