#include "alerts/AlertCenter.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"
#include <algorithm>

AlertCenter::AlertCenter(const AlertPolicy& policy, int minSeverity, std::size_t limit)
    : policy_(policy), minSeverity_(minSeverity), limit_(limit) {
    if (!(inRange(minSeverity, 1, 3) && limit > 0)) throw InvalidAlert("Invalid alert scanner limits.");
}

std::vector<WeatherAlert> AlertCenter::scan(const ForecastSeries& series) const {
    std::vector<WeatherAlert> result;
    for (const auto& point : series.points()) {
        for (const auto& alert : policy_.evaluate(series.location(), point)) {
            if (alert.severity() < minSeverity_) continue;
            result.push_back(alert);
            if (result.size() == limit_) return result;
        }
    }
    return result;
}

std::size_t AlertCenter::countFor(const ForecastSeries& series, const std::string& category) const {
    const auto result = scan(series);
    return static_cast<std::size_t>(std::count_if(result.begin(), result.end(), [&](const auto& alert) {
        return alert.category() == category;
    }));
}
