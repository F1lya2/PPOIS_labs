#pragma once

#include "core/Money.h"
#include "core/Date.h"

/** @brief Expiring promotional code with a percentage discount.
 * @ingroup sales
 */
class Discount {
private:
    std::string code;
    double percent;
    Date expiresOn;

public:
    Discount(const std::string& promoCode, double percentage, const Date& expiry);
    bool isValidOn(const Date& date) const;
    /** @brief Calculate the discounted price for a purchase made before or on the expiry date.
     */
    Money apply(const Money& price, const Date& date) const;
};
