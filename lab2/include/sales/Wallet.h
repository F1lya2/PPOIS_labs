#pragma once

#include "core/Money.h"
#include <vector>

/** @brief Customer funds and a history of signed transactions.
 * @ingroup sales
 */
class Wallet {
private:
    std::string ownerId;
    Money balance;
    std::vector<Money> transactions;

public:
    Wallet(const std::string& owner, const Money& initialBalance);
    const std::string& getOwnerId() const;
    const Money& getBalance() const;
    void pay(const Money& cost);
    void credit(const Money& refund);
    Money netSpent() const;
};
