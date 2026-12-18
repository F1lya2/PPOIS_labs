#pragma once

#include "verification/ErrorMetrics.h"
#include "core/Location.h"
#include "verification/QualityGate.h"
#include <string>

/** @brief Console report for forecast error statistics.
 * @ingroup verification
 */
class VerificationReport {
public:
    VerificationReport(Location location, const ErrorMetrics& metrics, const QualityGate& gate);
    /** @brief Evaluate the measured error against the report quality gate.
     */
    bool accepted() const;
    /** @brief Format sample count and available error metrics.
     */
    std::string render() const;

private:
    Location location_;
    ErrorMetrics metrics_;
    QualityGate gate_;
};
