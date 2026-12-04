#include "infrastructure/Costume.h"

Costume::Costume(const std::string& character, const std::string& costumeSize)
    : characterName(character), size(costumeSize), isDamaged(false) {}
void Costume::markAsDamaged() { isDamaged = true; }
void Costume::repair() { isDamaged = false; }
bool Costume::getIsDamage() const { return isDamaged; }
const std::string& Costume::getCharacterName() const { return characterName; }

bool Costume::fits(const std::string& requiredSize) const {
    return !isDamaged && size == requiredSize;
}

bool Costume::canDressCharacter(const std::string& character, const std::string& requiredSize) const {
    return characterName == character && fits(requiredSize);
}

const std::string& Costume::getSize() const { return size; }
