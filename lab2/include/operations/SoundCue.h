#pragma once

#include "production/Scene.h"

/** @brief Audio instruction triggered during one scene.
 * @ingroup operations
 */
class SoundCue {
private:
    std::string sceneName;
    int triggerMinute;
    int volume;

public:
    SoundCue(const Scene& scene, int minute, int level);
    bool isDue(const Scene& scene, int minute) const;
    bool applyTo(SoundSystem& sound, const Scene& scene, int minute) const;
};
