#pragma once

#include <string>

/** @brief Numbered auditorium seat.
 * @ingroup infrastructure
 */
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
    /** @brief Reserve the seat. Throws SeatNotAvailableException if already booked.
     */
    void book();
    /** @brief Make the seat available again after a refund.
     */
    void free();

    bool matchesPosition(int rowNumber, int seatNumber) const;
};
