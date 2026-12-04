#pragma once

#include <string>

/// Numbered auditorium seat.
class Seat {
private:
    int row;
    int number;
    std::string category;
    bool isBooked;

public:
    Seat(int rowNumber, int seatNumber, const std::string& seatCategory);
    int getRow() const;
    int getNumber() const;
    const std::string& getCategory() const;
    bool getIsBooked() const;
    /// Reserve the seat. Throws SeatNotAvailableException if already booked.
    void book();
    /// Make the seat available again after a refund.
    void free();

    bool matchesPosition(int rowNumber, int seatNumber) const;
};
