#pragma once

#include "exceptions/TheaterException.h"

/** @brief A requested prop is missing from inventory.
 * @ingroup exceptions
 */
class PropNotFoundException : public TheaterException {
private:
    std::string propName;

public:
    explicit PropNotFoundException(const std::string& name);
    const std::string& getPropName() const;
};
