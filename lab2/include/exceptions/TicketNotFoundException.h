#pragma once

#include "exceptions/TheaterException.h"

/** @brief The requested ticket does not exist.
 * @ingroup exceptions
 */
class TicketNotFoundException : public TheaterException {
private:
    int ticketId;

public:
    explicit TicketNotFoundException(int id);
    int getTicketId() const;
};
