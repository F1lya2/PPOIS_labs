#pragma once

#include <string>

/** @brief Scenery assigned to a stage scene.
 * @ingroup infrastructure
 */
class Scenery {
private:
    std::string description;
    double weight;
    std::string sceneName;

public:
    Scenery(const std::string& details, double mass);
    void setScene(const std::string& scene);
    double getWeight() const;
    const std::string& getSceneName() const;

    bool canBeHandledBy(int crewSize, double limitPerPerson) const;
    bool isSetFor(const std::string& scene) const;
};
