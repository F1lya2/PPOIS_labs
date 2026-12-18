#pragma once

#include "observations/LocalWeather.h"
#include <string>

/** @brief A prediction for one hour with confidence and model provenance.
 * @ingroup forecast
 */
class ForecastPoint {
public:
    ForecastPoint(int hour, LocalWeather weather, double confidence, std::string source);
    int hour() const;
    const LocalWeather& weather() const;
    double confidence() const;
    const std::string& source() const;
    /** @brief Check the point against a confidence threshold.
     */
    bool trusted(double minimum) const;
    /** @brief Check forecast precipitation against the required probability.
     */
    bool isWet(double probability) const;

private:
    int hour_;
    LocalWeather weather_;
    double confidence_;
    std::string source_;
};
