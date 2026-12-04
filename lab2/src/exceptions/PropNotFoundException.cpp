#include "exceptions/PropNotFoundException.h"

PropNotFoundException::PropNotFoundException(const std::string& name)
    : TheaterException("Реквизит '" + name + "' не найден."), propName(name) {}
const std::string& PropNotFoundException::getPropName() const { return propName; }
