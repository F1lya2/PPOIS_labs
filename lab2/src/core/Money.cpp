#include "core/Money.h"
#include "exceptions/TheaterException.h"
#include <cmath>
#include <limits>
#include <ostream>

namespace {
constexpr int minorUnitsPerUnit = 100;
constexpr std::int64_t maximumMinorUnits = std::int64_t{1} << (std::numeric_limits<double>::digits - 1);

std::int64_t roundMinorUnits(long double value) {
    const auto rounded = std::round(value);
    if (!std::isfinite(rounded) || std::abs(rounded) > maximumMinorUnits) {
        throw TheaterException("Monetary value is out of range.");
    }
    return static_cast<std::int64_t>(rounded);
}
}

Money::Money(double initialAmount, const std::string& currencyCode)
    : minorUnits(0), currency(currencyCode) {
    if (currency.empty()) throw TheaterException("Currency must be specified.");
    minorUnits = roundMinorUnits(initialAmount * minorUnitsPerUnit);
}

double Money::getAmount() const { return static_cast<double>(minorUnits) / minorUnitsPerUnit; }
const std::string& Money::getCurrency() const { return currency; }

void Money::requireSameCurrency(const Money& other) const {
    if (currency != other.currency) throw TheaterException("Currencies do not match.");
}

Money Money::operator+(const Money& other) const {
    requireSameCurrency(other);
    Money result(*this);
    result.minorUnits = roundMinorUnits(minorUnits + other.minorUnits);
    return result;
}

Money Money::operator-(const Money& other) const {
    requireSameCurrency(other);
    Money result(*this);
    result.minorUnits = roundMinorUnits(minorUnits - other.minorUnits);
    return result;
}

bool Money::operator==(const Money& other) const {
    return minorUnits == other.minorUnits && currency == other.currency;
}

std::ostream& operator<<(std::ostream& output, const Money& money) {
    return output << money.getAmount() << ' ' << money.currency;
}

Money Money::scaled(double factor) const {
    Money result(*this);
    result.minorUnits = roundMinorUnits(minorUnits * factor);
    return result;
}

bool Money::covers(const Money& cost) const {
    requireSameCurrency(cost);
    return minorUnits >= cost.minorUnits;
}
