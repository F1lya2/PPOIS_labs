#include "exceptions/InvalidPerformanceStateException.h"

InvalidPerformanceStateException::InvalidPerformanceStateException(const std::string& action, const std::string& performance)
    : TheaterException("Performance state prevents operation: " + action, performance), operation(action) {}

const std::string& InvalidPerformanceStateException::getOperation() const { return operation; }
