#pragma once

#include "verification/VerificationSample.h"
#include <cstddef>

/** @brief Accumulated forecast errors for matched samples.
 * @ingroup verification
 */
class ErrorMetrics {
public:
    ErrorMetrics();
    /** @brief Accumulate temperature, wind and probability errors.
     */
    void add(const VerificationSample& sample);
    std::size_t count() const;
    /** @brief Normalize the accumulated error by sample count.
     */
    double temperatureMae() const;
    /** @brief Normalize the accumulated error by sample count.
     */
    double temperatureBias() const;
    /** @brief Normalize the accumulated error by sample count.
     */
    double windMae() const;
    /** @brief Normalize the accumulated error by sample count.
     */
    double brier() const;
    /** @brief Calculate root mean square temperature error.
     */
    double temperatureRmse() const;

private:
    std::size_t count_;
    double temperatureAbs_;
    double temperatureSquared_;
    double temperatureSigned_;
    double windAbs_;
    double brierSum_;
};
