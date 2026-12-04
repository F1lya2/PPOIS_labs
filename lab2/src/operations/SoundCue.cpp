#include "operations/SoundCue.h"
#include "exceptions/TheaterException.h"

SoundCue::SoundCue(const Scene& scene, int minute, int level)
    : sceneName(scene.getTitle()), triggerMinute(minute), volume(level) {
    if (minute < 0 || minute >= scene.getDuration() || level < 0 || level > SoundSystem::maximumVolume) {
        throw TheaterException("Invalid sound cue.", sceneName);
    }
}

bool SoundCue::isDue(const Scene& scene, int minute) const { return scene.getTitle() == sceneName && minute == triggerMinute; }

bool SoundCue::applyTo(SoundSystem& sound, const Scene& scene, int minute) const {
    if (!isDue(scene, minute) || !scene.canBeHeardThrough(sound)) return false;
    sound.setVolume(volume);
    return true;
}
