#include "TestSupport.h"
#include "WeatherCli.h"
#include "core/Coordinate.h"
#include "core/Location.h"
#include "core/ForecastWindow.h"
#include "core/Temperature.h"
#include "core/Wind.h"
#include "core/Precipitation.h"
#include "observations/AirState.h"
#include "observations/LocalWeather.h"
#include "observations/Observation.h"
#include "observations/SensorCheck.h"
#include "observations/Station.h"
#include "observations/StationNetwork.h"
#include "observations/ObservationHistory.h"
#include "observations/BiasCorrection.h"
#include "observations/ObservationFusion.h"
#include "forecast/ForecastPoint.h"
#include "forecast/ForecastSeries.h"
#include "forecast/ForecastRequest.h"
#include "forecast/PersistenceModel.h"
#include "forecast/TrendModel.h"
#include "forecast/TerrainAdjustment.h"
#include "forecast/Climatology.h"
#include "forecast/EnsembleMember.h"
#include "forecast/EnsembleForecast.h"
#include "forecast/ForecastEngine.h"
#include "forecast/ForecastCache.h"
#include "forecast/ForecastComparison.h"
#include "reports/TemperatureRange.h"
#include "reports/WindSummary.h"
#include "reports/RainAccumulator.h"
#include "reports/DailySummary.h"
#include "reports/ComfortIndex.h"
#include "reports/TravelWindow.h"
#include "reports/ForecastReport.h"
#include "reports/DataCoverage.h"
#include "alerts/WeatherAlert.h"
#include "alerts/WindRule.h"
#include "alerts/RainRule.h"
#include "alerts/TemperatureRule.h"
#include "alerts/AlertPolicy.h"
#include "alerts/AlertCenter.h"
#include "alerts/Subscription.h"
#include "alerts/NotificationLog.h"
#include "verification/VerificationSample.h"
#include "verification/ErrorMetrics.h"
#include "verification/ForecastVerifier.h"
#include "verification/QualityGate.h"
#include "verification/SkillScore.h"
#include "verification/CalibrationReport.h"
#include "verification/VerificationReport.h"
#include "exceptions/InvalidCoordinate.h"
#include "exceptions/InvalidTime.h"
#include "exceptions/InvalidMeasurement.h"
#include "exceptions/UnknownLocation.h"
#include "exceptions/DuplicateStation.h"
#include "exceptions/UnknownStation.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/MissingObservation.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingForecast.h"
#include "exceptions/InvalidAlert.h"
#include "exceptions/InvalidVerification.h"
#include <sstream>

namespace {
Location minsk() { return Location("minsk", "Minsk", Coordinate(53.9, 27.57, 220), 3); }
Location brest() { return Location("brest", "Brest", Coordinate(52.1, 23.69, 140), 3); }
SensorCheck sensor() { return SensorCheck(-60, 55, 0.4, 165); }

LocalWeather weather(double temperature, bool wet = false) {
    return LocalWeather(AirState(Temperature(temperature, 10, 0.006), 80, 1007),
                        Wind(20, 90, wet ? 85 : 30),
                        wet ? Precipitation(0.8, 12, "rain") : Precipitation(0, 0, "none"));
}

Observation observation(int hour, double temperature = 10, bool wet = false) {
    return Observation("M1", minsk(), hour, weather(temperature, wet), 0.9);
}

ForecastPoint point(int hour, double temperature = 12, bool wet = false, double confidence = 0.8) {
    return ForecastPoint(hour, weather(temperature, wet), confidence, "unit-model");
}

ForecastSeries series(bool wet = true) {
    ForecastSeries forecast(minsk(), 6, ForecastWindow(7, 9, 1));
    forecast.add(point(7, -1));
    forecast.add(point(8, 12, wet));
    forecast.add(point(9, 14, wet, 0.2));
    return forecast;
}

AlertPolicy policy(bool temperatureEnabled = true) {
    return AlertPolicy(WindRule(50, 80, 0.5), RainRule(8, 0.6, 20),
                       TemperatureRule(0, 30, 0.5), temperatureEnabled);
}

ErrorMetrics errorsFor(double forecast, double observed) {
    ErrorMetrics result;
    result.add(VerificationSample(point(7, forecast), observation(7, observed), 0.1));
    return result;
}

std::string runCli(const std::string& commands) {
    WeatherCli cli;
    std::istringstream input(commands);
    std::ostringstream output;
    cli.run(input, output);
    return output.str();
}
}

