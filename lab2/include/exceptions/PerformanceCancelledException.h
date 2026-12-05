#pragma once

#include "exceptions/TheaterException.h"

/** @brief An operation cannot proceed on a cancelled performance.
 * @ingroup exceptions
 */
class PerformanceCancelledException : public TheaterException {
private:
    std::string performanceName;
    std::string reason;

public:
    PerformanceCancelledException(const std::string& title, const std::string& cancellationReason);
    const std::string& getPerformanceName() const;
    const std::string& getReason() const;
};
