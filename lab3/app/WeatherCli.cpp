#include "WeatherCli.h"

#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/InvalidTime.h"
#include "exceptions/UnknownLocation.h"
#include "reports/ForecastReport.h"
#include "verification/ForecastVerifier.h"
#include "verification/VerificationReport.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <type_traits>
#include <utility>

namespace {
constexpr std::size_t capacity = 48;
constexpr int historyHours = 48;
constexpr int cacheLifetime = 48;
constexpr double minimumQuality = 0.40;
constexpr double wetLimitMm = 0.1;

template<class T>
T read(std::istream& input) {
    std::string token;
    if (!(input >> token)) throw std::invalid_argument("Missing command argument.");
    if constexpr (std::is_same_v<T, std::string>) {
        return token;
    } else {
        std::istringstream parser(token);
        T value{};
        if (!(parser >> value) || !parser.eof()) throw std::invalid_argument("Invalid number: " + token);
        return value;
    }
}

void requireEnd(std::istream& input) {
    std::string extra;
    if (input >> extra) throw std::invalid_argument("Unexpected argument: " + extra);
}

int hour(std::istream& input) {
    const int value = read<int>(input);
    if (!inRange(value, 0, maxSimulationHour)) throw InvalidTime("Invalid simulation hour.");
    return value;
}

LocalWeather exampleWeather(double temperature, bool wet) {
    const AirState air(Temperature(temperature, 4, 0.0065), 78, 1007);
    return LocalWeather(air, Wind(24, 260, wet ? 72 : 36),
                        wet ? Precipitation(0.8, 10, "rain") : Precipitation(0, 0, "none"));
}

LocalWeather weatherInput(std::istream& input) {
    const double temperature = read<double>(input);
    const double humidity = read<double>(input);
    const double pressure = read<double>(input);
    const double speed = read<double>(input);
    const double direction = read<double>(input);
    const double gust = read<double>(input);
    const double probability = read<double>(input) / 100;
    const double rain = read<double>(input);
    const auto phase = read<std::string>(input);
    requireEnd(input);
    return LocalWeather(AirState(Temperature(temperature, 4, 0.0065), humidity, pressure),
                        Wind(speed, direction, gust), Precipitation(probability, rain, phase));
}

void printWeather(std::ostream& output, const LocalWeather& weather) {
    output << std::fixed << std::setprecision(1) << weather.air().temperature().celsius()
           << " C | humidity " << weather.air().humidity() << "% | pressure " << weather.air().pressureHpa()
           << " hPa | gust " << weather.wind().gust() << " km/h | precipitation "
           << 100 * weather.precipitation().probability() << "% | " << weather.condition();
}
}

WeatherCli::WeatherCli()
    : network_(capacity, 100), check_(-75, 65, minimumQuality, 210),
      engine_(PersistenceModel("persistence", 0.90, 0.025), TrendModel(1.25, 6, 0.82), check_, historyHours),
      cache_(capacity, cacheLifetime),
      alerts_(AlertPolicy(WindRule(60, 90, minimumQuality), RainRule(8, 0.6, 20),
                         TemperatureRule(-15, 33, minimumQuality), true), 1, 168),
      comfort_(18, 0.4, 25), notifications_(256, 1) {
    locations_.emplace("minsk", Location("minsk", "Minsk", Coordinate(53.90, 27.57, 222), 3));
    locations_.emplace("brest", Location("brest", "Brest", Coordinate(52.10, 23.69, 145), 3));
    for (const auto& entry : locations_) histories_.emplace(entry.first, ObservationHistory(entry.second, capacity, historyHours));
    addStation("M1", location("minsk"));
    addStation("B1", location("brest"));
    record(Observation("M1", location("minsk"), 0, exampleWeather(-1, false), 0.95));
    record(Observation("M1", location("minsk"), 3, exampleWeather(1, false), 0.95));
    record(Observation("M1", location("minsk"), 6, exampleWeather(4, true), 0.95));
    record(Observation("B1", location("brest"), 6, exampleWeather(9, false), 0.95));
}

