#pragma once

#include <stdexcept>

namespace lab {

/** @brief Reports an absent graph element or an invalid graph iterator. */
class GraphError : public std::logic_error {
public:
    using std::logic_error::logic_error;
};

} // namespace lab
