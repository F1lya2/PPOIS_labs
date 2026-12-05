#include "production/Scene.h"
#include "exceptions/TheaterException.h"
#include "operations/PropInventory.h"
#include <algorithm>

Scene::Scene(const std::string& sceneTitle, int duration, int microphones)
    : title(sceneTitle), durationMinutes(duration), requiredMicrophones(microphones) {
    if (title.empty() || durationMinutes <= 0 || requiredMicrophones < 0) throw TheaterException("Invalid scene.");
}

const std::string& Scene::getTitle() const { return title; }

int Scene::getDuration() const { return durationMinutes; }

void Scene::requireProp(const Prop& prop) {
    const auto& name = prop.getName();
    if (std::find(requiredPropNames.begin(), requiredPropNames.end(), name) != requiredPropNames.end()) {
        throw TheaterException("Scene already requires this prop.", name);
    }
    requiredPropNames.push_back(name);
}

bool Scene::canBeHeardThrough(const SoundSystem& sound) const {
    return sound.canSupport(requiredMicrophones);
}

bool Scene::hasPropsAt(const PropInventory& inventory, const std::string& location) const {
    return std::all_of(requiredPropNames.begin(), requiredPropNames.end(), [&](const std::string& name) {
        return inventory.isAt(name, location);
    });
}

const std::vector<std::string>& Scene::getRequiredPropNames() const { return requiredPropNames; }
