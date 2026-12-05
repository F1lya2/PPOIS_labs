#pragma once

#include "infrastructure/Prop.h"
#include <map>

/** @brief Inventory and dispatch of stage props.
 * @ingroup operations
 */
class PropInventory {
private:
    std::string storageName;
    std::size_t shelfLimit;
    std::map<std::string, Prop> props;

    Prop& find(const std::string& name);

public:
    PropInventory(const std::string& storage, std::size_t maximumProps);
    void registerProp(const Prop& prop);
    /** @brief Send a prop from storage to a different location.
     */
    void dispatch(const std::string& name, const std::string& destination);
    void receive(const std::string& name);
    std::size_t countInStorage() const;
    bool isAt(const std::string& name, const std::string& location) const;
    const std::map<std::string, Prop>& getProps() const;
    /** @brief Set the current location of an existing prop.
     */
    void move(const std::string& name, const std::string& destination);
};
