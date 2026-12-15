#include "observations/Observation.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidObservation.h"
#include <utility>

Observation::Observation(std::string stationId, Location location, int hour, LocalWeather weather, double quality)
    : stationId_(std::move(stationId)), location_(std::move(location)), hour_(hour), weather_(std::move(weather)), quality_(quality) {
    if (!(!stationId_.empty() && inRange(hour, 0, maxSimulationHour) && inRange(quality, 0, 1))) throw InvalidObservation("Invalid station ID, observation hour or quality.");
}

const std::string& Observation::stationId() const { return stationId_; }

const Location& Observation::location() const { return location_; }

int Observation::hour() const { return hour_; }

const LocalWeather& Observation::weather() const { return weather_; }

double Observation::quality() const { return quality_; }

bool Observation::isFresh(int asOf, int maxAge) const { return asOf >= hour_ && static_cast<long long>(asOf) - hour_ <= maxAge; }

bool Observation::belongsTo(const Location& location) const { return location_.id() == location.id(); }
