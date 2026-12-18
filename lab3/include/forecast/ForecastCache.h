#pragma once

#include "forecast/ForecastSeries.h"
#include "core/Location.h"
#include <cstddef>
#include <map>
#include <string>

/** @brief Capacity-limited store of forecasts with an expiry interval.
 * @ingroup forecast
 */
class ForecastCache {
public:
    ForecastCache(std::size_t limit, int ttl);
    /** @brief Store the latest forecast and evict the oldest location when full.
     */
    void put(const ForecastSeries& forecast);
    /** @brief Retrieve a forecast that was valid at the given hour.
     */
    const ForecastSeries& get(const Location& location, int asOf) const;
    /** @brief Invalidate a location forecast.
     */
    bool erase(const Location& location);

private:
    std::map<std::string, ForecastSeries> entries_;
    std::size_t limit_;
    int ttl_;
};
