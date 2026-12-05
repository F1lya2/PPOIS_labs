#pragma once

#include "sales/Discount.h"
#include "schedule/Performance.h"
#include <optional>

/** @brief Request to purchase a seat, optionally using a promotional code.
 * @ingroup sales
 */
class Booking {
private:
    int performanceId;
    int row;
    int seatNumber;
    std::optional<Discount> discount;

public:
    Booking(int showId, int rowNumber, int number, const std::optional<Discount>& promotion = {});
    int getPerformanceId() const;
    int getRow() const;
    int getSeatNumber() const;
    Money priceFor(const Performance& performance, const Date& purchaseDate) const;
    bool duplicates(const Booking& other) const;
};
