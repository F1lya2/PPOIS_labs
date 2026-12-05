#include "exceptions/RoleAlreadyAssignedException.h"

RoleAlreadyAssignedException::RoleAlreadyAssignedException(const std::string& role, const std::string& actor)
    : TheaterException("Роль '" + role + "' уже назначена актеру " + actor),
      roleName(role), currentActor(actor) {}
const std::string& RoleAlreadyAssignedException::getRoleName() const { return roleName; }
const std::string& RoleAlreadyAssignedException::getCurrentActor() const { return currentActor; }