const std::vector<WeatherCli::Command>& WeatherCli::commands() {
    static const std::vector<Command> table{
        {"locations", "", &WeatherCli::locations}, {"stations", "CITY", &WeatherCli::stations},
        {"station-add", "ID CITY", &WeatherCli::stationAdd}, {"station-state", "ID on|off", &WeatherCli::stationState},
        {"observe", "ID HOUR C HUMIDITY HPA SPEED DIRECTION GUST PROBABILITY% MM rain|snow|none", &WeatherCli::observe},
        {"observations", "CITY AS_OF", &WeatherCli::observations}, {"nearest", "CITY AS_OF", &WeatherCli::nearest},
        {"forecast", "CITY ISSUE FIRST LAST STEP", &WeatherCli::forecast}, {"show", "CITY AS_OF", &WeatherCli::show},
        {"summary", "CITY AS_OF", &WeatherCli::summary}, {"windows", "CITY AS_OF MIN_SCORE", &WeatherCli::windows},
        {"alerts", "CITY AS_OF", &WeatherCli::alerts}, {"subscribe", "USER CITY CATEGORY|all MIN_LEVEL", &WeatherCli::subscribe},
        {"notify", "CITY AS_OF", &WeatherCli::notify}, {"verify", "CITY AS_OF", &WeatherCli::verify},
        {"help", "", &WeatherCli::help}
    };
    return table;
}

void WeatherCli::run(std::istream& input, std::ostream& output) {
    output << "Weather Forecast | offline simulation | times are UTC simulation hours\nType help for commands.\n";
    std::string line;
    while (output << "> " && std::getline(input, line)) {
        std::istringstream args(line);
        std::string name;
        if (!(args >> name)) continue;
        try {
            if (name == "quit") {
                requireEnd(args);
                return;
            }
            const auto match = std::find_if(commands().begin(), commands().end(), [&](const auto& item) { return name == item.name; });
            if (match == commands().end()) throw std::invalid_argument("Unknown command. Type help.");
            (this->*match->handler)(args, output);
        } catch (const std::exception& error) {
            output << "Error: " << error.what() << '\n';
        }
    }
}

const Location& WeatherCli::location(const std::string& id) const {
    for (const auto& entry : locations_) {
        if (entry.second.matches(id)) return entry.second;
    }
    throw UnknownLocation("Unknown location: " + id);
}

const ForecastSeries& WeatherCli::readForecast(std::istream& input) const {
    const auto& site = location(read<std::string>(input));
    const int asOf = hour(input);
    return cache_.get(site, asOf);
}

void WeatherCli::addStation(const std::string& id, const Location& site) {
    network_.add(Station(id, site, capacity));
}

void WeatherCli::record(const Observation& observation) {
    auto& station = network_.find(observation.stationId());
    auto& archive = histories_.at(observation.location().id());
    auto updated = archive;
    updated.add(observation);
    station.record(observation, check_);
    archive = std::move(updated);
}

void WeatherCli::help(std::istream& input, std::ostream& output) {
    requireEnd(input);
    for (const auto& entry : commands()) output << entry.name << ' ' << entry.args << '\n';
    output << "quit\n";
}

void WeatherCli::locations(std::istream& input, std::ostream& output) {
    requireEnd(input);
    for (const auto& entry : locations_) output << entry.first << " | " << entry.second.name() << '\n';
}

void WeatherCli::stations(std::istream& input, std::ostream& output) {
    const auto& site = location(read<std::string>(input));
    requireEnd(input);
    const auto nearby = network_.nearby(site);
    output << "Active stations near " << site.name() << ":";
    for (const auto* station : nearby) output << ' ' << station->id();
    output << '\n';
}

void WeatherCli::stationAdd(std::istream& input, std::ostream& output) {
    const auto id = read<std::string>(input);
    const auto& site = location(read<std::string>(input));
    requireEnd(input);
    addStation(id, site);
    output << "Station added: " << id << '\n';
}

void WeatherCli::stationState(std::istream& input, std::ostream& output) {
    auto& station = network_.find(read<std::string>(input));
    const auto state = read<std::string>(input);
    requireEnd(input);
    if (state != "on" && state != "off") throw InvalidObservation("Expected on or off.");
    station.setActive(state == "on");
    output << "Station " << station.id() << " is " << state << '\n';
}

