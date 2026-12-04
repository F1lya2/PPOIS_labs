#pragma once

#include <string>

/// Minimum audience age for a performance.
class AgeRestriction {
private:
    int minAge;
    std::string reason;

public:
    AgeRestriction(int age, const std::string& restrictionReason = "");
    int getMinAge() const;
    /// Check whether a spectator has reached the minimum age.
    bool isAllowed(int age) const;

    void requireAge(int age) const;
};
