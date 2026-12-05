#include "production/Cast.h"
#include "exceptions/TheaterException.h"
#include "exceptions/ActorUnavailableException.h"
#include "exceptions/RoleAlreadyAssignedException.h"
#include <algorithm>

Cast::Cast(const std::string& title, const Date& onDate)
    : productionTitle(title), castingDate(onDate) {}

void Cast::assign(const Role& role, const Actor& actor) {
    const auto existing = assignments.find(role.getName());
    if (existing != assignments.end()) throw RoleAlreadyAssignedException(role.getName(), existing->second.displayName());
    if (!actor.isAvailable(castingDate)) throw ActorUnavailableException(actor.displayName(), castingDate.toString());
    if (!role.accepts(actor.getEmployee(), castingDate)) throw TheaterException("Actor is too young for the role.", role.getName());
    assignments.emplace(role.getName(), actor);
}

bool Cast::unassign(const std::string& roleName) {
    return assignments.erase(roleName) != 0;
}

const Actor& Cast::actorFor(const std::string& roleName) const {
    const auto found = assignments.find(roleName);
    if (found == assignments.end()) throw TheaterException("Role has no assigned actor.", productionTitle);
    return found->second;
}

bool Cast::isReadyOn(const Date& date) const {
    return !assignments.empty() && std::all_of(assignments.begin(), assignments.end(), [&](const auto& entry) {
        return entry.second.isAvailable(date);
    });
}

const std::map<std::string, Actor>& Cast::getAssignments() const { return assignments; }

void Cast::updateActor(const Actor& actor) {
    for (auto& entry : assignments) {
        if (entry.second.getId() == actor.getId()) entry.second = actor;
    }
}
