#include "model/Flight.h"

#include <ostream>
#include <utility>

namespace lab {

Flight::Flight(std::string code, int minutes)
    : code_(std::move(code)), minutes_(minutes) {}

const std::string& Flight::code() const noexcept
{
    return code_;
}

int Flight::minutes() const noexcept
{
    return minutes_;
}

std::ostream& operator<<(std::ostream& out, const Flight& flight)
{
    return out << flight.code() << '(' << flight.minutes() << " min)";
}

} // namespace lab
