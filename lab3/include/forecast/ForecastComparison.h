#pragma once

#include "forecast/ForecastPoint.h"

/** @brief Changes between two forecast points for the same hour.
 * @ingroup forecast
 */
class ForecastComparison {
public:
    ForecastComparison(ForecastPoint baseline, ForecastPoint updated, double tolerance);
    /** @brief Calculate the signed forecast revision.
     */
    double temperatureChange() const;
    /** @brief Flag revisions above the configured tolerance.
     */
    bool significant() const;
    /** @brief Calculate the change in precipitation probability.
     */
    double probabilityChange() const;

private:
    ForecastPoint baseline_;
    ForecastPoint updated_;
    double tolerance_;
};
