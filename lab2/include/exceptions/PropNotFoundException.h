#pragma once

#include "exceptions/TheaterException.h"

/// A requested prop is missing from inventory.
class PropNotFoundException : public TheaterException {
private:
    std::string propName;

public:
    explicit PropNotFoundException(const std::string& name);
    const std::string& getPropName() const;
};
