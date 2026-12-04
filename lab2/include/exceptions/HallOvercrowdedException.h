#pragma once

#include "exceptions/TheaterException.h"

/** @brief Seat allocation would exceed hall capacity.
 * @ingroup exceptions
 */
class HallOvercrowdedException : public TheaterException {
private:
    int capacity;
    int soldTickets;

public:
    HallOvercrowdedException(int hallCapacity, int requestedSeats);
    int getCapacity() const;
    int getSoldTickets() const;
};
