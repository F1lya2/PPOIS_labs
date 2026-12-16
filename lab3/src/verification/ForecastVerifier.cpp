#include "verification/ForecastVerifier.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidVerification.h"
#include "exceptions/MissingObservation.h"

ForecastVerifier::ForecastVerifier(const ForecastWindow& window, double wetMm, double minimumConfidence)
    : window_(window), wetMm_(wetMm), minimumConfidence_(minimumConfidence) {
    if (!(inRange(wetMm, 0.001, 1000) && inRange(minimumConfidence, 0, 1))) throw InvalidVerification("Invalid forecast verification settings.");
}

std::vector<VerificationSample> ForecastVerifier::match(const ForecastSeries& forecast, const ObservationHistory& observations) const {
    std::vector<VerificationSample> result;
    for (const auto& point : forecast.points()) {
        if (!window_.contains(point.hour()) || !point.trusted(minimumConfidence_)) continue;
        try {
            const auto& observed = observations.at(point.hour());
            if (observed.belongsTo(forecast.location())) result.emplace_back(point, observed, wetMm_);
        } catch (const MissingObservation&) {
            continue;
        }
    }
    return result;
}

ErrorMetrics ForecastVerifier::evaluate(const ForecastSeries& forecast, const ObservationHistory& observations) const {
    ErrorMetrics metrics;
    for (const auto& sample : match(forecast, observations)) metrics.add(sample);
    return metrics;
}
