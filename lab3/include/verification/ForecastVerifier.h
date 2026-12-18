#pragma once

#include "verification/ErrorMetrics.h"
#include "forecast/ForecastSeries.h"
#include "core/ForecastWindow.h"
#include "observations/ObservationHistory.h"
#include "verification/VerificationSample.h"
#include <vector>

/** @brief Pair a forecast and observation archive over a chosen interval.
 * @ingroup verification
 */
class ForecastVerifier {
public:
    ForecastVerifier(const ForecastWindow& window, double wetMm, double minimumConfidence);
    /** @brief Find eligible pairs with the same location and hour.
     */
    std::vector<VerificationSample> match(const ForecastSeries& forecast, const ObservationHistory& observations) const;
    /** @brief Compute error metrics over matched forecast and observation pairs.
     */
    ErrorMetrics evaluate(const ForecastSeries& forecast, const ObservationHistory& observations) const;

private:
    ForecastWindow window_;
    double wetMm_;
    double minimumConfidence_;
};
