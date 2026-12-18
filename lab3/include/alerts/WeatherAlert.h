#pragma once

#include "core/Location.h"
#include <string>

/** @brief A simulated alert identified by category, location and forecast hour.
 * @ingroup alerts
 */
class WeatherAlert {
public:
    WeatherAlert(std::string category, Location location, int hour, int severity, std::string detail);
    const std::string& category() const;
    const Location& location() const;
    int severity() const;
    /** @brief Create a stable alert identity to suppress duplicate notifications.
     */
    std::string key() const;
    /** @brief Format the alert for the console.
     */
    std::string describe() const;

private:
    std::string category_;
    Location location_;
    int hour_;
    int severity_;
    std::string detail_;
};
