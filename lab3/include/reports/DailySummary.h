#pragma once

#include "forecast/ForecastPoint.h"
#include "reports/RainAccumulator.h"
#include "reports/TemperatureRange.h"
#include "reports/WindSummary.h"
#include <cstddef>
#include <vector>

/** @brief Weather statistics for the selected day or subinterval.
 * @ingroup reports
 */
class DailySummary {
public:
    DailySummary(const std::vector<ForecastPoint>& points);
    const TemperatureRange& temperatures() const;
    const RainAccumulator& rain() const;
    const WindSummary& wind() const;
    std::size_t sampleCount() const;
    /** @brief Identify forecast points on both sides of freezing.
     */
    bool hasFreezeThaw() const;
    /** @brief Evaluate combined gust and expected rain limits.
     */
    bool meetsOutdoorLimits(double maxGust, double maxExpectedRain) const;

private:
    TemperatureRange temperatures_;
    RainAccumulator rain_;
    WindSummary wind_;
    std::size_t sampleCount_;
};
