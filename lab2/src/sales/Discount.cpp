#include "sales/Discount.h"
#include "exceptions/InvalidDiscountException.h"
#include <cmath>

namespace {
constexpr double percentBase = 100.0;
}

Discount::Discount(const std::string& promoCode, double percentage, const Date& expiry)
    : code(promoCode), percent(percentage), expiresOn(expiry) {
    if (code.empty() || !std::isfinite(percent) || percent <= 0 || percent > percentBase) {
        throw InvalidDiscountException(code);
    }
}

bool Discount::isValidOn(const Date& date) const { return !(expiresOn < date); }

Money Discount::apply(const Money& price, const Date& date) const {
    if (!isValidOn(date)) throw InvalidDiscountException(code);
    return price.scaled((percentBase - percent) / percentBase);
}
