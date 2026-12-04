#include "sales/GroupBooking.h"
#include "exceptions/TheaterException.h"
#include <algorithm>

GroupBooking::GroupBooking(int showId, int minimumGuests)
    : performanceId(showId), minimumSize(minimumGuests) {
    if (showId <= 0 || minimumGuests <= 1) throw TheaterException("Invalid group size or performance ID.");
}

void GroupBooking::add(const Booking& request) {
    if (request.getPerformanceId() != performanceId) throw TheaterException("All requests must be for the same performance.");
    const auto duplicate = std::any_of(requests.begin(), requests.end(), [&](const Booking& existing) {
        return existing.duplicates(request);
    });
    if (duplicate) throw TheaterException("Group already requested this seat.");
    requests.push_back(request);
}

bool GroupBooking::hasMinimumSize() const { return requests.size() >= static_cast<std::size_t>(minimumSize); }

Money GroupBooking::quote(const Performance& performance, const Date& purchaseDate) const {
    if (!hasMinimumSize()) throw TheaterException("Group has not reached its minimum size.");
    Money total(0, performance.getBasePrice().getCurrency());
    for (const auto& request : requests) total = total + request.priceFor(performance, purchaseDate);
    return total;
}
