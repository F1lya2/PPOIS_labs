#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief The requested station is not registered.
 * @ingroup exceptions
 */
class UnknownStation : public WeatherError {
public:
    explicit UnknownStation(const std::string& message);
};
