#pragma once

#include "exceptions/TheaterException.h"

/// Seat allocation would exceed hall capacity.
class HallOvercrowdedException : public TheaterException {
private:
    int capacity;
    int soldTickets;

public:
    HallOvercrowdedException(int hallCapacity, int requestedSeats);
    int getCapacity() const;
    int getSoldTickets() const;
};
