#include "observations/ObservationFusion.h"
#include "core/ForecastWindow.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/InvalidTime.h"
#include "exceptions/MissingObservation.h"
#include <algorithm>
#include <optional>

ObservationFusion::ObservationFusion(const SensorCheck& check, int maxAge, double distancePenalty)
    : check_(check), maxAge_(maxAge), distancePenalty_(distancePenalty) {
    if (!(inRange(maxAge, 0, 168) && inRange(distancePenalty, 0, 1))) throw InvalidObservation("Invalid fusion settings.");
}

double ObservationFusion::score(const Observation& observation, const Location& target, int asOf) const {
    if (!observation.isFresh(asOf, maxAge_) || !check_.accepts(observation)) return -1;
    const double distance = observation.location().coordinate().distanceKm(target.coordinate());
    return observation.quality() / (1 + distancePenalty_ * distance);
}

Observation ObservationFusion::select(const StationNetwork& network, const Location& target, int asOf) const {
    if (!inRange(asOf, 0, maxSimulationHour)) throw InvalidTime("Invalid observation search hour.");
    std::optional<Observation> best;
    double highScore = -1;
    for (const auto* station : network.nearby(target)) {
        const auto readings = station->within(ForecastWindow(std::max(0, asOf - maxAge_), asOf, 1));
        for (const auto& candidate : readings) {
            const double value = score(candidate, target, asOf);
            if (value > highScore || (best && value == highScore && candidate.hour() > best->hour())) {
                best = candidate;
                highScore = value;
            }
        }
    }
    if (!best) throw MissingObservation("No reliable station reading for the requested hour.");
    return *best;
}
