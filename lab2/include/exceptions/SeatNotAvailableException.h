#pragma once

#include "exceptions/TheaterException.h"

/** @brief The seat is missing or unavailable.
 * @ingroup exceptions
 */
class SeatNotAvailableException : public TheaterException {
private:
    int seatNumber;
    std::string hallName;

public:
    SeatNotAvailableException(int seat, const std::string& hall);
    int getSeatNumber() const;
    const std::string& getHallName() const;
};
