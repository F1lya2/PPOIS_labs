#pragma once

#include "sales/Booking.h"
#include <vector>

/** @brief Validated set of seat requests for a single performance.
 * @ingroup sales
 */
class GroupBooking {
private:
    int performanceId;
    int minimumSize;
    std::vector<Booking> requests;

public:
    GroupBooking(int showId, int minimumGuests);
    void add(const Booking& request);
    bool hasMinimumSize() const;
    Money quote(const Performance& performance, const Date& purchaseDate) const;
};
