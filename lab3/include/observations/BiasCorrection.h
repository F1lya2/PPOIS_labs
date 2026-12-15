#pragma once

#include "observations/Observation.h"

/** @brief Station calibration offsets for temperature, pressure and wind.
 * @ingroup observations
 */
class BiasCorrection {
public:
    BiasCorrection(double temperatureDelta, double pressureDelta, double windFactor);
    /** @brief Apply the correction while preserving provenance.
     */
    Observation apply(const Observation& observation) const;
    /** @brief Estimate a correction from paired readings.
     */
    double estimateTemperatureBias(const Observation& measured, const Observation& reference) const;

private:
    double temperatureDelta_;
    double pressureDelta_;
    double windFactor_;
};
