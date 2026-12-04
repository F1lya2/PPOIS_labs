#pragma once

#include "exceptions/TheaterException.h"

/// The spectator is younger than the minimum age.
class InvalidAgeException : public TheaterException {
private:
    int requiredAge;
    int actualAge;

public:
    InvalidAgeException(int minimumAge, int spectatorAge, const std::string& reason = "");
    int getRequiredAge() const;
    int getActualAge() const;
};
