#pragma once

#include "production/Actor.h"
#include "production/Role.h"
#include <vector>

/** @brief Costume storage organized by character and size.
 * @ingroup operations
 */
class Wardrobe {
private:
    std::string roomName;
    std::size_t rackLimit;
    std::vector<Costume> costumes;

public:
    Wardrobe(const std::string& room, std::size_t limit);
    void store(const Costume& costume);
    /** @brief Find an undamaged costume matching both the actor’s size and the role.
     */
    const Costume* selectFor(const Actor& actor, const Role& role) const;
    std::size_t repairAll();
    const std::vector<Costume>& getCostumes() const;
    /** @brief Mark the first undamaged costume matching the role and size as damaged.
     */
    bool damage(const std::string& character, const std::string& size);
};
