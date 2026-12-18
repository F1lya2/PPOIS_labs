#include "forecast/PersistenceModel.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <algorithm>
#include <utility>

PersistenceModel::PersistenceModel(std::string name, double maxConfidence, double hourlyDecay)
    : name_(std::move(name)), maxConfidence_(maxConfidence), hourlyDecay_(hourlyDecay) {
    if (!(!name_.empty() && inRange(maxConfidence, 0, 1) && inRange(hourlyDecay, 0, 1))) throw InvalidForecast("Invalid persistence model settings.");
}

double PersistenceModel::confidence(int lead) const { return std::max(0.0, maxConfidence_ - std::max(0, lead) * hourlyDecay_); }

ForecastPoint PersistenceModel::predict(const Observation& observation, int hour) const {
    if (hour < observation.hour()) throw InvalidForecast("Cannot predict before the source observation.");
    return ForecastPoint(hour, observation.weather(), confidence(hour - observation.hour()) * observation.quality(), name_);
}
