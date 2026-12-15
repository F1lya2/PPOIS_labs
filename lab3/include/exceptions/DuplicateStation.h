#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A station with the same identifier already exists.
 * @ingroup exceptions
 */
class DuplicateStation : public WeatherError {
public:
    explicit DuplicateStation(const std::string& message);
};
