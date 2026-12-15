#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A coordinate is outside the supported geographic range.
 * @ingroup exceptions
 */
class InvalidCoordinate : public WeatherError {
public:
    explicit InvalidCoordinate(const std::string& message);
};
