#include "forecast/ForecastEngine.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingObservation.h"
#include <algorithm>
#include <utility>

ForecastEngine::ForecastEngine(PersistenceModel persistence, const TrendModel& trend, const SensorCheck& check, int lookback)
    : persistence_(std::move(persistence)), trend_(trend), check_(check), lookback_(lookback) {
    if (!(inRange(lookback, 1, 168))) throw InvalidForecast("Invalid forecast engine lookback.");
}

bool ForecastEngine::supportsTrend(const std::vector<Observation>& observations) const {
    return observations.size() >= 2 && observations.back().hour() > observations.front().hour()
        && observations.front().belongsTo(observations.back().location());
}

ForecastSeries ForecastEngine::generate(const ForecastRequest& request, const ObservationHistory& history) const {
    auto readings = history.recent(request.issuedAt());
    const auto eligible = [&](const Observation& item) {
        return item.belongsTo(request.location()) && item.isFresh(request.issuedAt(), lookback_) && check_.accepts(item);
    };
    readings.erase(std::remove_if(readings.begin(), readings.end(), [&](const Observation& item) { return !eligible(item); }), readings.end());
    if (readings.empty()) throw MissingObservation("No usable observations for this forecast.");
    const bool trendAvailable = supportsTrend(readings);
    ForecastSeries result(request.location(), request.issuedAt(), request.window());
    for (const int hour : request.window().hours()) {
        result.add(trendAvailable ? trend_.predict(readings.front(), readings.back(), hour)
                                 : persistence_.predict(readings.back(), hour));
    }
    return result;
}