void coordinatesAndLocations() {
    const auto a = minsk();
    const auto b = brest();
    CHECK(a.id() == "minsk");
    CHECK(a.name() == "Minsk");
    CHECK(a.matches("Minsk"));
    CHECK(!a.matches("Brest"));
    NEAR(a.coordinate().latitude(), 53.9);
    NEAR(a.coordinate().longitude(), 27.57);
    NEAR(a.coordinate().elevationM(), 220);
    CHECK(a.coordinate().distanceKm(b.coordinate()) > 300);
    NEAR(a.coordinate().distanceKm(a.coordinate()), 0);
    NEAR(a.coordinate().elevationDifference(b.coordinate()), -80);
    CHECK(a.localHour(23) == 2);
    THROWS(InvalidCoordinate, Coordinate(91, 0, 0));
    THROWS(InvalidCoordinate, Location("", "Invalid", Coordinate(0, 0, 0), 0));
}

void timeWindowsAndRequests() {
    ForecastWindow window(5, 10, 2);
    CHECK(window.first() == 5 && window.last() == 10);
    CHECK(!window.contains(4) && window.contains(10));
    CHECK((window.hours() == std::vector<int>{5, 7, 9}));
    ForecastRequest request(minsk(), 4, window);
    CHECK(request.location().id() == "minsk" && request.issuedAt() == 4);
    CHECK(request.window().first() == 5 && request.leadHours(7) == 3);
    CHECK(request.key() == "minsk:5:10");
    THROWS(InvalidForecast, request.leadHours(11));
    THROWS(InvalidForecast, ForecastRequest(minsk(), 6, window));
    THROWS(InvalidTime, ForecastWindow(6, 5, 0));
}

void basicWeatherUnits() {
    const Temperature temperature(10, 2, 0.006);
    NEAR(temperature.celsius(), 10);
    NEAR(temperature.fahrenheit(), 50);
    NEAR(temperature.anomaly(), 8);
    NEAR(temperature.shifted(1, 100).celsius(), 10.4);
    const Wind wind(20, 90, 40);
    NEAR(wind.speed(), 20);
    NEAR(wind.direction(), 90);
    NEAR(wind.gust(), 40);
    NEAR(wind.crosswind(0), 20);
    NEAR(wind.scaled(0.5).gust(), 20);
    const Precipitation rain(0.5, 6, "rain");
    CHECK(rain.likely(0.5));
    CHECK(!rain.likely(0.51));
    CHECK(rain.phase() == "rain");
    NEAR(rain.amountMm(), 6);
    NEAR(rain.probability(), 0.5);
    NEAR(rain.expectedMm(), 3);
    THROWS(InvalidMeasurement, Temperature(100, 0, 0));
    THROWS(InvalidMeasurement, Wind(10, 50, 9));
    THROWS(InvalidMeasurement, Precipitation(0.5, 0, "none"));
}

void airAndConditions() {
    const auto air = weather(12).air();
    NEAR(air.humidity(), 80);
    NEAR(air.pressureHpa(), 1007);
    CHECK(air.humid(80));
    const auto corrected = air.corrected(-2, 5);
    NEAR(corrected.temperature().celsius(), 10);
    NEAR(corrected.pressureHpa(), 1012);
    CHECK(weather(10, true).condition() == "rain");
    CHECK(weather(10).condition() == "humid");
    CHECK(LocalWeather(air, Wind(32, 0, 70), Precipitation(0, 0, "none")).condition() == "windy");
    CHECK(LocalWeather(AirState(air.temperature(), 35, 1005), Wind(5, 0, 10), Precipitation(0, 0, "none")).condition() == "dry");
    NEAR(weather(12).withAir(corrected).air().temperature().celsius(), 10);
    THROWS(InvalidMeasurement, AirState(air.temperature(), 101, 1000));
}

