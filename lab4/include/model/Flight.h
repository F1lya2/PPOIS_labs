#pragma once

#include <iosfwd>
#include <string>

namespace lab {

/** @brief A flight record used to demonstrate sorting by different keys. */
class Flight {
public:
    /** @brief Create a record identified by its code and duration in minutes. */
    Flight(std::string code, int minutes);
    /** @brief Read the flight code. */
    const std::string& code() const noexcept;
    /** @brief Read the scheduled duration. */
    int minutes() const noexcept;
    /** @brief Print a flight record. */
    friend std::ostream& operator<<(std::ostream& out, const Flight& flight);

private:
    std::string code_;
    int minutes_;
};

} // namespace lab
