#pragma once

#include "observations/BiasCorrection.h"
#include "verification/ErrorMetrics.h"
#include <cstddef>

/** @brief Suggested bounded temperature correction from verified errors.
 * @ingroup verification
 */
class CalibrationReport {
public:
    CalibrationReport(const ErrorMetrics& metrics, std::size_t minCount, double maxCorrection);
    /** @brief Estimate an offset that compensates for signed temperature bias.
     */
    double suggestedDelta() const;
    /** @brief Build a temperature-only calibration correction.
     */
    BiasCorrection correction() const;

private:
    ErrorMetrics metrics_;
    std::size_t minCount_;
    double maxCorrection_;
};