void stationRegistrationAndRecording() {
    StationNetwork network(2, 30);
    network.add(Station("M1", minsk(), 2));
    network.add(Station("B1", brest(), 3));
    THROWS(DuplicateStation, network.add(Station("M1", minsk(), 2)));
    THROWS(UnknownStation, network.find("bad"));
    THROWS(InvalidObservation, network.add(Station("M2", minsk(), 2)));
    auto& station = network.find("M1");
    CHECK(station.id() == "M1" && station.location().id() == "minsk");
    THROWS(MissingObservation, station.latest());
    station.record(observation(0), sensor());
    station.record(observation(3), sensor());
    station.record(observation(6), sensor());
    CHECK(station.latest().hour() == 6);
    CHECK(station.within(ForecastWindow(0, 6, 1)).size() == 2);
    THROWS(InvalidObservation, station.record(observation(6), sensor()));
    station.setActive(false);
    CHECK(!station.active());
    CHECK(network.nearby(minsk()).empty());
    THROWS(InvalidObservation, station.record(observation(7), sensor()));
}

void observationValidationAndArchive() {
    ObservationHistory history(minsk(), 2, 5);
    history.add(observation(1));
    history.add(observation(2));
    history.add(observation(7));
    CHECK(history.recent(6).size() == 1);
    CHECK(history.recent(8).size() == 1);
    CHECK(history.at(7).isFresh(10, 4));
    CHECK(!history.at(7).isFresh(6, 4));
    CHECK(history.at(7).weather().condition() == "humid");
    CHECK(history.at(7).stationId() == "M1");
    NEAR(history.at(7).quality(), 0.9);
    THROWS(MissingObservation, history.at(1));
    THROWS(InvalidObservation, history.add(observation(5)));
    const auto poor = Observation("M1", minsk(), 8, weather(5), 0.2);
    CHECK(!sensor().accepts(poor));
    THROWS(InvalidObservation, sensor().validate(poor));
    THROWS(InvalidObservation, Observation("M1", minsk(), -1, weather(5), 0.9));
}

void correctionAndFusion() {
    const BiasCorrection correction(2, -1, 0.5);
    const auto raw = observation(4, 11);
    const auto fixed = correction.apply(raw);
    CHECK(fixed.location().id() == "minsk");
    NEAR(fixed.weather().air().temperature().celsius(), 13);
    NEAR(fixed.weather().air().pressureHpa(), 1006);
    NEAR(fixed.weather().wind().speed(), 10);
    NEAR(correction.estimateTemperatureBias(raw, fixed), 2);
    THROWS(InvalidObservation, correction.estimateTemperatureBias(raw, observation(5)));
    StationNetwork network(2, 100);
    Station station("M1", minsk(), 4);
    station.record(observation(3, 9), sensor());
    station.record(observation(6, 12), sensor());
    network.add(station);
    const ObservationFusion fusion(sensor(), 3, 0.05);
    CHECK(fusion.select(network, minsk(), 4).hour() == 3);
    CHECK(fusion.select(network, minsk(), 7).hour() == 6);
    NEAR(fusion.score(raw, minsk(), 10), -1);
    THROWS(MissingObservation, fusion.select(network, brest(), 4));
    THROWS(InvalidTime, fusion.select(network, minsk(), -1));
}

