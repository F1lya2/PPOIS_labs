#include "operations/Wardrobe.h"
#include "exceptions/TheaterException.h"

Wardrobe::Wardrobe(const std::string& room, std::size_t limit)
    : roomName(room), rackLimit(limit) {
    if (room.empty() || rackLimit == 0) throw TheaterException("Invalid wardrobe.");
}

void Wardrobe::store(const Costume& costume) {
    if (costumes.size() >= rackLimit) throw TheaterException("Wardrobe is full.", roomName);
    costumes.push_back(costume);
}

const Costume* Wardrobe::selectFor(const Actor& actor, const Role& role) const {
    for (const auto& costume : costumes) {
        if (actor.canWear(costume, role.getName())) return &costume;
    }
    return nullptr;
}

std::size_t Wardrobe::repairAll() {
    std::size_t repaired = 0;
    for (auto& costume : costumes) {
        if (costume.getIsDamage()) {
            costume.repair();
            ++repaired;
        }
    }
    return repaired;
}

const std::vector<Costume>& Wardrobe::getCostumes() const { return costumes; }

bool Wardrobe::damage(const std::string& character, const std::string& size) {
    for (auto& costume : costumes) {
        if (costume.canDressCharacter(character, size)) {
            costume.markAsDamaged();
            return true;
        }
    }
    return false;
}
