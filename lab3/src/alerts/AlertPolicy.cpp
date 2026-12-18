#include "alerts/AlertPolicy.h"
#include "core/Temperature.h"

AlertPolicy::AlertPolicy(const WindRule& wind, const RainRule& rain, const TemperatureRule& temperature, bool temperatureEnabled)
    : wind_(wind), rain_(rain), temperature_(temperature), temperatureEnabled_(temperatureEnabled) {}

std::vector<WeatherAlert> AlertPolicy::evaluate(const Location& location, const ForecastPoint& point) const {
    std::vector<WeatherAlert> alerts;
    if (wind_.matches(point)) alerts.emplace_back("wind", location, point.hour(), wind_.severity(point), "High gusts");
    if (rain_.matches(point)) alerts.emplace_back("precip", location, point.hour(), rain_.severity(point), "Heavy precipitation");
    const auto kind = temperatureEnabled_ ? temperature_.category(point) : "";
    if (!kind.empty()) alerts.emplace_back(kind, location, point.hour(), temperature_.severity(point), "Temperature threshold");
    return alerts;
}

bool AlertPolicy::wouldAlert(const Location& location, const ForecastPoint& point) const { return !evaluate(location, point).empty(); }
