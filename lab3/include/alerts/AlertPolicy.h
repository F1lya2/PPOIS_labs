#pragma once

#include "forecast/ForecastPoint.h"
#include "core/Location.h"
#include "alerts/RainRule.h"
#include "alerts/TemperatureRule.h"
#include "alerts/WeatherAlert.h"
#include "alerts/WindRule.h"
#include <vector>

/** @brief Set of enabled weather warning rules.
 * @ingroup alerts
 */
class AlertPolicy {
public:
    AlertPolicy(const WindRule& wind, const RainRule& rain, const TemperatureRule& temperature, bool temperatureEnabled);
    /** @brief Apply the active rules to a forecast point.
     */
    std::vector<WeatherAlert> evaluate(const Location& location, const ForecastPoint& point) const;
    /** @brief Determine whether any warning rule triggers.
     */
    bool wouldAlert(const Location& location, const ForecastPoint& point) const;

private:
    WindRule wind_;
    RainRule rain_;
    TemperatureRule temperature_;
    bool temperatureEnabled_;
};
