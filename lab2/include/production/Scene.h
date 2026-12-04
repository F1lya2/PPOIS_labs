#pragma once

#include "infrastructure/Prop.h"
#include "infrastructure/SoundSystem.h"
#include <vector>

class PropInventory;

/// Named script segment and its technical requirements.
class Scene {
private:
    std::string title;
    int durationMinutes;
    int requiredMicrophones;
    std::vector<std::string> requiredPropNames;

public:
    Scene(const std::string& sceneTitle, int duration, int microphones);
    const std::string& getTitle() const;
    int getDuration() const;
    void requireProp(const Prop& prop);
    bool canBeHeardThrough(const SoundSystem& sound) const;
    bool hasPropsAt(const PropInventory& inventory, const std::string& location) const;
};
