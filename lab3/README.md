# Lab 3 – Weather Forecast

A C++17 console application for recording weather observations, generating hourly forecasts, evaluating alerts, and checking model errors. The example session uses simulated station data for Minsk and Brest. It runs offline and the results describe a simulated forecast.

## Build, run, and test

From the directory containing the extracted lab3 folder, run the following.

```sh
cd lab3
cmake -S . -B build
cmake --build build --parallel 2
./build/weather
ctest --test-dir build --output-on-failure
```

Each of the 24 tests has its own CTest entry. Run `ctest --test-dir build -N` to list them or add `-R '^cli'` to run the console tests. The direct test runner lives at `./build/weather_tests`.

### Line coverage

Use GCC and LCOV. Run these commands from `lab3`.

```sh
cmake -S . -B build-coverage -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build build-coverage --parallel 2
ctest --test-dir build-coverage --output-on-failure
lcov --capture --directory build-coverage --output-file build-coverage/all.info
lcov --extract build-coverage/all.info "$PWD/src/*" "$PWD/app/WeatherCli.cpp" \
  --output-file build-coverage/coverage.info
lcov --summary build-coverage/coverage.info
```

The local run measured **98.78% (890 of 901 executable lines)** on model and console implementation lines. GitHub Actions requires line coverage strictly greater than 90% and runs Cppcheck with a failing exit code for diagnostics.

### Doxygen

```sh
mkdir -p build
doxygen doxyfile
xdg-open build/docs/html/index.html
```

Doxygen uses this README as its home page. Header comments assign classes to topic groups. The generated pages and build directories are ignored by Git.

## Console commands

Hours are nonnegative UTC offsets from the start of the simulated timeline. At startup station M1 has Minsk observations at hours 0, 3 and 6. B1 has one Brest observation at hour 6. A forecast generated without a recent temperature trend uses the latest observed conditions. When both older and newer readings qualify, a bounded temperature trend is used. Other quantities follow the latest observation in this educational model.

| Area | Commands |
|---|---|
| Locations and stations | `locations`, `stations CITY`, `station-add ID CITY`, `station-state ID on\|off` |
| Observations | `observe ID HOUR C HUMIDITY HPA SPEED DIRECTION GUST PROBABILITY% MM PHASE`, `observations CITY AS_OF`, `nearest CITY AS_OF` |
| Forecast and reports | `forecast CITY ISSUE FIRST LAST STEP`, `show CITY AS_OF`, `summary CITY AS_OF`, `windows CITY AS_OF MIN_SCORE` |
| Simulated alerts | `alerts CITY AS_OF`, `subscribe USER CITY CATEGORY MIN_LEVEL`, `notify CITY AS_OF` |
| Verification | `verify CITY AS_OF` |
| Navigation | `help`, `quit` |

Air temperature is in °C, relative humidity and precipitation probability are percentages, pressure is in hPa, wind and gusts are in km/h, direction is in degrees, and precipitation amount is in mm for the sampled hour. Precipitation phase is `rain`, `snow` or `none`. Alert categories are `wind`, `precip`, `cold`, `heat` and the subscription wildcard `all`. Forecasts, subscriptions, and observations live in the current session.

### Demonstration for the instructor

Enter these commands in a fresh console session.

```text
locations
stations minsk
observations minsk 6
nearest minsk 4
forecast minsk 6 9 12 1
show minsk 6
summary minsk 6
windows minsk 6 50
alerts minsk 6
subscribe student minsk wind 1
notify minsk 6
notify minsk 6
observe M1 9 8 80 1007 20 260 50 100 10 rain
verify minsk 9
quit
```

The forecast contains four points. The first predicted temperature is 6.5 °C and the series grows to 9.0 °C. The first notification pass records four wind alerts for the subscriber. The second pass finds that all four have already been recorded. The observation at hour 9 gives the verifier one match and a temperature MAE of 1.50 °C. The verification compares the already-issued forecast with the later reading.

## GitHub Actions and releases

