#pragma once

#include "forecast/EnsembleMember.h"
#include <cstddef>
#include <vector>

/** @brief Collection of forecasts for a common location.
 * @ingroup forecast
 */
class EnsembleForecast {
public:
    EnsembleForecast(std::size_t limit, double minConfidence);
    /** @brief Register compatible forecast members.
     */
    void add(const EnsembleMember& member);
    /** @brief Calculate the weighted ensemble temperature.
     */
    double meanTemperature(int hour) const;

private:
    std::vector<EnsembleMember> members_;
    std::size_t limit_;
    double minConfidence_;
};
