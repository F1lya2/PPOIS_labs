#pragma once

#include <stdexcept>
#include <string>

/** @brief Base exception carrying a theater error message and optional context.
 * @ingroup exceptions
 */
class TheaterException : public std::runtime_error {

protected:
    std::string context;

public:
    explicit TheaterException(const std::string& message, const std::string& details = "");
    const std::string& getContext() const;
};
