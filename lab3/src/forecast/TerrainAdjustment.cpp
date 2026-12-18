#include "forecast/TerrainAdjustment.h"
#include "observations/AirState.h"
#include "observations/LocalWeather.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <utility>

TerrainAdjustment::TerrainAdjustment(Location source, Location target, double windFactor)
    : source_(std::move(source)), target_(std::move(target)), windFactor_(windFactor) {
    if (!(inRange(windFactor, 0, 2))) throw InvalidForecast("Invalid terrain wind multiplier.");
}

double TerrainAdjustment::elevationChange() const { return source_.coordinate().elevationDifference(target_.coordinate()); }

ForecastPoint TerrainAdjustment::apply(const ForecastPoint& point) const {
    const auto& old = point.weather();
    const auto temperature = old.air().temperature().shifted(0, elevationChange());
    const AirState air(temperature, old.air().humidity(), old.air().pressureHpa());
    return ForecastPoint(point.hour(), LocalWeather(air, old.wind().scaled(windFactor_), old.precipitation()),
                         point.confidence(), point.source());
}
