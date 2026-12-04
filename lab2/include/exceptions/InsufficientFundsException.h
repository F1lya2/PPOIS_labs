#pragma once

#include "exceptions/TheaterException.h"

/// The customer has insufficient funds.
class InsufficientFundsException : public TheaterException {
private:
    double requiredFunds;
    double availableFunds;

public:
    InsufficientFundsException(double required, double available);
    double getRequiredFunds() const;
    double getAvailableFunds() const;
};
