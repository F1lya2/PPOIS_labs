#include "alerts/WindRule.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"

WindRule::WindRule(double limit, double severeLimit, double minConfidence)
    : limit_(limit), severeLimit_(severeLimit), minConfidence_(minConfidence) {
    if (!(inRange(limit, 1, 500) && inRange(severeLimit, limit, 500) && inRange(minConfidence, 0, 1))) throw InvalidAlert("Invalid wind warning thresholds.");
}

bool WindRule::matches(const ForecastPoint& point) const { return point.trusted(minConfidence_) && point.weather().wind().gust() >= limit_; }

int WindRule::severity(const ForecastPoint& point) const { return point.weather().wind().gust() >= severeLimit_ ? 3 : 1; }
