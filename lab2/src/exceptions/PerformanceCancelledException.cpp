#include "exceptions/PerformanceCancelledException.h"

PerformanceCancelledException::PerformanceCancelledException(const std::string& title, const std::string& cancellationReason)
    : TheaterException("Спектакль '" + title + "' отменен. Причина: " + cancellationReason),
      performanceName(title), reason(cancellationReason) {}
const std::string& PerformanceCancelledException::getPerformanceName() const { return performanceName; }
const std::string& PerformanceCancelledException::getReason() const { return reason; }
