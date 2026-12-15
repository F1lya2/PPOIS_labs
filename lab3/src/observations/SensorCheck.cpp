#include "observations/SensorCheck.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include "exceptions/InvalidObservation.h"

SensorCheck::SensorCheck(double minTemp, double maxTemp, double minQuality, double maxGust)
    : minTemp_(minTemp), maxTemp_(maxTemp), minQuality_(minQuality), maxGust_(maxGust) {
    if (!(inRange(minTemp, -110, 80) && inRange(maxTemp, minTemp, 80) && inRange(minQuality, 0, 1) && inRange(maxGust, 0, 500))) throw InvalidMeasurement("Invalid sensor quality limits.");
}

bool SensorCheck::accepts(const Observation& observation) const {
    const auto& weather = observation.weather();
    return inRange(weather.air().temperature().celsius(), minTemp_, maxTemp_)
        && observation.quality() >= minQuality_ && weather.wind().gust() <= maxGust_;
}

void SensorCheck::validate(const Observation& observation) const {
    if (!accepts(observation)) throw InvalidObservation("Observation failed sensor quality checks.");
}
