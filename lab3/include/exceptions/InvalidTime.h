#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A forecast time or time window is invalid.
 * @ingroup exceptions
 */
class InvalidTime : public WeatherError {
public:
    explicit InvalidTime(const std::string& message);
};
