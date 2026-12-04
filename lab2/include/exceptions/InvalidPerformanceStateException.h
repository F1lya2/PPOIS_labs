#pragma once

#include "exceptions/TheaterException.h"

/// The performance state does not allow an operation.
class InvalidPerformanceStateException : public TheaterException {
private:
    std::string operation;

public:
    InvalidPerformanceStateException(const std::string& action, const std::string& performance);
    const std::string& getOperation() const;
};
