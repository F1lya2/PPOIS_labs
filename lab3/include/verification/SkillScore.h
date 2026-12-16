#pragma once

#include "verification/ErrorMetrics.h"

/** @brief Compare a forecast error against a positive baseline.
 * @ingroup verification
 */
class SkillScore {
public:
    SkillScore(const ErrorMetrics& model, const ErrorMetrics& baseline, double tolerance);
    /** @brief Calculate relative improvement in temperature MAE.
     */
    double temperatureSkill() const;
    /** @brief Check whether relative improvement exceeds tolerance.
     */
    bool improves() const;

private:
    ErrorMetrics model_;
    ErrorMetrics baseline_;
    double tolerance_;
};
