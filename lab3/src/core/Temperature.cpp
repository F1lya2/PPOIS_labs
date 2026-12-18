#include "core/Temperature.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"

Temperature::Temperature(double celsius, double reference, double lapseRate)
    : celsius_(celsius), reference_(reference), lapseRate_(lapseRate) {
    if (!(inRange(celsius, -110, 80) && inRange(reference, -110, 80) && inRange(lapseRate, 0, 0.02))) throw InvalidMeasurement("Invalid temperature or lapse rate.");
}

double Temperature::celsius() const { return celsius_; }

double Temperature::fahrenheit() const { return celsius_ * 9.0 / 5.0 + 32.0; }

double Temperature::anomaly() const { return celsius_ - reference_; }

Temperature Temperature::shifted(double celsiusDelta, double riseM) const { return Temperature(celsius_ + celsiusDelta - lapseRate_ * riseM, reference_, lapseRate_); }
