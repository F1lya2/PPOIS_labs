#include "sales/Wallet.h"
#include "exceptions/TheaterException.h"
#include "exceptions/InsufficientFundsException.h"
#include <utility>

Wallet::Wallet(const std::string& owner, const Money& initialBalance)
    : ownerId(owner), balance(initialBalance) {
    if (owner.empty() || balance.getAmount() < 0) throw TheaterException("Invalid customer wallet.");
}

const std::string& Wallet::getOwnerId() const { return ownerId; }

const Money& Wallet::getBalance() const { return balance; }

void Wallet::pay(const Money& cost) {
    if (cost.getAmount() < 0) throw TheaterException("Payment cannot be negative.");
    if (!balance.covers(cost)) throw InsufficientFundsException(cost.getAmount(), balance.getAmount());
    auto newBalance = balance - cost;
    transactions.push_back(cost.scaled(-1));
    balance = std::move(newBalance);
}

void Wallet::credit(const Money& refund) {
    if (refund.getAmount() < 0) throw TheaterException("Wallet credit cannot be negative.");
    auto newBalance = balance + refund;
    transactions.push_back(refund);
    balance = std::move(newBalance);
}

Money Wallet::netSpent() const {
    Money total(0, balance.getCurrency());
    for (const auto& entry : transactions) total = total - entry;
    return total;
}
