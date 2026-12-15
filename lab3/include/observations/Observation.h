#pragma once

#include "observations/LocalWeather.h"
#include "core/Location.h"
#include <string>

/** @brief Timestamped measurement provided by an identified station.
 * @ingroup observations
 */
class Observation {
public:
    Observation(std::string stationId, Location location, int hour, LocalWeather weather, double quality);
    const std::string& stationId() const;
    const Location& location() const;
    int hour() const;
    const LocalWeather& weather() const;
    double quality() const;
    /** @brief Reject future observations and readings older than the configured age.
     */
    bool isFresh(int asOf, int maxAge) const;
    /** @brief Match an observation to a location.
     */
    bool belongsTo(const Location& location) const;

private:
    std::string stationId_;
    Location location_;
    int hour_;
    LocalWeather weather_;
    double quality_;
};
