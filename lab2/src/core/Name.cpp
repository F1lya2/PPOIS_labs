#include "core/Name.h"

Name::Name(const std::string& givenName, const std::string& familyName, const std::string& patronymic)
    : firstName(givenName), lastName(familyName), middleName(patronymic) {}
const std::string& Name::getFirstName() const { return firstName; }
const std::string& Name::getLastName() const { return lastName; }
const std::string& Name::getMiddleName() const { return middleName; }
std::string Name::getFullName() const {
    return lastName + " " + firstName + (middleName.empty() ? "" : " " + middleName);
}

bool Name::matchesFamilyName(const std::string& familyName) const {
    return !familyName.empty() && lastName == familyName;
}
