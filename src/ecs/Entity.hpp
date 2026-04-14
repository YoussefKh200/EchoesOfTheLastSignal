#pragma once

#include "Component.hpp"
#include <memory>
#include <unordered_map>

namespace echo {

class Entity {
public:
    Entity(uint id) : id(id) {}

    uint getId() const { return id; }

    template<typename T, typename... Args>
    T& addComponent(Args&&... args) {
        auto comp = std::make_unique<T>(std::forward<Args>(args)...);
        comp->entityId = id;
        components[std::type_index(typeid(T))] = std::move(comp);
        return *static_cast<T*>(components[std::type_index(typeid(T))].get());
    }

    template<typename T>
    T& getComponent() {
        auto it = components.find(std::type_index(typeid(T)));
        if (it == components.end()) {
            return addComponent<T>();
        }
        return *static_cast<T*>(it->second.get());
    }

    template<typename T>
    bool hasComponent() const {
        return components.find(std::type_index(typeid(T))) != components.end();
    }

    template<typename T>
    void removeComponent() {
        components.erase(std::type_index(typeid(T)));
    }

    void destroy() { markedForDestruction = true; }
    bool isMarkedForDestruction() const { return markedForDestruction; }

private:
    uint id;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> components;
    bool markedForDestruction = false;
};

} // namespace echo
