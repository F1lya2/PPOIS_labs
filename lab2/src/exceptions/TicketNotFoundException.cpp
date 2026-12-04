#include "exceptions/TicketNotFoundException.h"

TicketNotFoundException::TicketNotFoundException(int id)
    : TheaterException("Билет с ID " + std::to_string(id) + " не найден."), ticketId(id) {}
int TicketNotFoundException::getTicketId() const { return ticketId; }