The workflow lives at `.github/workflows/lab3.yml` in the repository root. A push to `main` or a feature branch and a pull request to `main` trigger verification for changes to Lab 3 or the workflow. The workflow compiles, runs CTest, enforces the coverage threshold, runs Cppcheck, and generates the documentation. A pushed `lab3-v*` tag enables the release job after verification succeeds.

```sh
git tag -a lab3-v1.0.0 -m "Release Lab 3 Weather Forecast v1.0.0"
git push origin lab3-v1.0.0
```

Use a free tag on the branch containing the weather project. Download `weather-linux-x86_64.tar.gz` from the release assets and run it on Linux x86-64.

```sh
tar -xzf weather-linux-x86_64.tar.gz
./weather
```

## Assignment requirements

| Item | Minimum | Implemented |
|---|---:|---:|
| Domain classes | 50 | 50 |
| Instance fields | 150 | 170 |
| Domain behaviors | 100 | 111 documented behaviors |
| Associations | 30 | 87 distinct pairs through fields and parameters |
| Custom exceptions | 12 | 12 specialized exceptions and a base exception |

The class tables show 50 directed field associations. The assignment total counts a pair once when either class uses the other as a field or as a method parameter. Constructors and trivial getters are excluded from the behavior count.

[Assignment](https://github.com/alix-zzh/ppois-course/blob/master/ru/lab3.md) · [Course checklist](https://github.com/alix-zzh/ppois-course/blob/master/ru/checklist.md)

## Classes, fields and methods

### Locations, time and meteorological units

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `Coordinate` | `latitude_`, `longitude_`, `elevationM_` | `Coordinate`, `latitude`, `longitude`, `elevationM`, `distanceKm`, `elevationDifference` | — |
| `Location` | `id_`, `name_`, `coordinate_`, `utcOffset_` | `Location`, `id`, `name`, `coordinate`, `matches`, `localHour` | `Coordinate` |
| `ForecastWindow` | `first_`, `last_`, `step_` | `ForecastWindow`, `first`, `last`, `contains`, `hours` | — |
| `Temperature` | `celsius_`, `reference_`, `lapseRate_` | `Temperature`, `celsius`, `fahrenheit`, `anomaly`, `shifted` | — |
| `Wind` | `speed_`, `direction_`, `gust_` | `Wind`, `speed`, `direction`, `gust`, `crosswind`, `scaled` | — |
| `Precipitation` | `probability_`, `amountMm_`, `phase_` | `Precipitation`, `probability`, `amountMm`, `phase`, `likely`, `expectedMm` | — |

### Stations, observations and calibration

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `AirState` | `temperature_`, `humidity_`, `pressureHpa_` | `AirState`, `temperature`, `humidity`, `pressureHpa`, `humid`, `corrected` | `Temperature` |
| `LocalWeather` | `air_`, `wind_`, `precipitation_` | `LocalWeather`, `air`, `wind`, `precipitation`, `condition`, `withAir` | `AirState`, `Precipitation`, `Wind` |
| `Observation` | `stationId_`, `location_`, `hour_`, `weather_`, `quality_` | `Observation`, `stationId`, `location`, `hour`, `weather`, `quality`, `isFresh`, `belongsTo` | `LocalWeather`, `Location` |
| `SensorCheck` | `minTemp_`, `maxTemp_`, `minQuality_`, `maxGust_` | `SensorCheck`, `accepts`, `validate` | — |
| `Station` | `id_`, `location_`, `active_`, `capacity_`, `readings_` | `Station`, `id`, `location`, `active`, `setActive`, `record`, `latest`, `within` | `Location`, `Observation` |
| `StationNetwork` | `stations_`, `limit_`, `radiusKm_` | `StationNetwork`, `add`, `find`, `nearby` | `Station` |
| `ObservationHistory` | `location_`, `capacity_`, `maxLookback_`, `observations_` | `ObservationHistory`, `add`, `recent`, `at` | `Location`, `Observation` |
| `BiasCorrection` | `temperatureDelta_`, `pressureDelta_`, `windFactor_` | `BiasCorrection`, `apply`, `estimateTemperatureBias` | — |
| `ObservationFusion` | `check_`, `maxAge_`, `distancePenalty_` | `ObservationFusion`, `score`, `select` | `SensorCheck` |

### Forecast models, ensembles and caching

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `ForecastPoint` | `hour_`, `weather_`, `confidence_`, `source_` | `ForecastPoint`, `hour`, `weather`, `confidence`, `source`, `trusted`, `isWet` | `LocalWeather` |
| `ForecastSeries` | `location_`, `issuedAt_`, `window_`, `points_` | `ForecastSeries`, `location`, `issuedAt`, `window`, `points`, `add`, `at`, `slice` | `ForecastPoint`, `ForecastWindow`, `Location` |
| `ForecastRequest` | `location_`, `issuedAt_`, `window_` | `ForecastRequest`, `location`, `issuedAt`, `window`, `leadHours`, `key` | `ForecastWindow`, `Location` |
| `PersistenceModel` | `name_`, `maxConfidence_`, `hourlyDecay_` | `PersistenceModel`, `confidence`, `predict` | — |
| `TrendModel` | `maxRate_`, `maxExtrapolation_`, `confidence_` | `TrendModel`, `rate`, `predict` | — |
| `TerrainAdjustment` | `source_`, `target_`, `windFactor_` | `TerrainAdjustment`, `elevationChange`, `apply` | `Location` |
| `Climatology` | `location_`, `dailyMean_`, `amplitude_`, `peakHour_` | `Climatology`, `temperatureAt`, `anomaly` | `Location` |
| `EnsembleMember` | `name_`, `weight_`, `series_` | `EnsembleMember`, `name`, `series`, `weightedTemperature`, `effectiveWeight` | `ForecastSeries` |
| `EnsembleForecast` | `members_`, `limit_`, `minConfidence_` | `EnsembleForecast`, `add`, `meanTemperature` | `EnsembleMember` |
| `ForecastEngine` | `persistence_`, `trend_`, `check_`, `lookback_` | `ForecastEngine`, `supportsTrend`, `generate` | `PersistenceModel`, `SensorCheck`, `TrendModel` |
| `ForecastCache` | `entries_`, `limit_`, `ttl_` | `ForecastCache`, `put`, `get`, `erase` | `ForecastSeries` |
| `ForecastComparison` | `baseline_`, `updated_`, `tolerance_` | `ForecastComparison`, `temperatureChange`, `significant`, `probabilityChange` | `ForecastPoint` |

### Weather summaries and activity windows

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `TemperatureRange` | `min_`, `max_`, `mean_`, `count_` | `TemperatureRange`, `min`, `max`, `mean`, `amplitude`, `crosses` | — |
| `WindSummary` | `maxGust_`, `meanSpeed_`, `count_` | `WindSummary`, `maxGust`, `meanSpeed`, `meetsGustLimit`, `gustExcess` | — |
| `RainAccumulator` | `expectedMm_`, `maxProbability_`, `wetCount_` | `RainAccumulator`, `expectedMm`, `wetCount`, `reachesProbability`, `collectionLiters` | — |
| `DailySummary` | `temperatures_`, `rain_`, `wind_`, `sampleCount_` | `DailySummary`, `temperatures`, `rain`, `wind`, `sampleCount`, `hasFreezeThaw`, `meetsOutdoorLimits` | `RainAccumulator`, `TemperatureRange`, `WindSummary` |
| `ComfortIndex` | `preferredC_`, `windPenalty_`, `rainPenalty_` | `ComfortIndex`, `score`, `suitable` | — |
| `TravelWindow` | `window_`, `index_`, `minScore_` | `TravelWindow`, `matchingHours`, `bestHour` | `ComfortIndex`, `ForecastWindow` |
| `ForecastReport` | `series_`, `window_`, `comfortMinimum_` | `ForecastReport`, `summarize`, `render`, `comfortableHours` | `ForecastSeries`, `ForecastWindow` |
| `DataCoverage` | `window_`, `minimumConfidence_`, `minimumSamples_` | `DataCoverage`, `missingHours`, `sufficient` | `ForecastWindow` |

### Simulated weather warnings and subscriptions

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `WeatherAlert` | `category_`, `location_`, `hour_`, `severity_`, `detail_` | `WeatherAlert`, `category`, `location`, `severity`, `key`, `describe` | `Location` |
| `WindRule` | `limit_`, `severeLimit_`, `minConfidence_` | `WindRule`, `matches`, `severity` | — |
| `RainRule` | `amount_`, `probability_`, `severeAmount_` | `RainRule`, `matches`, `severity` | — |
| `TemperatureRule` | `low_`, `high_`, `minConfidence_` | `TemperatureRule`, `category`, `severity` | — |
| `AlertPolicy` | `wind_`, `rain_`, `temperature_`, `temperatureEnabled_` | `AlertPolicy`, `evaluate`, `wouldAlert` | `RainRule`, `TemperatureRule`, `WindRule` |
| `AlertCenter` | `policy_`, `minSeverity_`, `limit_` | `AlertCenter`, `scan`, `countFor` | `AlertPolicy` |
| `Subscription` | `subscriber_`, `location_`, `category_`, `minimum_` | `Subscription`, `matches`, `deliveryKey` | `Location` |
| `NotificationLog` | `deliveries_`, `limit_`, `minSeverity_` | `NotificationLog`, `delivered`, `record` | — |

### Forecast error and verification

| Class | Fields | Methods | Field associations |
|---|---|---|---|
| `VerificationSample` | `forecast_`, `observation_`, `wetMm_` | `VerificationSample`, `temperatureError`, `windError`, `precipitationError` | `ForecastPoint`, `Observation` |
| `ErrorMetrics` | `count_`, `temperatureAbs_`, `temperatureSquared_`, `temperatureSigned_`, `windAbs_`, `brierSum_` | `ErrorMetrics`, `add`, `count`, `temperatureMae`, `temperatureBias`, `windMae`, `brier`, `temperatureRmse` | — |
| `ForecastVerifier` | `window_`, `wetMm_`, `minimumConfidence_` | `ForecastVerifier`, `match`, `evaluate` | `ForecastWindow` |
| `QualityGate` | `minCount_`, `maxMae_`, `maxBrier_` | `QualityGate`, `passes`, `status` | — |
| `SkillScore` | `model_`, `baseline_`, `tolerance_` | `SkillScore`, `temperatureSkill`, `improves` | `ErrorMetrics` |
| `CalibrationReport` | `metrics_`, `minCount_`, `maxCorrection_` | `CalibrationReport`, `suggestedDelta`, `correction` | `ErrorMetrics` |
| `VerificationReport` | `location_`, `metrics_`, `gate_` | `VerificationReport`, `accepted`, `render` | `ErrorMetrics`, `Location`, `QualityGate` |

## Custom exceptions

| Type | Responsibility |
|---|---|
| `WeatherError` | Base exception for the forecast domain. |
| `InvalidCoordinate` | A coordinate is outside the supported geographic range. |
| `InvalidTime` | A forecast time or time window is invalid. |
| `InvalidMeasurement` | A weather measurement is nonfinite or outside its accepted range. |
| `UnknownLocation` | The requested location is not registered. |
| `DuplicateStation` | A station with the same identifier already exists. |
| `UnknownStation` | The requested station is not registered. |
| `InvalidObservation` | An observation cannot be accepted by its station or data archive. |
| `MissingObservation` | The requested observation is missing or outdated. |
| `InvalidForecast` | A forecast or forecast configuration violates a domain rule. |
| `MissingForecast` | The requested forecast or forecast point is unavailable. |
| `InvalidAlert` | A weather alert or notification rule is invalid. |
| `InvalidVerification` | Forecasts and observations cannot be matched for verification. |
