#pragma once

#include "exceptions/TheaterException.h"

/** @brief The promotional code or discount is invalid.
 * @ingroup exceptions
 */
class InvalidDiscountException : public TheaterException {
private:
    std::string promoCode;

public:
    explicit InvalidDiscountException(const std::string& code);
    const std::string& getPromoCode() const;
};
