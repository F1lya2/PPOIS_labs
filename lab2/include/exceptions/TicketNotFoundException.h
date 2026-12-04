#pragma once

#include "exceptions/TheaterException.h"

/// The requested ticket does not exist.
class TicketNotFoundException : public TheaterException {
private:
    int ticketId;

public:
    explicit TicketNotFoundException(int id);
    int getTicketId() const;
};
