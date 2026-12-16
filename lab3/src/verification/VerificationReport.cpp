#include "verification/VerificationReport.h"
#include <iomanip>
#include <sstream>
#include <utility>

VerificationReport::VerificationReport(Location location, const ErrorMetrics& metrics, const QualityGate& gate)
    : location_(std::move(location)), metrics_(metrics), gate_(gate) {}

bool VerificationReport::accepted() const { return gate_.passes(metrics_); }

std::string VerificationReport::render() const {
    std::ostringstream out;
    out << location_.name() << ": " << metrics_.count() << " pairs | " << gate_.status(metrics_);
    if (metrics_.count() > 0) {
        out << std::fixed << std::setprecision(2) << " | temperature MAE " << metrics_.temperatureMae()
            << " C | RMSE " << metrics_.temperatureRmse() << " C | Brier " << metrics_.brier();
    }
    return out.str();
}
