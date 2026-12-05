#pragma once

#include "schedule/Performance.h"

/** @brief Purchased admission to a specific seat and showing.
 * @ingroup sales
 */
class Ticket {
private:
    friend class BoxOffice;

    int id;
    int performanceId;
    int row;
    int seatNumber;
    Money price;
    std::string customerId;
    bool checkedIn;

    void checkIn(const Performance& show);

public:
    Ticket(int number, const Performance& show, const Seat& seat, const Money& paid, const std::string& customer);
    int getId() const;
    int getPerformanceId() const;
    int getRow() const;
    int getSeatNumber() const;
    const Money& getPrice() const;
    bool isCheckedIn() const;
    bool belongsTo(const std::string& customer) const;
    bool matchesSeat(const Performance& show, const Seat& seat) const;
};
