#pragma once

#include "verification/ErrorMetrics.h"
#include <cstddef>
#include <string>

/** @brief Minimum sample count and upper limits for forecast errors.
 * @ingroup verification
 */
class QualityGate {
public:
    QualityGate(std::size_t minCount, double maxMae, double maxBrier);
    /** @brief Check sample count and forecast error limits.
     */
    bool passes(const ErrorMetrics& metrics) const;
    /** @brief Report why a forecast does or does not meet the quality gate.
     */
    std::string status(const ErrorMetrics& metrics) const;

private:
    std::size_t minCount_;
    double maxMae_;
    double maxBrier_;
};
