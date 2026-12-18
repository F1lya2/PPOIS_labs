#include "reports/ComfortIndex.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include <algorithm>
#include <cmath>

ComfortIndex::ComfortIndex(double preferredC, double windPenalty, double rainPenalty)
    : preferredC_(preferredC), windPenalty_(windPenalty), rainPenalty_(rainPenalty) {
    if (!(inRange(preferredC, -30, 50) && inRange(windPenalty, 0, 5) && inRange(rainPenalty, 0, 100))) throw InvalidMeasurement("Invalid comfort score configuration.");
}

double ComfortIndex::score(const ForecastPoint& point) const {
    const auto& weather = point.weather();
    const double temperaturePenalty = std::abs(weather.air().temperature().celsius() - preferredC_);
    return std::max(0.0, 100 - temperaturePenalty - windPenalty_ * weather.wind().speed()
                    - rainPenalty_ * weather.precipitation().probability());
}

bool ComfortIndex::suitable(const ForecastPoint& point, double minimum) const { return score(point) >= minimum; }
