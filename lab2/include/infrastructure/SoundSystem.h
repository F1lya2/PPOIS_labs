#pragma once

/** @brief Stage sound system.
 * @ingroup infrastructure
 */
class SoundSystem {
private:
    int volume;
    int microphoneCount;
    bool isOn;

public:
    static constexpr int maximumVolume = 100;

    SoundSystem();
    void turnOn();
    void turnOff();
    void setVolume(int level);
    void addMicrophones(int count);
    int getVolume() const;

    bool canSupport(int speakers) const;
    void mute();
    bool getIsOn() const;
};
