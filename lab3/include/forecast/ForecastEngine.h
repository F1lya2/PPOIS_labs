#pragma once

#include "forecast/ForecastRequest.h"
#include "forecast/ForecastSeries.h"
#include "observations/Observation.h"
#include "observations/ObservationHistory.h"
#include "forecast/PersistenceModel.h"
#include "observations/SensorCheck.h"
#include "forecast/TrendModel.h"
#include <vector>

/** @brief Build a forecast from recent station observations.
 * @ingroup forecast
 */
class ForecastEngine {
public:
    ForecastEngine(PersistenceModel persistence, const TrendModel& trend, const SensorCheck& check, int lookback);
    /** @brief Check that readings support a temperature trend.
     */
    bool supportsTrend(const std::vector<Observation>& observations) const;
    /** @brief Generate an hourly forecast using a trend when available.
     */
    ForecastSeries generate(const ForecastRequest& request, const ObservationHistory& history) const;

private:
    PersistenceModel persistence_;
    TrendModel trend_;
    SensorCheck check_;
    int lookback_;
};