void forecastSeriesRules() {
    auto forecast = series();
    CHECK(forecast.location().id() == "minsk");
    CHECK(forecast.issuedAt() == 6);
    CHECK(forecast.window().last() == 9);
    CHECK(forecast.points().size() == 3);
    CHECK(forecast.at(8).hour() == 8);
    CHECK(forecast.at(8).trusted(0.7));
    CHECK(forecast.at(8).isWet(0.8));
    CHECK(forecast.at(8).source() == "unit-model");
    NEAR(forecast.at(8).confidence(), 0.8);
    CHECK(forecast.slice(ForecastWindow(8, 10, 1)).size() == 2);
    THROWS(MissingForecast, forecast.at(6));
    THROWS(InvalidForecast, forecast.add(point(8)));
    THROWS(InvalidForecast, ForecastSeries(minsk(), 9, ForecastWindow(7, 9, 1)));
    THROWS(InvalidForecast, point(8, 0, false, 2));
}

void persistenceAndTrendModels() {
    const PersistenceModel persistence("persistence", 0.9, 0.1);
    NEAR(persistence.confidence(2), 0.7);
    NEAR(persistence.confidence(30), 0);
    const auto prediction = persistence.predict(observation(4, 9), 6);
    CHECK(prediction.source() == "persistence");
    NEAR(prediction.confidence(), 0.63);
    NEAR(prediction.weather().air().temperature().celsius(), 9);
    THROWS(InvalidForecast, persistence.predict(observation(4), 3));
    const TrendModel model(1, 4, 0.8);
    NEAR(model.rate(observation(2, 0), observation(4, 4)), 1);
    NEAR(model.predict(observation(2, 0), observation(4, 4), 9).weather().air().temperature().celsius(), 8);
    THROWS(InvalidForecast, model.rate(observation(4), observation(2)));
    THROWS(InvalidForecast, model.predict(observation(2), observation(4), 3));
}

void terrainAndClimatology() {
    const TerrainAdjustment terrain(minsk(), brest(), 0.5);
    NEAR(terrain.elevationChange(), -80);
    const auto adjusted = terrain.apply(point(7, 10));
    NEAR(adjusted.weather().air().temperature().celsius(), 10.48);
    NEAR(adjusted.weather().wind().speed(), 10);
    const Climatology climate(minsk(), 10, 5, 15);
    NEAR(climate.temperatureAt(12), 15);
    NEAR(climate.temperatureAt(0), 5);
    NEAR(climate.anomaly(point(12, 18)), 3);
}

void ensembleMembersAndRules() {
    const auto sample = series();
    const EnsembleMember member("a", 2, sample);
    CHECK(member.name() == "a" && member.series().issuedAt() == 6);
    NEAR(member.weightedTemperature(8), 24);
    NEAR(member.effectiveWeight(9, 0.5), 0);
    EnsembleForecast model(2, 0.5);
    THROWS(MissingForecast, model.meanTemperature(8));
    model.add(member);
    THROWS(InvalidForecast, model.add(member));
    auto other = ForecastSeries(minsk(), 6, ForecastWindow(8, 8, 1));
    other.add(point(8, 18));
    model.add(EnsembleMember("b", 1, other));
    NEAR(model.meanTemperature(8), 14);
    THROWS(InvalidForecast, model.add(member));
}

void forecastEngineAndCache() {
    const ForecastEngine engine(PersistenceModel("persistence", 0.9, 0.02), TrendModel(1, 4, 0.8), sensor(), 5);
    ObservationHistory history(minsk(), 4, 12);
    const ForecastRequest request(minsk(), 6, ForecastWindow(7, 9, 1));
    THROWS(MissingObservation, engine.generate(request, history));
    history.add(observation(2, 0));
    CHECK(engine.generate(request, history).at(7).source() == "persistence");
    history.add(observation(6, 4));
    const auto trend = engine.generate(request, history);
    NEAR(trend.at(7).weather().air().temperature().celsius(), 5);
    ForecastCache cache(1, 4);
    cache.put(trend);
    CHECK(cache.get(minsk(), 10).issuedAt() == 6);
    THROWS(MissingForecast, cache.get(minsk(), 11));
    THROWS(InvalidForecast, cache.put(ForecastSeries(minsk(), 5, request.window())));
    cache.put(ForecastSeries(brest(), 7, request.window()));
    THROWS(MissingForecast, cache.get(minsk(), 8));
    CHECK(cache.erase(brest()));
    CHECK(!cache.erase(brest()));
}

