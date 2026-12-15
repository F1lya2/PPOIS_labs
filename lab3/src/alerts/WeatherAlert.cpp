#include "alerts/WeatherAlert.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"
#include <utility>

WeatherAlert::WeatherAlert(std::string category, Location location, int hour, int severity, std::string detail)
    : category_(std::move(category)), location_(std::move(location)), hour_(hour), severity_(severity), detail_(std::move(detail)) {
    if (!(!category_.empty() && !detail_.empty() && inRange(hour, 0, maxSimulationHour) && inRange(severity, 1, 3))) throw InvalidAlert("Invalid alert category, time, severity or details.");
}

const std::string& WeatherAlert::category() const { return category_; }

const Location& WeatherAlert::location() const { return location_; }

int WeatherAlert::severity() const { return severity_; }

std::string WeatherAlert::key() const { return location_.id() + ":" + category_ + ":" + std::to_string(hour_); }

std::string WeatherAlert::describe() const { return key() + " level " + std::to_string(severity_) + " — " + detail_; }
