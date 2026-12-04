#pragma once

#include <stdexcept>
#include <string>

class TheaterException : public std::runtime_error {

protected:
    std::string context;

public:
    explicit TheaterException(const std::string& message, const std::string& details = "");
    const std::string& getContext() const;
};
