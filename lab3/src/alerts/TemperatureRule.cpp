#include "alerts/TemperatureRule.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"

TemperatureRule::TemperatureRule(double low, double high, double minConfidence)
    : low_(low), high_(high), minConfidence_(minConfidence) {
    if (!(inRange(low, -110, 79) && inRange(high, low + 1, 80) && inRange(minConfidence, 0, 1))) throw InvalidAlert("Invalid temperature warning thresholds.");
}

std::string TemperatureRule::category(const ForecastPoint& point) const {
    if (!point.trusted(minConfidence_)) return "";
    const auto temperature = point.weather().air().temperature().celsius();
    if (temperature <= low_) return "cold";
    return temperature >= high_ ? "heat" : "";
}

int TemperatureRule::severity(const ForecastPoint& point) const {
    const auto temperature = point.weather().air().temperature().celsius();
    return temperature <= low_ - 5 || temperature >= high_ + 5 ? 3 : 1;
}
