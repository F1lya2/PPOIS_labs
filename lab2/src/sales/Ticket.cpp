#include "sales/Ticket.h"
#include "exceptions/InvalidPerformanceStateException.h"

Ticket::Ticket(int number, const Performance& show, const Seat& seat, const Money& paid, const std::string& customer)
    : id(number), performanceId(show.getId()), row(seat.getRow()), seatNumber(seat.getNumber()),
  price(paid), customerId(customer), checkedIn(false) {}

int Ticket::getId() const { return id; }

int Ticket::getPerformanceId() const { return performanceId; }

int Ticket::getRow() const { return row; }

int Ticket::getSeatNumber() const { return seatNumber; }

const Money& Ticket::getPrice() const { return price; }

bool Ticket::isCheckedIn() const { return checkedIn; }

bool Ticket::belongsTo(const std::string& customer) const {
    return !customer.empty() && customer == customerId;
}

bool Ticket::matchesSeat(const Performance& show, const Seat& seat) const {
    return show.getId() == performanceId && seat.matchesPosition(row, seatNumber);
}

void Ticket::checkIn(const Performance& show) {
    if (checkedIn || show.getId() != performanceId || !show.isRunning()) {
        throw InvalidPerformanceStateException("check in ticket", show.getTitle());
    }
    checkedIn = true;
}
