#pragma once

#include "exceptions/TheaterException.h"

/** @brief A different actor already holds this role.
 * @ingroup exceptions
 */
class RoleAlreadyAssignedException : public TheaterException {
private:
    std::string roleName;
    std::string currentActor;

public:
    RoleAlreadyAssignedException(const std::string& role, const std::string& actor);
    const std::string& getRoleName() const;
    const std::string& getCurrentActor() const;
};
