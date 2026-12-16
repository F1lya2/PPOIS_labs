#pragma once

#include "forecast/ForecastPoint.h"
#include "observations/Observation.h"

/** @brief Paired forecast, observation and wet-hour definition.
 * @ingroup verification
 */
class VerificationSample {
public:
    VerificationSample(ForecastPoint forecast, Observation observation, double wetMm);
    /** @brief Calculate forecast temperature minus observed temperature.
     */
    double temperatureError() const;
    /** @brief Calculate forecast sustained wind minus observation.
     */
    double windError() const;
    /** @brief Compare rain probability with the observed binary outcome.
     */
    double precipitationError() const;

private:
    ForecastPoint forecast_;
    Observation observation_;
    double wetMm_;
};
