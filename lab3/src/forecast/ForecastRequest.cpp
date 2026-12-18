#include "forecast/ForecastRequest.h"
#include "exceptions/InvalidForecast.h"
#include <utility>

ForecastRequest::ForecastRequest(Location location, int issuedAt, const ForecastWindow& window)
    : location_(std::move(location)), issuedAt_(issuedAt), window_(window) {
    if (!(issuedAt >= 0 && issuedAt <= window.first() && window.last() - issuedAt <= 168)) throw InvalidForecast("Request exceeds the supported 168-hour horizon.");
}

const Location& ForecastRequest::location() const { return location_; }

int ForecastRequest::issuedAt() const { return issuedAt_; }

const ForecastWindow& ForecastRequest::window() const { return window_; }

int ForecastRequest::leadHours(int hour) const {
    if (!window_.contains(hour)) throw InvalidForecast("Hour is outside the requested forecast window.");
    return hour - issuedAt_;
}

std::string ForecastRequest::key() const { return location_.id() + ":" + std::to_string(window_.first()) + ":" + std::to_string(window_.last()); }
