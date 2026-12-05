#include "core/AgeRestriction.h"
#include "exceptions/InvalidAgeException.h"

AgeRestriction::AgeRestriction(int age, const std::string& restrictionReason)
    : minAge(age), reason(restrictionReason) {
    if (age < 0) throw TheaterException("Minimum age cannot be negative.");
}
int AgeRestriction::getMinAge() const { return minAge; }
bool AgeRestriction::isAllowed(int age) const { return age >= minAge; }

void AgeRestriction::requireAge(int age) const {
    if (!isAllowed(age)) throw InvalidAgeException(minAge, age, reason);
}
