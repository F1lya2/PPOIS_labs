#include "observations/BiasCorrection.h"
#include "observations/LocalWeather.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include "exceptions/InvalidObservation.h"

BiasCorrection::BiasCorrection(double temperatureDelta, double pressureDelta, double windFactor)
    : temperatureDelta_(temperatureDelta), pressureDelta_(pressureDelta), windFactor_(windFactor) {
    if (!(inRange(temperatureDelta, -30, 30) && inRange(pressureDelta, -100, 100) && inRange(windFactor, 0, 2))) throw InvalidMeasurement("Invalid calibration values.");
}

Observation BiasCorrection::apply(const Observation& observation) const {
    const auto& raw = observation.weather();
    const auto air = raw.air().corrected(temperatureDelta_, pressureDelta_);
    const LocalWeather weather(air, raw.wind().scaled(windFactor_), raw.precipitation());
    return Observation(observation.stationId(), observation.location(), observation.hour(), weather, observation.quality());
}

double BiasCorrection::estimateTemperatureBias(const Observation& measured, const Observation& reference) const {
    if (measured.hour() != reference.hour()) throw InvalidObservation("Calibration readings must use the same hour.");
    return reference.weather().air().temperature().celsius() - measured.weather().air().temperature().celsius();
}
