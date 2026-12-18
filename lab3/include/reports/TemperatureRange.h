#pragma once

#include "forecast/ForecastPoint.h"
#include <cstddef>
#include <vector>

/** @brief Temperature extrema and mean for a selected forecast interval.
 * @ingroup reports
 */
class TemperatureRange {
public:
    TemperatureRange(const std::vector<ForecastPoint>& points);
    double min() const;
    double max() const;
    double mean() const;
    /** @brief Calculate the difference between temperature extrema.
     */
    double amplitude() const;
    /** @brief Detect a crossing of a specified temperature.
     */
    bool crosses(double threshold) const;

private:
    double min_;
    double max_;
    double mean_;
    std::size_t count_;
};
