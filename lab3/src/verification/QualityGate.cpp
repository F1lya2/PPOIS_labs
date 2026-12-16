#include "verification/QualityGate.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidVerification.h"

QualityGate::QualityGate(std::size_t minCount, double maxMae, double maxBrier)
    : minCount_(minCount), maxMae_(maxMae), maxBrier_(maxBrier) {
    if (!(minCount > 0 && inRange(maxMae, 0, 190) && inRange(maxBrier, 0, 1))) throw InvalidVerification("Invalid verification quality gate.");
}

bool QualityGate::passes(const ErrorMetrics& metrics) const { return metrics.count() >= minCount_ && metrics.temperatureMae() <= maxMae_ && metrics.brier() <= maxBrier_; }

std::string QualityGate::status(const ErrorMetrics& metrics) const {
    if (metrics.count() < minCount_) return "insufficient pairs";
    return passes(metrics) ? "pass" : "above error limit";
}
