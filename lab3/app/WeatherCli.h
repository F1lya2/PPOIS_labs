#pragma once

#include "alerts/AlertCenter.h"
#include "alerts/NotificationLog.h"
#include "forecast/ForecastCache.h"
#include "forecast/ForecastEngine.h"
#include "observations/ObservationFusion.h"
#include "reports/ComfortIndex.h"
#include <iosfwd>
#include <map>
#include <vector>

/** @brief Interactive weather forecast demonstration.
 * @ingroup console
 */
class WeatherCli {
public:
    WeatherCli();
    void run(std::istream& input, std::ostream& output);

private:
    using Handler = void (WeatherCli::*)(std::istream&, std::ostream&);
    struct Command {
        const char* name;
        const char* args;
        Handler handler;
    };
    static const std::vector<Command>& commands();

    std::map<std::string, Location> locations_;
    std::map<std::string, ObservationHistory> histories_;
    StationNetwork network_;
    SensorCheck check_;
    ForecastEngine engine_;
    ForecastCache cache_;
    AlertCenter alerts_;
    ComfortIndex comfort_;
    NotificationLog notifications_;
    std::vector<Subscription> subscriptions_;

    const Location& location(const std::string& id) const;
    const ForecastSeries& readForecast(std::istream& input) const;
    void addStation(const std::string& id, const Location& site);
    void record(const Observation& observation);
    void help(std::istream& input, std::ostream& output);
    void locations(std::istream& input, std::ostream& output);
    void stations(std::istream& input, std::ostream& output);
    void stationAdd(std::istream& input, std::ostream& output);
    void stationState(std::istream& input, std::ostream& output);
    void observe(std::istream& input, std::ostream& output);
    void observations(std::istream& input, std::ostream& output);
    void nearest(std::istream& input, std::ostream& output);
    void forecast(std::istream& input, std::ostream& output);
    void show(std::istream& input, std::ostream& output);
    void summary(std::istream& input, std::ostream& output);
    void windows(std::istream& input, std::ostream& output);
    void alerts(std::istream& input, std::ostream& output);
    void subscribe(std::istream& input, std::ostream& output);
    void notify(std::istream& input, std::ostream& output);
    void verify(std::istream& input, std::ostream& output);
};
