#pragma once

#include "forecast/ForecastPoint.h"
#include "core/Location.h"

/** @brief Configurable daily temperature reference for a location.
 * @ingroup forecast
 */
class Climatology {
public:
    Climatology(Location location, double dailyMean, double amplitude, int peakHour);
    /** @brief Evaluate the reference daily temperature cycle.
     */
    double temperatureAt(int utcHour) const;
    /** @brief Compare a forecast with the daily reference.
     */
    double anomaly(const ForecastPoint& point) const;

private:
    Location location_;
    double dailyMean_;
    double amplitude_;
    int peakHour_;
};
