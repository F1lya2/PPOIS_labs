#include "production/Role.h"
#include "exceptions/TheaterException.h"

Role::Role(const std::string& character, const std::string& details, int minimumAge)
    : name(character), description(details), minimumActorAge(minimumAge) {
    if (name.empty() || minimumActorAge < 0) throw TheaterException("Invalid role.");
}

const std::string& Role::getName() const { return name; }

bool Role::accepts(const Employee& actor, const Date& onDate) const {
    return actor.ageOn(onDate) >= minimumActorAge;
}

bool Role::matchesDescription(const std::string& keyword) const {
    return !keyword.empty() && (name.find(keyword) != std::string::npos || description.find(keyword) != std::string::npos);
}
