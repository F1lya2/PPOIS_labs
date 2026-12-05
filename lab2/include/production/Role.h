#pragma once

#include "core/Employee.h"

/** @brief Character requiring an actor in a production.
 * @ingroup production
 */
class Role {
private:
    std::string name;
    std::string description;
    int minimumActorAge;

public:
    Role(const std::string& character, const std::string& details, int minimumAge);
    const std::string& getName() const;
    bool accepts(const Employee& actor, const Date& onDate) const;
    bool matchesDescription(const std::string& keyword) const;
};
