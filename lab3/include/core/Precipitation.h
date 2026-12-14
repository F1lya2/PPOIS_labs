#pragma once

#include <string>

/** @brief Hourly precipitation probability, amount and phase.
 * @ingroup core
 */
class Precipitation {
public:
    Precipitation(double probability, double amountMm, std::string phase);
    double probability() const;
    double amountMm() const;
    const std::string& phase() const;
    /** @brief Check whether precipitation reaches a probability threshold.
     */
    bool likely(double threshold) const;
    /** @brief Calculate probability-weighted precipitation.
     */
    double expectedMm() const;

private:
    double probability_;
    double amountMm_;
    std::string phase_;
};
