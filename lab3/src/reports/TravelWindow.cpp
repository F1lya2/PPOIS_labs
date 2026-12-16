#include "reports/TravelWindow.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingForecast.h"
#include <algorithm>

TravelWindow::TravelWindow(const ForecastWindow& window, const ComfortIndex& index, double minScore)
    : window_(window), index_(index), minScore_(minScore) {
    if (!(inRange(minScore, 0, 100))) throw InvalidForecast("Invalid travel comfort threshold.");
}

std::vector<int> TravelWindow::matchingHours(const ForecastSeries& series) const {
    std::vector<int> result;
    for (const auto& point : series.points()) {
        if (window_.contains(point.hour()) && index_.suitable(point, minScore_)) result.push_back(point.hour());
    }
    return result;
}

int TravelWindow::bestHour(const ForecastSeries& series) const {
    const auto hours = matchingHours(series);
    if (hours.empty()) throw MissingForecast("No suitable hours in that interval.");
    return *std::max_element(hours.begin(), hours.end(), [&](int a, int b) {
        return index_.score(series.at(a)) < index_.score(series.at(b));
    });
}
