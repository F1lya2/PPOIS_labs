#pragma once

#include "forecast/ForecastSeries.h"
#include "core/ForecastWindow.h"
#include <cstddef>
#include <vector>

/** @brief Forecast completeness and confidence within a sampling window.
 * @ingroup reports
 */
class DataCoverage {
public:
    DataCoverage(const ForecastWindow& window, double minimumConfidence, std::size_t minimumSamples);
    /** @brief Find missing or low-confidence sampling hours.
     */
    std::vector<int> missingHours(const ForecastSeries& series) const;
    /** @brief Determine if enough trusted samples are present.
     */
    bool sufficient(const ForecastSeries& series) const;

private:
    ForecastWindow window_;
    double minimumConfidence_;
    std::size_t minimumSamples_;
};
