#include "observations/AirState.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"

AirState::AirState(const Temperature& temperature, double humidity, double pressureHpa)
    : temperature_(temperature), humidity_(humidity), pressureHpa_(pressureHpa) {
    if (!(inRange(humidity, 0, 100) && inRange(pressureHpa, 250, 1100))) throw InvalidMeasurement("Invalid humidity or pressure.");
}

const Temperature& AirState::temperature() const { return temperature_; }

double AirState::humidity() const { return humidity_; }

double AirState::pressureHpa() const { return pressureHpa_; }

bool AirState::humid(double threshold) const { return humidity_ >= threshold; }

AirState AirState::corrected(double temperatureDelta, double pressureDelta) const { return AirState(temperature_.shifted(temperatureDelta, 0), humidity_, pressureHpa_ + pressureDelta); }
