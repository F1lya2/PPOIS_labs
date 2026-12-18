#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief The requested location is not registered.
 * @ingroup exceptions
 */
class UnknownLocation : public WeatherError {
public:
    explicit UnknownLocation(const std::string& message);
};
