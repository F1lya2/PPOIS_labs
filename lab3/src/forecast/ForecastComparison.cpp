#include "forecast/ForecastComparison.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <cmath>
#include <utility>

ForecastComparison::ForecastComparison(ForecastPoint baseline, ForecastPoint updated, double tolerance)
    : baseline_(std::move(baseline)), updated_(std::move(updated)), tolerance_(tolerance) {
    if (!(baseline_.hour() == updated_.hour() && inRange(tolerance, 0, 100))) throw InvalidForecast("Forecast comparison requires the same hour and valid tolerance.");
}

double ForecastComparison::temperatureChange() const { return updated_.weather().air().temperature().celsius() - baseline_.weather().air().temperature().celsius(); }

bool ForecastComparison::significant() const { return std::abs(temperatureChange()) > tolerance_; }

double ForecastComparison::probabilityChange() const { return updated_.weather().precipitation().probability() - baseline_.weather().precipitation().probability(); }
