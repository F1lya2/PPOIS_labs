#pragma once

#include <string>
#include <cstdint>
#include <iosfwd>

/** @brief A monetary value stored as an exact number of hundredths.
 * @ingroup core
 */
class Money {
private:
    std::int64_t minorUnits;
    std::string currency;

    void requireSameCurrency(const Money& other) const;

public:
    Money(double initialAmount = 0.0, const std::string& currencyCode = "RUB");
    double getAmount() const;
    const std::string& getCurrency() const;
    /** @brief Add amounts in the same currency.
     */
    Money operator+(const Money& other) const;
    /** @brief Subtract an amount in the same currency.
     */
    Money operator-(const Money& other) const;
    /** @brief Compare both the amount and currency.
     */
    bool operator==(const Money& other) const;
    friend std::ostream& operator<<(std::ostream& output, const Money& money);

    Money scaled(double factor) const;
    bool covers(const Money& cost) const;
};
