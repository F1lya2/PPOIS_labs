#include "exceptions/TheaterException.h"
#include "infrastructure/SoundSystem.h"
#include <limits>

namespace {
constexpr int defaultShowVolume = 50;
}
SoundSystem::SoundSystem() : volume(0), microphoneCount(0), isOn(false) {}
void SoundSystem::turnOn() {
    isOn = true;
    volume = defaultShowVolume;
}
void SoundSystem::turnOff() {
    isOn = false;
    volume = 0;
}
void SoundSystem::setVolume(int level) {
    if (level < 0 || level > maximumVolume) throw TheaterException("Invalid sound volume.");
    volume = level;
}
void SoundSystem::addMicrophones(int count) {
    if (count <= 0 || count > std::numeric_limits<int>::max() - microphoneCount) {
        throw TheaterException("Invalid microphone count.");
    }
    microphoneCount += count;
}
int SoundSystem::getVolume() const { return volume; }

bool SoundSystem::canSupport(int speakers) const {
    return isOn && speakers >= 0 && speakers <= microphoneCount;
}

void SoundSystem::mute() {
    setVolume(0);
}

bool SoundSystem::getIsOn() const { return isOn; }
