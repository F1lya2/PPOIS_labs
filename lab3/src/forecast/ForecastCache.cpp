#include "forecast/ForecastCache.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingForecast.h"
#include <algorithm>

ForecastCache::ForecastCache(std::size_t limit, int ttl)
    : limit_(limit), ttl_(ttl) {
    if (!(limit > 0 && inRange(ttl, 0, 168))) throw InvalidForecast("Invalid forecast cache settings.");
}

void ForecastCache::put(const ForecastSeries& forecast) {
    const auto& id = forecast.location().id();
    const auto previous = entries_.find(id);
    if (previous != entries_.end() && previous->second.issuedAt() > forecast.issuedAt()) {
        throw InvalidForecast("Cannot replace a newer forecast.");
    }
    if (previous == entries_.end() && entries_.size() == limit_) {
        const auto oldest = std::min_element(entries_.begin(), entries_.end(), [](const auto& a, const auto& b) {
            return a.second.issuedAt() < b.second.issuedAt();
        });
        entries_.emplace(id, forecast);
        entries_.erase(oldest);
        return;
    }
    entries_.insert_or_assign(id, forecast);
}

const ForecastSeries& ForecastCache::get(const Location& location, int asOf) const {
    const auto found = entries_.find(location.id());
    if (found == entries_.end() || asOf < found->second.issuedAt() || asOf - found->second.issuedAt() > ttl_) {
        throw MissingForecast("Forecast is missing or expired for " + location.id() + ".");
    }
    return found->second;
}

bool ForecastCache::erase(const Location& location) { return entries_.erase(location.id()) != 0; }
