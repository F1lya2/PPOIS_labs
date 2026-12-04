#include "infrastructure/LightningSystem.h"
#include "exceptions/TheaterException.h"

namespace {
}
LightningSystem::LightningSystem() : intensity(0), color("White"), isOn(false) {}
void LightningSystem::turnOn() {
    isOn = true;
    intensity = maximumIntensity;
}
void LightningSystem::turnOff() { isOn = false; intensity = 0; }
void LightningSystem::setIntensity(int level) {
    if (level < 0 || level > maximumIntensity) throw TheaterException("Invalid lighting intensity.");
    intensity = level;
}
void LightningSystem::setColor(const std::string& newColor) { color = newColor; }
bool LightningSystem::getIsOn() const { return isOn; }
int LightningSystem::getIntensity() const { return intensity; }

void LightningSystem::blackout() {
    setIntensity(0);
}

bool LightningSystem::isReadyForShow(int minimumIntensity) const {
    return isOn && intensity >= minimumIntensity;
}
