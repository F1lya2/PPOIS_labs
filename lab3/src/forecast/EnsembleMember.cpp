#include "forecast/EnsembleMember.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <utility>

EnsembleMember::EnsembleMember(std::string name, double weight, ForecastSeries series)
    : name_(std::move(name)), weight_(weight), series_(std::move(series)) {
    if (!(!name_.empty() && inRange(weight, 0.001, 1000))) throw InvalidForecast("Invalid ensemble member weight or name.");
}

const std::string& EnsembleMember::name() const { return name_; }

const ForecastSeries& EnsembleMember::series() const { return series_; }

double EnsembleMember::weightedTemperature(int hour) const { return series_.at(hour).weather().air().temperature().celsius() * weight_; }

double EnsembleMember::effectiveWeight(int hour, double confidence) const { return series_.at(hour).trusted(confidence) ? weight_ : 0; }
