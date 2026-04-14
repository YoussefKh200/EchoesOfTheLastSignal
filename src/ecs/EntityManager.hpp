#pragma once

#include "Entity.hpp"
#include <vector>
#include <memory>
#include <algorithm>

namespace echo {

class EntityManager {
public:
    static EntityManager& instance() {
        static EntityManager inst;
        return inst;
    }

    Entity& createEntity() {
        entities.emplace_back(std::make_unique<Entity>(nextId()));
        return *entities.back();
    }

    Entity& getEntity(uint id) {
        for (auto& e : entities) {
            if (e->getId() == id) return *e;
        }
        throw std::runtime_error("Entity not found");
    }

    void destroyEntity(uint id) {
        for (auto& e : entities) {
            if (e->getId() == id) {
                e->destroy();
                return;
            }
        }
    }

    void update() {
        entities.erase(
            std::remove_if(entities.begin(), entities.end(),
                [](const auto& e) { return e->isMarkedForDestruction(); }),
            entities.end());
    }

    template<typename T>
    std::vector<Entity*> getEntitiesWithComponent() {
        std::vector<Entity*> result;
        for (auto& e : entities) {
            if (e->hasComponent<T>()) {
                result.push_back(e.get());
            }
        }
        return result;
    }

private:
    EntityManager() = default;
    std::vector<std::unique_ptr<Entity>> entities;
};

} // namespace echo
