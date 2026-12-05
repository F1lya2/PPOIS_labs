#include "sales/BoxOffice.h"
#include "exceptions/TheaterException.h"
#include "exceptions/TicketNotFoundException.h"
#include "exceptions/SeatNotAvailableException.h"
#include <limits>
#include <utility>

BoxOffice::BoxOffice(const std::string& venue)
    : schedule(venue), nextTicketId(1) {}

Schedule& BoxOffice::getSchedule() { return schedule; }

int BoxOffice::sell(const Booking& booking, const Spectator& spectator, Wallet& wallet, const Date& today) {
    if (nextTicketId == std::numeric_limits<int>::max()) throw TheaterException("Ticket ID range exhausted.");
    auto& show = schedule.find(booking.getPerformanceId());
    show.ensureSelling();
    const auto& slot = show.getSlot();
    if (slot.getDate() < today) throw TheaterException("This performance is in the past.");
    show.checkAudience(spectator);
    checkOwner(spectator, wallet);
    const Seat& seat = availableSeat(show, booking);
    const Money price = booking.priceFor(show, today);
    Wallet updated(wallet);
    updated.pay(price);
    const int ticketId = nextTicketId;
    Ticket ticket(ticketId, show, seat, price, wallet.getOwnerId());
    registerSale(show, seat, std::move(ticket));
    wallet = std::move(updated);
    ++nextTicketId;
    return ticketId;
}

void BoxOffice::registerSale(Performance& show, const Seat& seat, Ticket ticket) {
    const int ticketId = ticket.getId();
    const auto inserted = tickets.emplace(ticketId, std::move(ticket));
    try {
        show.reserveSeat(seat.getRow(), seat.getNumber());
    } catch (...) {
        tickets.erase(inserted.first);
        throw;
    }
}

void BoxOffice::refund(int ticketId, Wallet& wallet) {
    const Ticket& ticket = findTicket(ticketId);
    if (!ticket.belongsTo(wallet.getOwnerId())) throw TheaterException("Wallet owner does not match ticket.");
    auto& show = schedule.find(ticket.getPerformanceId());
    show.ensureRefundable();
    Wallet updated(wallet);
    updated.credit(ticket.getPrice());
    show.releaseSeat(ticket.getRow(), ticket.getSeatNumber());
    wallet = std::move(updated);
    tickets.erase(ticketId);
}

void BoxOffice::admit(int ticketId) {
    auto& ticket = mutableTicket(ticketId);
    const auto& show = schedule.find(ticket.getPerformanceId());
    ticket.checkIn(show);
}

const Ticket& BoxOffice::findTicket(int ticketId) const {
    const auto found = tickets.find(ticketId);
    if (found == tickets.end()) throw TicketNotFoundException(ticketId);
    return found->second;
}

const std::map<int, Ticket>& BoxOffice::getTickets() const { return tickets; }

Ticket& BoxOffice::mutableTicket(int ticketId) {
    const auto found = tickets.find(ticketId);
    if (found == tickets.end()) throw TicketNotFoundException(ticketId);
    return found->second;
}

const Seat& BoxOffice::availableSeat(const Performance& show, const Booking& booking) const {
    const auto& hall = show.getHall();
    const auto* seat = hall.findSeat(booking.getRow(), booking.getSeatNumber());
    if (!seat || seat->getIsBooked()) throw SeatNotAvailableException(booking.getSeatNumber(), hall.getName());
    return *seat;
}

void BoxOffice::checkOwner(const Spectator& spectator, const Wallet& wallet) const {
    const auto& contact = spectator.getContact();
    if (!contact.hasValidEmail() || contact.getEmail() != wallet.getOwnerId()) {
        throw TheaterException("Wallet owner must match the spectator email.");
    }
}