void updatedForecastComparison() {
    const ForecastComparison comparison(point(7, 2), point(7, 6, true), 3);
    NEAR(comparison.temperatureChange(), 4);
    NEAR(comparison.probabilityChange(), 0.8);
    CHECK(comparison.significant());
    THROWS(InvalidForecast, ForecastComparison(point(7), point(8), 1));
}

void dailyWeatherReport() {
    const auto input = series();
    const ForecastReport report(input, input.window(), 65);
    const auto summary = report.summarize();
    CHECK(summary.sampleCount() == 3);
    CHECK(summary.hasFreezeThaw());
    CHECK(!summary.meetsOutdoorLimits(60, 100));
    NEAR(summary.temperatures().min(), -1);
    NEAR(summary.temperatures().max(), 14);
    NEAR(summary.temperatures().mean(), 25.0 / 3);
    NEAR(summary.temperatures().amplitude(), 15);
    NEAR(summary.wind().maxGust(), 85);
    NEAR(summary.wind().meanSpeed(), 20);
    NEAR(summary.wind().gustExcess(60), 25);
    NEAR(summary.rain().expectedMm(), 19.2);
    CHECK(summary.rain().wetCount() == 2);
    CHECK(summary.rain().reachesProbability(0.7));
    NEAR(summary.rain().collectionLiters(10), 192);
    CHECK(report.render().find("Minsk: 3 samples") != std::string::npos);
    CHECK(report.comfortableHours(ComfortIndex(18, 0.4, 25)).size() == 3);
    THROWS(MissingForecast, TemperatureRange({}));
    THROWS(MissingForecast, WindSummary({}));
}

void travelWindowsAndCoverage() {
    const auto input = series();
    const ComfortIndex comfort(18, 0.4, 25);
    CHECK(comfort.score(input.at(7)) > comfort.score(input.at(8)));
    CHECK(comfort.suitable(input.at(7), 72));
    const TravelWindow window(input.window(), comfort, 72);
    CHECK((window.matchingHours(input) == std::vector<int>{7}));
    CHECK(window.bestHour(input) == 7);
    THROWS(MissingForecast, TravelWindow(input.window(), comfort, 100).bestHour(input));
    const DataCoverage coverage(input.window(), 0.5, 2);
    CHECK((coverage.missingHours(input) == std::vector<int>{9}));
    CHECK(coverage.sufficient(input));
}

void warningRules() {
    const auto rough = point(8, -8, true);
    const auto calm = point(7, 20);
    const WindRule wind(50, 80, 0.5);
    const RainRule rain(8, 0.6, 20);
    const TemperatureRule temperature(0, 30, 0.5);
    CHECK(wind.matches(rough) && wind.severity(rough) == 3);
    CHECK(!wind.matches(calm));
    CHECK(rain.matches(rough) && rain.severity(rough) == 2);
    CHECK(!rain.matches(calm));
    CHECK(temperature.category(rough) == "cold");
    CHECK(temperature.category(point(8, 36)) == "heat" && temperature.severity(point(8, 36)) == 3);
    CHECK(temperature.category(point(8, -8, false, 0.2)).empty());
    CHECK(policy().wouldAlert(minsk(), rough));
    CHECK(!policy().wouldAlert(minsk(), calm));
    CHECK(!policy(false).wouldAlert(minsk(), point(8, -8)));
    THROWS(InvalidAlert, WindRule(80, 50, 0.4));
}

