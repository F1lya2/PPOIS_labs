#include "schedule/TourStop.h"
#include "exceptions/TheaterException.h"
#include <cmath>

TourStop::TourStop(const Address& location, const Hall& hall, const Date& visit, double cost)
    : venueAddress(location), guestHall(hall), date(visit), travelCost(cost) {
    if (!location.isComplete() || !std::isfinite(cost) || cost < 0) throw TheaterException("Invalid tour stop details.");
}

bool TourStop::accepts(const Address& origin, const Production& production, int expectedAudience) const {
    return expectedAudience > 0 && expectedAudience <= guestHall.availableSeatCount()
        && !venueAddress.isInCity(origin.getCity()) && production.isReadyOn(date);
}

double TourStop::travelCostPerViewer(int expectedAudience) const {
    if (expectedAudience <= 0) throw TheaterException("Expected audience must be positive.");
    return travelCost / expectedAudience;
}
