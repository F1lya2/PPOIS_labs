#pragma once

#include <string>

/** @brief Minimum audience age for a performance.
 * @ingroup core
 */
class AgeRestriction {
private:
    int minAge;
    std::string reason;

public:
    AgeRestriction(int age, const std::string& restrictionReason = "");
    int getMinAge() const;
    /** @brief Check whether a spectator has reached the minimum age.
     */
    bool isAllowed(int age) const;

    /** @brief Throw InvalidAgeException if the spectator is below the minimum age.
     */
    void requireAge(int age) const;
};
