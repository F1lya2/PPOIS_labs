#pragma once

#include "core/Temperature.h"

/** @brief Air temperature, relative humidity and pressure.
 * @ingroup observations
 */
class AirState {
public:
    AirState(const Temperature& temperature, double humidity, double pressureHpa);
    const Temperature& temperature() const;
    double humidity() const;
    double pressureHpa() const;
    /** @brief Compare relative humidity with a configured threshold.
     */
    bool humid(double threshold) const;
    /** @brief Apply temperature and pressure bias corrections.
     */
    AirState corrected(double temperatureDelta, double pressureDelta) const;

private:
    Temperature temperature_;
    double humidity_;
    double pressureHpa_;
};
