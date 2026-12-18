#pragma once

#include "forecast/ForecastPoint.h"
#include "observations/Observation.h"
#include <string>

/** @brief Forecast model that carries the latest conditions forward.
 * @ingroup forecast
 */
class PersistenceModel {
public:
    PersistenceModel(std::string name, double maxConfidence, double hourlyDecay);
    /** @brief Reduce confidence as lead time grows.
     */
    double confidence(int lead) const;
    /** @brief Carry the source weather forward at reduced confidence.
     */
    ForecastPoint predict(const Observation& observation, int hour) const;

private:
    std::string name_;
    double maxConfidence_;
    double hourlyDecay_;
};
