#include "verification/ErrorMetrics.h"
#include "core/WeatherMath.h"
#include <cmath>

ErrorMetrics::ErrorMetrics()
    : count_(0), temperatureAbs_(0), temperatureSquared_(0), temperatureSigned_(0), windAbs_(0), brierSum_(0) {}

void ErrorMetrics::add(const VerificationSample& sample) {
    const double temperature = sample.temperatureError();
    const double precipitation = sample.precipitationError();
    temperatureAbs_ += std::abs(temperature);
    temperatureSquared_ += temperature * temperature;
    temperatureSigned_ += temperature;
    windAbs_ += std::abs(sample.windError());
    brierSum_ += precipitation * precipitation;
    ++count_;
}

std::size_t ErrorMetrics::count() const { return count_; }

double ErrorMetrics::temperatureMae() const { return average(temperatureAbs_, count_); }

double ErrorMetrics::temperatureBias() const { return average(temperatureSigned_, count_); }

double ErrorMetrics::windMae() const { return average(windAbs_, count_); }

double ErrorMetrics::brier() const { return average(brierSum_, count_); }

double ErrorMetrics::temperatureRmse() const { return std::sqrt(average(temperatureSquared_, count_)); }
