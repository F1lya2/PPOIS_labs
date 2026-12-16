#pragma once

#include "forecast/ForecastPoint.h"
#include <cstddef>
#include <vector>

/** @brief Hourly precipitation totals and count of wet forecast points.
 * @ingroup reports
 */
class RainAccumulator {
public:
    RainAccumulator(const std::vector<ForecastPoint>& points, double threshold);
    double expectedMm() const;
    std::size_t wetCount() const;
    /** @brief Check whether any sampled hour reaches the rain probability threshold.
     */
    bool reachesProbability(double threshold) const;
    /** @brief Estimate water collected from the expected depth.
     */
    double collectionLiters(double areaM2) const;

private:
    double expectedMm_;
    double maxProbability_;
    std::size_t wetCount_;
};
