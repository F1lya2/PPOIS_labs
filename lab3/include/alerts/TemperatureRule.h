#pragma once

#include "forecast/ForecastPoint.h"
#include <string>

/** @brief Configurable low and high temperature warnings.
 * @ingroup alerts
 */
class TemperatureRule {
public:
    TemperatureRule(double low, double high, double minConfidence);
    /** @brief Classify a temperature warning from model thresholds.
     */
    std::string category(const ForecastPoint& point) const;
    /** @brief Raise severity if temperature exceeds the threshold by another five degrees.
     */
    int severity(const ForecastPoint& point) const;

private:
    double low_;
    double high_;
    double minConfidence_;
};
