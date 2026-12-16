#include "verification/CalibrationReport.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidVerification.h"
#include <algorithm>

CalibrationReport::CalibrationReport(const ErrorMetrics& metrics, std::size_t minCount, double maxCorrection)
    : metrics_(metrics), minCount_(minCount), maxCorrection_(maxCorrection) {
    if (!(minCount > 0 && inRange(maxCorrection, 0, 30))) throw InvalidVerification("Invalid calibration configuration.");
}

double CalibrationReport::suggestedDelta() const {
    if (metrics_.count() < minCount_) throw InvalidVerification("Not enough samples to estimate bias.");
    return std::clamp(-metrics_.temperatureBias(), -maxCorrection_, maxCorrection_);
}

BiasCorrection CalibrationReport::correction() const { return BiasCorrection(suggestedDelta(), 0, 1); }
