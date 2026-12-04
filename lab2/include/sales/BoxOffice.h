#pragma once

#include "schedule/Schedule.h"
#include "sales/Booking.h"
#include "sales/Ticket.h"
#include "sales/Wallet.h"

/** @brief Ticket issuance, refunds and admissions for a schedule.
 * @ingroup sales
 */
class BoxOffice {
private:
    Schedule schedule;
    std::map<int, Ticket> tickets;
    int nextTicketId;

    void registerSale(Performance& show, const Seat& seat, Ticket ticket);
    Ticket& mutableTicket(int ticketId);
    const Seat& availableSeat(const Performance& show, const Booking& booking) const;
    void checkOwner(const Spectator& spectator, const Wallet& wallet) const;

public:
    explicit BoxOffice(const std::string& venue);
    Schedule& getSchedule();
    BoxOffice(const BoxOffice&) = delete;
    BoxOffice& operator=(const BoxOffice&) = delete;
    /** @brief Charge the wallet and issue a ticket for an available seat.
     */
    int sell(const Booking& booking, const Spectator& spectator, Wallet& wallet, const Date& today);
    /** @brief Return the paid amount and release the seat before the showing starts.
     */
    void refund(int ticketId, Wallet& wallet);
    /** @brief Register the first admission for a ticket while its showing is running.
     */
    void admit(int ticketId);
    const Ticket& findTicket(int ticketId) const;
    const std::map<int, Ticket>& getTickets() const;
};
