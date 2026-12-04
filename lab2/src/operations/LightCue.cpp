#include "operations/LightCue.h"
#include "exceptions/TheaterException.h"

LightCue::LightCue(const Scene& scene, int minute, int level, const std::string& hue)
    : sceneName(scene.getTitle()), triggerMinute(minute), intensity(level), color(hue) {
    if (minute < 0 || minute >= scene.getDuration() || level < 0 || level > LightningSystem::maximumIntensity || color.empty()) {
        throw TheaterException("Invalid lighting cue.", sceneName);
    }
}

bool LightCue::isDue(const Scene& scene, int minute) const { return scene.getTitle() == sceneName && minute == triggerMinute; }

bool LightCue::applyTo(LightningSystem& lights, const Scene& scene, int minute) const {
    if (!isDue(scene, minute)) return false;
    lights.setColor(color);
    if (!lights.getIsOn()) lights.turnOn();
    lights.setIntensity(intensity);
    return true;
}
