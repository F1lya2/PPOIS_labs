#include "alerts/RainRule.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"

RainRule::RainRule(double amount, double probability, double severeAmount)
    : amount_(amount), probability_(probability), severeAmount_(severeAmount) {
    if (!(inRange(amount, 0.1, 1000) && inRange(probability, 0, 1) && inRange(severeAmount, amount, 1000))) throw InvalidAlert("Invalid precipitation warning thresholds.");
}

bool RainRule::matches(const ForecastPoint& point) const { return point.isWet(probability_) && point.weather().precipitation().amountMm() >= amount_; }

int RainRule::severity(const ForecastPoint& point) const { return point.weather().precipitation().amountMm() >= severeAmount_ ? 3 : 2; }
