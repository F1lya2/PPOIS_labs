#include "core/ForecastWindow.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidTime.h"

ForecastWindow::ForecastWindow(int first, int last, int step)
    : first_(first), last_(last), step_(step) {
    if (!(first >= 0 && last >= first && last <= maxSimulationHour && step > 0 && step <= 168)) throw InvalidTime("Invalid forecast interval or step.");
}

int ForecastWindow::first() const { return first_; }

int ForecastWindow::last() const { return last_; }

bool ForecastWindow::contains(int hour) const { return hour >= first_ && hour <= last_; }

std::vector<int> ForecastWindow::hours() const {
    std::vector<int> values;
    for (int hour = first_; hour <= last_; hour += step_) values.push_back(hour);
    return values;
}
