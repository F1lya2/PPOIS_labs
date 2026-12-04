#pragma once

#include <string>
#include <vector>
#include "infrastructure/Seat.h"

/// Auditorium and its seating plan.
class Hall {
private:
    std::string name;
    std::vector<Seat> seats;
    int capacity;

    Seat& requireSeat(int row, int number);

public:
    Hall(const std::string& hallName, int maximumCapacity);
    const std::string& getName() const;
    int getCapacity() const;
    const std::vector<Seat>& getSeats() const;
    /// Add a seat if its coordinates are unique and the hall has space.
    void addSeat(const Seat& seat);
    /// Find the first unbooked seat in the requested row.
    Seat* findAvailableSeat(int row);

    const Seat* findSeat(int row, int number) const;
    int countSeatsInCategory(const std::string& category) const;
    int availableSeatCount() const;
    void reserveSeat(int row, int number);
    void releaseSeat(int row, int number);
};
