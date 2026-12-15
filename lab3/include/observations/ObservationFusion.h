#pragma once

#include "core/Location.h"
#include "observations/Observation.h"
#include "observations/SensorCheck.h"
#include "observations/StationNetwork.h"

/** @brief Select a reliable, recent source and adjust it to a target location.
 * @ingroup observations
 */
class ObservationFusion {
public:
    ObservationFusion(const SensorCheck& check, int maxAge, double distancePenalty);
    /** @brief Rank a fresh source by quality and distance.
     */
    double score(const Observation& observation, const Location& target, int asOf) const;
    /** @brief Choose the highest-ranked registered station source.
     */
    Observation select(const StationNetwork& network, const Location& target, int asOf) const;

private:
    SensorCheck check_;
    int maxAge_;
    double distancePenalty_;
};
