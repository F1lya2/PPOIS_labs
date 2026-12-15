#pragma once

#include "forecast/ForecastPoint.h"

/** @brief Configurable model warning based on hourly precipitation.
 * @ingroup alerts
 */
class RainRule {
public:
    RainRule(double amount, double probability, double severeAmount);
    /** @brief Check precipitation probability and amount.
     */
    bool matches(const ForecastPoint& point) const;
    /** @brief Choose severity from the configured severe amount.
     */
    int severity(const ForecastPoint& point) const;

private:
    double amount_;
    double probability_;
    double severeAmount_;
};
