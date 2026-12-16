#include "verification/VerificationSample.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidVerification.h"
#include <utility>

VerificationSample::VerificationSample(ForecastPoint forecast, Observation observation, double wetMm)
    : forecast_(std::move(forecast)), observation_(std::move(observation)), wetMm_(wetMm) {
    if (!(forecast_.hour() == observation_.hour() && inRange(wetMm, 0.001, 1000))) throw InvalidVerification("Verification requires matching hours and a positive wet threshold.");
}

double VerificationSample::temperatureError() const { return forecast_.weather().air().temperature().celsius() - observation_.weather().air().temperature().celsius(); }

double VerificationSample::windError() const { return forecast_.weather().wind().speed() - observation_.weather().wind().speed(); }

double VerificationSample::precipitationError() const {
    const auto& rain = observation_.weather().precipitation();
    const double observed = rain.amountMm() >= wetMm_ ? 1.0 : 0.0;
    return forecast_.weather().precipitation().probability() - observed;
}
