#pragma once

#include "core/Location.h"
#include "observations/Observation.h"
#include <cstddef>
#include <vector>

/** @brief Bounded archive for one location with configurable lookback.
 * @ingroup observations
 */
class ObservationHistory {
public:
    ObservationHistory(Location location, std::size_t capacity, int maxLookback);
    /** @brief Insert a matching, newer observation and trim the archive.
     */
    void add(const Observation& observation);
    /** @brief Retrieve recent observations without future data.
     */
    std::vector<Observation> recent(int asOf) const;
    /** @brief Find an observation at an exact hour.
     */
    const Observation& at(int hour) const;

private:
    Location location_;
    std::size_t capacity_;
    int maxLookback_;
    std::vector<Observation> observations_;
};
