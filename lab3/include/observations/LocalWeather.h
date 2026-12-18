#pragma once

#include "observations/AirState.h"
#include "core/Precipitation.h"
#include "core/Wind.h"
#include <string>

/** @brief Combined air state, wind and precipitation.
 * @ingroup observations
 */
class LocalWeather {
public:
    LocalWeather(const AirState& air, const Wind& wind, Precipitation precipitation);
    const AirState& air() const;
    const Wind& wind() const;
    const Precipitation& precipitation() const;
    /** @brief Classify the conditions shown in the console.
     */
    std::string condition() const;
    LocalWeather withAir(const AirState& air) const;

private:
    AirState air_;
    Wind wind_;
    Precipitation precipitation_;
};
