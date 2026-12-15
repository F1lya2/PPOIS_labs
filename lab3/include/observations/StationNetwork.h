#pragma once

#include "core/Location.h"
#include "observations/Station.h"
#include <cstddef>
#include <map>
#include <string>
#include <vector>

/** @brief Collection of stations with a configurable search radius.
 * @ingroup observations
 */
class StationNetwork {
public:
    StationNetwork(std::size_t limit, double radiusKm);
    /** @brief Register a station and reject duplicate IDs.
     */
    void add(const Station& station);
    /** @brief Find a registered station by ID.
     */
    Station& find(const std::string& id);
    /** @brief Find active stations inside the search radius.
     */
    std::vector<const Station*> nearby(const Location& location) const;

private:
    std::map<std::string, Station> stations_;
    std::size_t limit_;
    double radiusKm_;
};
