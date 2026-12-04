#pragma once

#include "exceptions/TheaterException.h"

/** @brief The customer has insufficient funds.
 * @ingroup exceptions
 */
class InsufficientFundsException : public TheaterException {
private:
    double requiredFunds;
    double availableFunds;

public:
    InsufficientFundsException(double required, double available);
    double getRequiredFunds() const;
    double getAvailableFunds() const;
};
