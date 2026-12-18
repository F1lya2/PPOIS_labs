#include "forecast/ForecastPoint.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <utility>

ForecastPoint::ForecastPoint(int hour, LocalWeather weather, double confidence, std::string source)
    : hour_(hour), weather_(std::move(weather)), confidence_(confidence), source_(std::move(source)) {
    if (!(inRange(hour, 0, maxSimulationHour) && inRange(confidence, 0, 1) && !source_.empty())) throw InvalidForecast("Invalid forecast point.");
}

int ForecastPoint::hour() const { return hour_; }

const LocalWeather& ForecastPoint::weather() const { return weather_; }

double ForecastPoint::confidence() const { return confidence_; }

const std::string& ForecastPoint::source() const { return source_; }

bool ForecastPoint::trusted(double minimum) const { return confidence_ >= minimum; }

bool ForecastPoint::isWet(double probability) const { return weather_.precipitation().likely(probability); }
