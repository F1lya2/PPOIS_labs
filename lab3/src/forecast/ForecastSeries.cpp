#include "forecast/ForecastSeries.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingForecast.h"
#include <utility>

ForecastSeries::ForecastSeries(Location location, int issuedAt, const ForecastWindow& window)
    : location_(std::move(location)), issuedAt_(issuedAt), window_(window) {
    if (!(issuedAt >= 0 && issuedAt <= window.first())) throw InvalidForecast("Issue hour must precede or equal forecast hours.");
}

const Location& ForecastSeries::location() const { return location_; }

int ForecastSeries::issuedAt() const { return issuedAt_; }

const ForecastWindow& ForecastSeries::window() const { return window_; }

const std::vector<ForecastPoint>& ForecastSeries::points() const { return points_; }

void ForecastSeries::add(const ForecastPoint& point) {
    if (!window_.contains(point.hour()) || (!points_.empty() && point.hour() <= points_.back().hour())) {
        throw InvalidForecast("Forecast point is outside the window or out of order.");
    }
    points_.push_back(point);
}

const ForecastPoint& ForecastSeries::at(int hour) const {
    for (const auto& point : points_) {
        if (point.hour() == hour) return point;
    }
    throw MissingForecast("No forecast point at the requested hour.");
}

std::vector<ForecastPoint> ForecastSeries::slice(const ForecastWindow& window) const {
    std::vector<ForecastPoint> result;
    for (const auto& point : points_) {
        if (window.contains(point.hour())) result.push_back(point);
    }
    return result;
}
