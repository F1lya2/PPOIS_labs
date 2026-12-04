#pragma once

#include "infrastructure/LightningSystem.h"
#include "production/Scene.h"

/** @brief Lighting instruction triggered during one scene.
 * @ingroup operations
 */
class LightCue {
private:
    std::string sceneName;
    int triggerMinute;
    int intensity;
    std::string color;

public:
    LightCue(const Scene& scene, int minute, int level, const std::string& hue);
    bool isDue(const Scene& scene, int minute) const;
    bool applyTo(LightningSystem& lights, const Scene& scene, int minute) const;
};
