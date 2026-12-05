#include "exceptions/TheaterException.h"

TheaterException::TheaterException(const std::string& message, const std::string& details)
    : std::runtime_error(message), context(details) {}
const std::string& TheaterException::getContext() const { return context; }
