#include "observations/LocalWeather.h"
#include <utility>

LocalWeather::LocalWeather(const AirState& air, const Wind& wind, Precipitation precipitation)
    : air_(air), wind_(wind), precipitation_(std::move(precipitation)) {}

const AirState& LocalWeather::air() const { return air_; }

const Wind& LocalWeather::wind() const { return wind_; }

const Precipitation& LocalWeather::precipitation() const { return precipitation_; }

std::string LocalWeather::condition() const {
    if (precipitation_.likely(0.5)) return precipitation_.phase();
    if (wind_.gust() >= 60) return "windy";
    return air_.humid(80) ? "humid" : "dry";
}

LocalWeather LocalWeather::withAir(const AirState& air) const { return LocalWeather(air, wind_, precipitation_); }
