#pragma once

#include "core/Address.h"
#include "schedule/Performance.h"

/** @brief Guest venue and date for a touring production.
 * @ingroup schedule
 */
class TourStop {
private:
    Address venueAddress;
    Hall guestHall;
    Date date;
    double travelCost;

public:
    TourStop(const Address& location, const Hall& hall, const Date& visit, double cost);
    bool accepts(const Address& origin, const Production& production, int expectedAudience) const;
    double travelCostPerViewer(int expectedAudience) const;
};