void warningDelivery() {
    const auto input = series();
    const AlertCenter center(policy(), 2, 20);
    CHECK(center.countFor(input, "wind") == 1);
    const auto alerts = center.scan(input);
    CHECK(alerts.size() == 3);
    CHECK(AlertCenter(policy(), 1, 1).scan(input).size() == 1);
    CHECK(alerts.front().location().id() == "minsk");
    CHECK(alerts.front().severity() == 3);
    CHECK(alerts.front().describe().find("High gusts") != std::string::npos);
    const Subscription subscriber("demo", minsk(), "wind", 2);
    const Subscription outsider("other", brest(), "", 1);
    CHECK(subscriber.matches(alerts.front()));
    CHECK(!outsider.matches(alerts.front()));
    NotificationLog log(1, 1);
    CHECK(log.record(subscriber, alerts.front()));
    CHECK(!log.record(subscriber, alerts.front()));
    CHECK(log.delivered(subscriber.deliveryKey(alerts.front())));
    CHECK(!log.record(outsider, alerts.front()));
    CHECK(log.record(Subscription("other", minsk(), "", 1), alerts.back()));
    CHECK(!log.delivered(subscriber.deliveryKey(alerts.front())));
}

void forecastVerification() {
    ObservationHistory observed(minsk(), 4, 12);
    observed.add(observation(7, 1));
    observed.add(observation(8, 11, true));
    const auto input = series();
    const ForecastVerifier verifier(input.window(), 0.2, 0.5);
    CHECK(verifier.match(input, observed).size() == 2);
    const auto metrics = verifier.evaluate(input, observed);
    CHECK(metrics.count() == 2);
    NEAR(metrics.temperatureMae(), 1.5);
    NEAR(metrics.temperatureBias(), -0.5);
    NEAR(metrics.temperatureRmse(), 1.581138830084);
    NEAR(metrics.windMae(), 0);
    NEAR(metrics.brier(), 0.02);
    const QualityGate gate(2, 2, 0.5);
    CHECK(gate.passes(metrics));
    CHECK(gate.status(metrics) == "pass");
    const VerificationReport report(minsk(), metrics, gate);
    CHECK(report.accepted());
    CHECK(report.render().find("temperature MAE 1.50 C") != std::string::npos);
    CHECK(!VerificationReport(minsk(), ErrorMetrics(), gate).accepted());
    CHECK(VerificationReport(minsk(), ErrorMetrics(), gate).render().find("insufficient pairs") != std::string::npos);
    THROWS(InvalidVerification, VerificationSample(point(7), observation(8), 0.1));
    THROWS(InvalidVerification, ErrorMetrics().temperatureMae());
}

void calibrationAndSkill() {
    const auto good = errorsFor(11, 10);
    const auto bad = errorsFor(14, 10);
    const SkillScore skill(good, bad, 0.5);
    NEAR(skill.temperatureSkill(), 0.75);
    CHECK(skill.improves());
    THROWS(InvalidVerification, SkillScore(good, errorsFor(10, 10), 0).temperatureSkill());
    const CalibrationReport report(bad, 1, 2);
    NEAR(report.suggestedDelta(), -2);
    NEAR(report.correction().apply(observation(7, 10)).weather().air().temperature().celsius(), 8);
    THROWS(InvalidVerification, CalibrationReport(bad, 2, 2).suggestedDelta());
    CHECK(QualityGate(1, 1, 0.5).status(bad) == "above error limit");
}

