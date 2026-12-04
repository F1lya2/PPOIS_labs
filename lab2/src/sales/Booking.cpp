#include "sales/Booking.h"
#include "exceptions/TheaterException.h"

Booking::Booking(int showId, int rowNumber, int number, const std::optional<Discount>& promotion)
    : performanceId(showId), row(rowNumber), seatNumber(number), discount(promotion) {
    if (showId <= 0 || row <= 0 || seatNumber <= 0) throw TheaterException("Invalid booking coordinates.");
}

int Booking::getPerformanceId() const { return performanceId; }

int Booking::getRow() const { return row; }

int Booking::getSeatNumber() const { return seatNumber; }

Money Booking::priceFor(const Performance& performance, const Date& purchaseDate) const {
    if (performance.getId() != performanceId) throw TheaterException("Booking refers to a different performance.");
    const auto& price = performance.getBasePrice();
    return discount ? discount->apply(price, purchaseDate) : price;
}

bool Booking::duplicates(const Booking& other) const {
    return performanceId == other.performanceId && row == other.row && seatNumber == other.seatNumber;
}
