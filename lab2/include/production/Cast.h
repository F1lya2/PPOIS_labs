#pragma once

#include "production/Actor.h"
#include "production/Role.h"
#include <map>

/// Role assignments for a production and their validation date.
class Cast {
private:
    std::string productionTitle;
    Date castingDate;
    std::map<std::string, Actor> assignments;

public:
    Cast(const std::string& title, const Date& onDate);
    void assign(const Role& role, const Actor& actor);
    bool unassign(const std::string& roleName);
    const Actor& actorFor(const std::string& roleName) const;
    bool isReadyOn(const Date& date) const;
};
