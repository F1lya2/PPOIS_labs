#pragma once

#include "exceptions/TheaterException.h"

/** @brief The performance state does not allow an operation.
 * @ingroup exceptions
 */
class InvalidPerformanceStateException : public TheaterException {
private:
    std::string operation;

public:
    InvalidPerformanceStateException(const std::string& action, const std::string& performance);
    const std::string& getOperation() const;
};
