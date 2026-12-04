#include "exceptions/InvalidDiscountException.h"

InvalidDiscountException::InvalidDiscountException(const std::string& code)
    : TheaterException("Промокод '" + code + "' недействителен."), promoCode(code) {}
const std::string& InvalidDiscountException::getPromoCode() const { return promoCode; }
