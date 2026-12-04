#pragma once

#include "exceptions/TheaterException.h"

/// An operation cannot proceed on a cancelled performance.
class PerformanceCancelledException : public TheaterException {
private:
    std::string performanceName;
    std::string reason;

public:
    PerformanceCancelledException(const std::string& title, const std::string& cancellationReason);
    const std::string& getPerformanceName() const;
    const std::string& getReason() const;
};
