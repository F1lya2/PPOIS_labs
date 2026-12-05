#pragma once

#include "exceptions/TheaterException.h"

/** @brief The spectator is younger than the minimum age.
 * @ingroup exceptions
 */
class InvalidAgeException : public TheaterException {
private:
    int requiredAge;
    int actualAge;

public:
    InvalidAgeException(int minimumAge, int spectatorAge, const std::string& reason = "");
    int getRequiredAge() const;
    int getActualAge() const;
};
