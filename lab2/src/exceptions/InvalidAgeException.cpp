#include "exceptions/InvalidAgeException.h"

InvalidAgeException::InvalidAgeException(int minimumAge, int spectatorAge, const std::string& reason)
    : TheaterException("Minimum age: " + std::to_string(minimumAge) + ", spectator age: " + std::to_string(spectatorAge), reason),
      requiredAge(minimumAge), actualAge(spectatorAge) {}

int InvalidAgeException::getRequiredAge() const { return requiredAge; }
int InvalidAgeException::getActualAge() const { return actualAge; }