void invalidConfigurations() {
    THROWS(InvalidObservation, Station("", minsk(), 0));
    THROWS(InvalidObservation, ObservationHistory(minsk(), 1, 0));
    THROWS(InvalidObservation, ObservationFusion(sensor(), 200, 0));
    THROWS(InvalidMeasurement, SensorCheck(3, 2, 1, 50));
    THROWS(InvalidMeasurement, BiasCorrection(60, 0, 1));
    THROWS(InvalidForecast, PersistenceModel("", 0.9, 0));
    THROWS(InvalidForecast, TrendModel(-1, 2, 0.5));
    THROWS(InvalidForecast, TerrainAdjustment(minsk(), brest(), 4));
    THROWS(InvalidForecast, Climatology(minsk(), 0, 0, 24));
    THROWS(InvalidForecast, EnsembleForecast(0, 0.5));
    THROWS(InvalidForecast, EnsembleMember("", 1, series()));
    THROWS(InvalidForecast, ForecastCache(0, 0));
    THROWS(InvalidForecast, TravelWindow(series().window(), ComfortIndex(18, 1, 20), 101));
    THROWS(InvalidForecast, DataCoverage(series().window(), 0.7, 0));
    THROWS(InvalidAlert, RainRule(4, 2, 20));
    THROWS(InvalidAlert, TemperatureRule(1, 0, 0));
    THROWS(InvalidAlert, AlertCenter(policy(), 1, 0));
    THROWS(InvalidAlert, NotificationLog(0, 1));
    THROWS(InvalidAlert, Subscription("", minsk(), "", 1));
    THROWS(InvalidVerification, QualityGate(0, 0, 0));
}

void cliForecastLifecycle() {
    const auto output = runCli("help\nlocations\nstations minsk\nobservations minsk 6\nnearest minsk 4\n"
        "forecast minsk 6 9 11 1\nshow minsk 6\nsummary minsk 6\nwindows minsk 6 20\n"
        "observe M1 9 8 80 1007 20 260 50 100 10 rain\nverify minsk 9\nquit\n");
    CHECK(output.find("Error:") == std::string::npos);
    CHECK(output.find("minsk | Minsk") != std::string::npos);
    CHECK(output.find("Active stations near Minsk: M1") != std::string::npos);
    CHECK(output.find("Station M1 | hour 3") != std::string::npos);
    CHECK(output.find("Minsk: 3 samples") != std::string::npos);
    CHECK(output.find("Minsk: 1 pairs") != std::string::npos);
}

void cliAlertsAndDeduplication() {
    const auto output = runCli("forecast minsk 6 9 11 1\nalerts minsk 6\nsubscribe demo minsk wind 1\n"
        "notify minsk 6\nnotify minsk 6\nsubscribe second brest all 1\nquit\n");
    CHECK(output.find("Simulated alerts: 6") != std::string::npos);
    CHECK(output.find("New simulated notifications: 3") != std::string::npos);
    CHECK(output.find("New simulated notifications: 0") != std::string::npos);
}

void cliInvalidInputs() {
    const auto output = runCli("\nfoo\nforecast missing 6 7 8 1\nforecast minsk 6 7 8 x\n"
        "forecast minsk -1 7 8 1\nshow minsk 7\nstation-add B2 brest\nstation-state B2 invalid\n"
        "station-state B2 off\nstations brest\nsubscribe demo minsk unknown 1\nquit extra\nquit\n");
    CHECK(output.find("Unknown command.") != std::string::npos);
    CHECK(output.find("Unknown location: missing") != std::string::npos);
    CHECK(output.find("Invalid number: x") != std::string::npos);
    CHECK(output.find("Invalid simulation hour.") != std::string::npos);
    CHECK(output.find("Forecast is missing") != std::string::npos);
    CHECK(output.find("Station B2 is off") != std::string::npos);
    CHECK(output.find("Active stations near Brest: B1\n") != std::string::npos);
    CHECK(output.find("Unknown alert category.") != std::string::npos);
    CHECK(output.find("Unexpected argument: extra") != std::string::npos);
}

void cliSessionAndFailedObservation() {
    const auto first = runCli("station-state M1 off\nobserve M1 9 10 80 1007 20 90 30 0 0 none\n"
        "station-state M1 on\nobserve M1 9 10 80 1007 20 90 30 0 0 none\nobservations minsk 9\n");
    CHECK(first.find("Station cannot accept this observation.") != std::string::npos);
    CHECK(first.find("Observation recorded for M1 at hour 9") != std::string::npos);
    CHECK(first.find("Hour 9 | 10.0") != std::string::npos);
    CHECK(runCli("observations minsk 9\n").find("Hour 9 |") == std::string::npos);
}
