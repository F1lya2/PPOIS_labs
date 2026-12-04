#pragma once

#include "exceptions/TheaterException.h"

/// The promotional code or discount is invalid.
class InvalidDiscountException : public TheaterException {
private:
    std::string promoCode;

public:
    explicit InvalidDiscountException(const std::string& code);
    const std::string& getPromoCode() const;
};