void WeatherCli::observe(std::istream& input, std::ostream& output) {
    const auto& station = network_.find(read<std::string>(input));
    const int time = hour(input);
    const auto weather = weatherInput(input);
    record(Observation(station.id(), station.location(), time, weather, 1));
    output << "Observation recorded for " << station.id() << " at hour " << time << '\n';
}

void WeatherCli::observations(std::istream& input, std::ostream& output) {
    const auto& site = location(read<std::string>(input));
    const int asOf = hour(input);
    requireEnd(input);
    for (const auto& observation : histories_.at(site.id()).recent(asOf)) {
        output << "Hour " << observation.hour() << " | ";
        printWeather(output, observation.weather());
        output << '\n';
    }
}

void WeatherCli::nearest(std::istream& input, std::ostream& output) {
    const auto& site = location(read<std::string>(input));
    const int asOf = hour(input);
    requireEnd(input);
    const auto result = ObservationFusion(check_, historyHours, 0.05).select(network_, site, asOf);
    output << "Station " << result.stationId() << " | hour " << result.hour() << '\n';
}

void WeatherCli::forecast(std::istream& input, std::ostream& output) {
    const auto& site = location(read<std::string>(input));
    const int issue = hour(input);
    const int first = hour(input);
    const int last = hour(input);
    const int step = read<int>(input);
    requireEnd(input);
    const ForecastRequest request(site, issue, ForecastWindow(first, last, step));
    const auto series = engine_.generate(request, histories_.at(site.id()));
    cache_.put(series);
    output << "Forecast generated for " << site.name() << " | " << series.points().size() << " hours sampled\n";
}

void WeatherCli::show(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    requireEnd(input);
    for (const auto& point : series.points()) {
        output << "Hour " << point.hour() << " | ";
        printWeather(output, point.weather());
        output << " | model " << point.source() << " (" << 100 * point.confidence() << "%)\n";
    }
}

void WeatherCli::summary(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    requireEnd(input);
    output << ForecastReport(series, series.window(), 65).render() << '\n';
}

void WeatherCli::windows(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    const auto score = read<double>(input);
    requireEnd(input);
    const auto hours = ForecastReport(series, series.window(), score).comfortableHours(comfort_);
    output << "Comfortable hours:";
    for (const int value : hours) output << ' ' << value;
    if (hours.empty()) output << " none";
    output << '\n';
}

void WeatherCli::alerts(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    requireEnd(input);
    const auto active = alerts_.scan(series);
    output << "Simulated alerts: " << active.size() << '\n';
    for (const auto& alert : active) output << alert.describe() << '\n';
}

void WeatherCli::subscribe(std::istream& input, std::ostream& output) {
    const auto user = read<std::string>(input);
    const auto& site = location(read<std::string>(input));
    auto category = read<std::string>(input);
    const int severity = read<int>(input);
    requireEnd(input);
    if (category == "all") category.clear();
    else if (category != "wind" && category != "precip" && category != "cold" && category != "heat") {
        throw InvalidAlert("Unknown alert category.");
    }
    subscriptions_.emplace_back(user, site, category, severity);
    output << "Subscription recorded for " << user << '\n';
}

void WeatherCli::notify(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    requireEnd(input);
    std::size_t count = 0;
    for (const auto& alert : alerts_.scan(series)) {
        for (const auto& subscription : subscriptions_) {
            if (notifications_.record(subscription, alert)) ++count;
        }
    }
    output << "New simulated notifications: " << count << '\n';
}

void WeatherCli::verify(std::istream& input, std::ostream& output) {
    const auto& series = readForecast(input);
    requireEnd(input);
    const ForecastVerifier verifier(series.window(), wetLimitMm, minimumQuality);
    const auto metrics = verifier.evaluate(series, histories_.at(series.location().id()));
    output << VerificationReport(series.location(), metrics, QualityGate(1, 3, 0.45)).render() << '\n';
}
