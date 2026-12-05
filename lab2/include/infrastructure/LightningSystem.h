#pragma once

#include <string>

/** @brief Stage lighting system.
 * @ingroup infrastructure
 */
class LightningSystem {
private:
    int intensity;
    std::string color;
    bool isOn;

public:
    static constexpr int maximumIntensity = 100;

    LightningSystem();
    void turnOn();
    void turnOff();
    void setIntensity(int level);
    void setColor(const std::string& newColor);
    bool getIsOn() const;
    int getIntensity() const;

    void blackout();
    bool isReadyForShow(int minimumIntensity) const;
};
