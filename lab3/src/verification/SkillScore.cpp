#include "verification/SkillScore.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidVerification.h"

SkillScore::SkillScore(const ErrorMetrics& model, const ErrorMetrics& baseline, double tolerance)
    : model_(model), baseline_(baseline), tolerance_(tolerance) {
    if (!(model_.count() > 0 && model_.count() == baseline_.count() && inRange(tolerance, 0, 1))) throw InvalidVerification("Skill score requires equal, nonempty samples and a valid tolerance.");
}

double SkillScore::temperatureSkill() const {
    const double error = baseline_.temperatureMae();
    if (error <= 0) throw InvalidVerification("Baseline MAE must be positive.");
    return 1 - model_.temperatureMae() / error;
}

bool SkillScore::improves() const { return temperatureSkill() > tolerance_; }
