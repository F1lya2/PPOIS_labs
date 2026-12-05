#pragma once

#include <string>

/** @brief Costume for a character.
 * @ingroup infrastructure
 */
class Costume {
private:
    std::string characterName;
    std::string size;
    bool isDamaged;

public:
    Costume(const std::string& character, const std::string& costumeSize);
    void markAsDamaged();
    void repair();
    bool getIsDamage() const;
    const std::string& getCharacterName() const;

    bool fits(const std::string& requiredSize) const;
    bool canDressCharacter(const std::string& character, const std::string& requiredSize) const;
    const std::string& getSize() const;
};
