#include "infrastructure/Seat.h"
#include "exceptions/SeatNotAvailableException.h"

Seat::Seat(int rowNumber, int seatNumber, const std::string& seatCategory)
    : row(rowNumber), number(seatNumber), category(seatCategory), isBooked(false) {
    if (row <= 0 || number <= 0 || category.empty()) throw TheaterException("Invalid seat coordinates or category.");
}
int Seat::getRow() const { return row; }
int Seat::getNumber() const { return number; }
const std::string& Seat::getCategory() const { return category; }
bool Seat::getIsBooked() const { return isBooked; }
void Seat::book() {
    if (isBooked) {
        throw SeatNotAvailableException(number, "Ряд" + std::to_string(row));
    }
    isBooked = true;
}
void Seat::free() {
    isBooked = false;
}

bool Seat::matchesPosition(int rowNumber, int seatNumber) const {
    return row == rowNumber && number == seatNumber;
}
