#pragma once

#include "reports/ComfortIndex.h"
#include "reports/DailySummary.h"
#include "forecast/ForecastSeries.h"
#include "core/ForecastWindow.h"
#include <string>
#include <vector>

/** @brief Presentation-ready summaries for one forecast interval.
 * @ingroup reports
 */
class ForecastReport {
public:
    ForecastReport(ForecastSeries series, const ForecastWindow& window, double comfortMinimum);
    /** @brief Calculate the interval summary.
     */
    DailySummary summarize() const;
    /** @brief Format the forecast summary for the console.
     */
    std::string render() const;
    /** @brief Find hours suitable for the report comfort score.
     */
    std::vector<int> comfortableHours(const ComfortIndex& index) const;

private:
    ForecastSeries series_;
    ForecastWindow window_;
    double comfortMinimum_;
};
