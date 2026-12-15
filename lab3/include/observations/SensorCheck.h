#pragma once

#include "observations/Observation.h"

/** @brief Configurable sensor plausibility and quality limits.
 * @ingroup observations
 */
class SensorCheck {
public:
    SensorCheck(double minTemp, double maxTemp, double minQuality, double maxGust);
    /** @brief Check the quality score and physical plausibility of a reading.
     */
    bool accepts(const Observation& observation) const;
    void validate(const Observation& observation) const;

private:
    double minTemp_;
    double maxTemp_;
    double minQuality_;
    double maxGust_;
};
