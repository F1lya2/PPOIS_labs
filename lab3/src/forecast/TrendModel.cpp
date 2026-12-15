#include "forecast/TrendModel.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <algorithm>

TrendModel::TrendModel(double maxRate, int maxExtrapolation, double confidence)
    : maxRate_(maxRate), maxExtrapolation_(maxExtrapolation), confidence_(confidence) {
    if (!(inRange(maxRate, 0, 10) && inRange(maxExtrapolation, 0, 24) && inRange(confidence, 0, 1))) throw InvalidForecast("Invalid trend model settings.");
}

double TrendModel::rate(const Observation& earlier, const Observation& latest) const {
    if (earlier.hour() >= latest.hour() || !earlier.belongsTo(latest.location())) {
        throw InvalidForecast("Trend requires ordered observations from one location.");
    }
    const double change = latest.weather().air().temperature().celsius() - earlier.weather().air().temperature().celsius();
    return std::clamp(change / (latest.hour() - earlier.hour()), -maxRate_, maxRate_);
}

ForecastPoint TrendModel::predict(const Observation& earlier, const Observation& latest, int hour) const {
    if (hour < latest.hour()) throw InvalidForecast("Trend forecast hour precedes its source.");
    const int lead = std::min(maxExtrapolation_, hour - latest.hour());
    const auto& weather = latest.weather();
    const auto& air = weather.air();
    const double target = std::clamp(air.temperature().celsius() + lead * rate(earlier, latest), -110.0, 80.0);
    return ForecastPoint(hour, weather.withAir(air.corrected(target - air.temperature().celsius(), 0)),
                         confidence_ * latest.quality(), "trend");
}
