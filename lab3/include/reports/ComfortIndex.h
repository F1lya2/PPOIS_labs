#pragma once

#include "forecast/ForecastPoint.h"

/** @brief Configurable educational outdoor comfort score.
 * @ingroup reports
 */
class ComfortIndex {
public:
    ComfortIndex(double preferredC, double windPenalty, double rainPenalty);
    /** @brief Score an hour using temperature deviation, wind and rain.
     */
    double score(const ForecastPoint& point) const;
    /** @brief Compare the comfort score with a minimum.
     */
    bool suitable(const ForecastPoint& point, double minimum) const;

private:
    double preferredC_;
    double windPenalty_;
    double rainPenalty_;
};
