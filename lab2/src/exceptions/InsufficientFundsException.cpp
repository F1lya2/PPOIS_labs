#include "exceptions/InsufficientFundsException.h"

InsufficientFundsException::InsufficientFundsException(double required, double available)
: TheaterException("Недостаточно средств. Требуется: " + std::to_string(required) + ", доступно: " + std::to_string(available)),
     requiredFunds(required), availableFunds(available) {}
double InsufficientFundsException::getRequiredFunds() const { return requiredFunds; }
double InsufficientFundsException::getAvailableFunds() const { return availableFunds; }
