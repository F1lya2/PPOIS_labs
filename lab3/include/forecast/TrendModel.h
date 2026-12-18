#pragma once

#include "forecast/ForecastPoint.h"
#include "observations/Observation.h"

/** @brief Forecast model with a capped empirical temperature trend.
 * @ingroup forecast
 */
class TrendModel {
public:
    TrendModel(double maxRate, int maxExtrapolation, double confidence);
    /** @brief Calculate the bounded hourly rate of temperature change.
     */
    double rate(const Observation& earlier, const Observation& latest) const;
    /** @brief Extrapolate temperature from observed changes.
     */
    ForecastPoint predict(const Observation& earlier, const Observation& latest, int hour) const;

private:
    double maxRate_;
    int maxExtrapolation_;
    double confidence_;
};
