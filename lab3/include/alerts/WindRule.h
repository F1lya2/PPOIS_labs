#pragma once

#include "forecast/ForecastPoint.h"

/** @brief Configurable model warning based on forecast gusts.
 * @ingroup alerts
 */
class WindRule {
public:
    WindRule(double limit, double severeLimit, double minConfidence);
    /** @brief Check wind gusts and forecast confidence.
     */
    bool matches(const ForecastPoint& point) const;
    /** @brief Choose severity from the configured severe gust threshold.
     */
    int severity(const ForecastPoint& point) const;

private:
    double limit_;
    double severeLimit_;
    double minConfidence_;
};
