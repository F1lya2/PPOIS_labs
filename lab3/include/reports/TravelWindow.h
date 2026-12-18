#pragma once

#include "reports/ComfortIndex.h"
#include "forecast/ForecastSeries.h"
#include "core/ForecastWindow.h"
#include <vector>

/** @brief Search for suitable forecast hours in an interval.
 * @ingroup reports
 */
class TravelWindow {
public:
    TravelWindow(const ForecastWindow& window, const ComfortIndex& index, double minScore);
    /** @brief List hours that meet the outdoor comfort threshold.
     */
    std::vector<int> matchingHours(const ForecastSeries& series) const;
    /** @brief Find the highest-scoring eligible hour.
     */
    int bestHour(const ForecastSeries& series) const;

private:
    ForecastWindow window_;
    ComfortIndex index_;
    double minScore_;
};
