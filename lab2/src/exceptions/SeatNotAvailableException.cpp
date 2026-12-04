#include "exceptions/SeatNotAvailableException.h"

SeatNotAvailableException::SeatNotAvailableException(int seat, const std::string& hall)
    : TheaterException("Место №" + std::to_string(seat) + " в зале '" + hall + "' уже занято.", hall),
      seatNumber(seat), hallName(hall) {}
int SeatNotAvailableException::getSeatNumber() const { return seatNumber; }
const std::string& SeatNotAvailableException::getHallName() const { return hallName; }
