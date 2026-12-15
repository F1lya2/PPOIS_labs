#pragma once

#include "forecast/ForecastSeries.h"
#include <string>

/** @brief Named forecast series with a positive weighting factor.
 * @ingroup forecast
 */
class EnsembleMember {
public:
    EnsembleMember(std::string name, double weight, ForecastSeries series);
    const std::string& name() const;
    const ForecastSeries& series() const;
    /** @brief Compute a member contribution to the temperature mean.
     */
    double weightedTemperature(int hour) const;
    /** @brief Exclude ensemble members below the required confidence.
     */
    double effectiveWeight(int hour, double confidence) const;

private:
    std::string name_;
    double weight_;
    ForecastSeries series_;
};
