#pragma once

#include "production/Actor.h"
#include "production/Role.h"
#include <map>

/** @brief Role assignments for a production and their validation date.
 * @ingroup production
 */
class Cast {
private:
    std::string productionTitle;
    Date castingDate;
    std::map<std::string, Actor> assignments;

public:
    Cast(const std::string& title, const Date& onDate);
    /** @brief Assign a performer after checking role eligibility and availability.
     */
    void assign(const Role& role, const Actor& actor);
    bool unassign(const std::string& roleName);
    const Actor& actorFor(const std::string& roleName) const;
    bool isReadyOn(const Date& date) const;
    const std::map<std::string, Actor>& getAssignments() const;
    /** @brief Refresh all assignments held by the performer with the same ID.
     */
    void updateActor(const Actor& actor);
};
