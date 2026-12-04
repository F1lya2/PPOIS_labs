#include "operations/PropInventory.h"
#include "exceptions/TheaterException.h"
#include "exceptions/PropNotFoundException.h"
#include <algorithm>
#include <utility>

PropInventory::PropInventory(const std::string& storage, std::size_t maximumProps)
    : storageName(storage), shelfLimit(maximumProps) {
    if (storage.empty() || shelfLimit == 0) throw TheaterException("Invalid prop storage.");
}

void PropInventory::registerProp(const Prop& prop) {
    if (props.size() >= shelfLimit || props.find(prop.getName()) != props.end()) {
        throw TheaterException("Prop inventory is full or the prop is already registered.");
    }
    Prop stored(prop);
    stored.moveTo(storageName);
    props.emplace(prop.getName(), std::move(stored));
}

void PropInventory::dispatch(const std::string& name, const std::string& destination) {
    auto& prop = find(name);
    if (!prop.isAt(storageName) || destination == storageName) throw TheaterException("Prop cannot be dispatched.", name);
    prop.moveTo(destination);
}

void PropInventory::receive(const std::string& name) {
    find(name).moveTo(storageName);
}

std::size_t PropInventory::countInStorage() const {
    return static_cast<std::size_t>(std::count_if(props.begin(), props.end(), [&](const auto& entry) {
        return entry.second.isAt(storageName);
    }));
}

Prop& PropInventory::find(const std::string& name) {
    const auto found = props.find(name);
    if (found == props.end()) throw PropNotFoundException(name);
    return found->second;
}

bool PropInventory::isAt(const std::string& name, const std::string& location) const {
    const auto found = props.find(name);
    return found != props.end() && found->second.isAt(location);
}

const std::map<std::string, Prop>& PropInventory::getProps() const { return props; }

void PropInventory::move(const std::string& name, const std::string& destination) {
    find(name).moveTo(destination);
}
