#pragma once

#include "forecast/ForecastPoint.h"
#include <cstddef>
#include <vector>

/** @brief Wind statistics for a group of forecast points.
 * @ingroup reports
 */
class WindSummary {
public:
    WindSummary(const std::vector<ForecastPoint>& points);
    double maxGust() const;
    double meanSpeed() const;
    /** @brief Check peak gusts against a limit.
     */
    bool meetsGustLimit(double limit) const;
    /** @brief Calculate excess peak gust speed.
     */
    double gustExcess(double limit) const;

private:
    double maxGust_;
    double meanSpeed_;
    std::size_t count_;
};
