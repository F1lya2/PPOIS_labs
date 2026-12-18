#pragma once

#include "alerts/AlertPolicy.h"
#include "forecast/ForecastSeries.h"
#include "alerts/WeatherAlert.h"
#include <cstddef>
#include <string>
#include <vector>

/** @brief Scan forecasts and collect qualifying simulation alerts.
 * @ingroup alerts
 */
class AlertCenter {
public:
    AlertCenter(const AlertPolicy& policy, int minSeverity, std::size_t limit);
    /** @brief Collect warnings in time order up to a configured limit.
     */
    std::vector<WeatherAlert> scan(const ForecastSeries& series) const;
    /** @brief Count emitted warnings of a category.
     */
    std::size_t countFor(const ForecastSeries& series, const std::string& category) const;

private:
    AlertPolicy policy_;
    int minSeverity_;
    std::size_t limit_;
};
