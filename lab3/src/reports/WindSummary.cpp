#include "reports/WindSummary.h"
#include "core/Wind.h"
#include "exceptions/MissingForecast.h"
#include <algorithm>

WindSummary::WindSummary(const std::vector<ForecastPoint>& points)
    : maxGust_(0), meanSpeed_(0), count_(points.size()) {
    if (points.empty()) throw MissingForecast("Wind summary requires forecast points.");
    for (const auto& point : points) {
        maxGust_ = std::max(maxGust_, point.weather().wind().gust());
        meanSpeed_ += point.weather().wind().speed() / static_cast<double>(count_);
    }
}

double WindSummary::maxGust() const { return maxGust_; }

double WindSummary::meanSpeed() const { return meanSpeed_; }

bool WindSummary::meetsGustLimit(double limit) const { return maxGust_ <= limit; }

double WindSummary::gustExcess(double limit) const { return std::max(0.0, maxGust_ - limit); }
