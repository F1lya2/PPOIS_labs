#include "infrastructure/Scenery.h"
#include "exceptions/TheaterException.h"
#include <cmath>

Scenery::Scenery(const std::string& details, double mass)
    : description(details), weight(mass) {
    if (details.empty() || !std::isfinite(mass) || mass <= 0) throw TheaterException("Invalid scenery dimensions or description.");
}
void Scenery::setScene(const std::string& scene) { sceneName = scene; }
double Scenery::getWeight() const { return weight; }
const std::string& Scenery::getSceneName() const { return sceneName; }

bool Scenery::canBeHandledBy(int crewSize, double limitPerPerson) const {
    return crewSize > 0 && limitPerPerson > 0 && weight <= crewSize * limitPerPerson;
}

bool Scenery::isSetFor(const std::string& scene) const {
    return !scene.empty() && sceneName == scene;
}
