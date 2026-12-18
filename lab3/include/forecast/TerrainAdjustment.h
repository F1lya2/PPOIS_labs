#pragma once

#include "forecast/ForecastPoint.h"
#include "core/Location.h"

/** @brief Elevation and wind adjustment between a source and target location.
 * @ingroup forecast
 */
class TerrainAdjustment {
public:
    TerrainAdjustment(Location source, Location target, double windFactor);
    /** @brief Compute the target elevation relative to the source.
     */
    double elevationChange() const;
    /** @brief Adjust temperature by elevation and apply the wind multiplier.
     */
    ForecastPoint apply(const ForecastPoint& point) const;

private:
    Location source_;
    Location target_;
    double windFactor_;
};
