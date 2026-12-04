#pragma once

#include <string>

/** @brief Stage property with a tracked location.
 * @ingroup infrastructure
 */
class Prop {
private:
    std::string name;
    std::string material;
    std::string currentLocation;

public:
    Prop(const std::string& propName, const std::string& propMaterial);
    const std::string& getName() const;
    void movetTo(const std::string& location);
    std::string getInfo() const;

    void moveTo(const std::string& location);
    bool isAt(const std::string& location) const;
    void returnToStorage();
};
