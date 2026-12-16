#include "reports/ForecastReport.h"
#include "reports/TravelWindow.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <iomanip>
#include <sstream>
#include <utility>

ForecastReport::ForecastReport(ForecastSeries series, const ForecastWindow& window, double comfortMinimum)
    : series_(std::move(series)), window_(window), comfortMinimum_(comfortMinimum) {
    if (!(inRange(comfortMinimum, 0, 100))) throw InvalidForecast("Invalid minimum comfort score.");
}

DailySummary ForecastReport::summarize() const { return DailySummary(series_.slice(window_)); }

std::string ForecastReport::render() const {
    const auto stats = summarize();
    std::ostringstream out;
    out << series_.location().name() << ": " << stats.sampleCount() << " samples, "
        << std::fixed << std::setprecision(1) << stats.temperatures().min() << ".."
        << stats.temperatures().max() << " C, gust " << stats.wind().maxGust()
        << " km/h, expected rain " << stats.rain().expectedMm() << " mm";
    return out.str();
}

std::vector<int> ForecastReport::comfortableHours(const ComfortIndex& index) const { return TravelWindow(window_, index, comfortMinimum_).matchingHours(series_); }
