#pragma once

#include "exceptions/TheaterException.h"

/// The seat is missing or unavailable.
class SeatNotAvailableException : public TheaterException {
private:
    int seatNumber;
    std::string hallName;

public:
    SeatNotAvailableException(int seat, const std::string& hall);
    int getSeatNumber() const;
    const std::string& getHallName() const;
};
