#pragma once

#include "EntityManager.hpp"
#include "../core/Game.hpp"

namespace echo {

class System {
public:
    virtual ~System() = default;
    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
};

// Movement system - applies velocity to transform
class MovementSystem : public System {
public:
    void update(float dt) override {
        auto entities = EntityManager::instance().getEntitiesWithComponent<TransformComponent>();
        for (auto* e : entities) {
            if (e->hasComponent<PhysicsComponent>()) {
                auto& phys = e->getComponent<PhysicsComponent>();
                auto& trans = e->getComponent<TransformComponent>();
                trans.velocity += phys.acceleration * dt;
                trans.position += trans.velocity * dt;
            } else {
                auto& trans = e->getComponent<TransformComponent>();
                trans.position += trans.velocity * dt;
            }
        }
    }
    void render(SDL_Renderer*) override {}
};

// Render system
class RenderSystem : public System {
public:
    void update(float) override {}

    void render(SDL_Renderer* renderer) override {
        auto entities = EntityManager::instance().getEntitiesWithComponent<RenderComponent>();

        // Sort by layer
        std::sort(entities.begin(), entities.end(), [](Entity* a, Entity* b) {
            return a->getComponent<RenderComponent>().layer <
                   b->getComponent<RenderComponent>().layer;
        });

        for (auto* e : entities) {
            auto& render = e->getComponent<RenderComponent>();
            if (!render.visible || !render.texture) continue;

            auto& trans = e->getComponent<TransformComponent>();
            render.destRect = {
                trans.position.x, trans.position.y,
                trans.scale.x * (render.srcRect.w > 0 ? render.srcRect.w : 32),
                trans.scale.y * (render.srcRect.h > 0 ? render.srcRect.h : 32)
            };

            SDL_Rect src = {(int)render.srcRect.x, (int)render.srcRect.y,
                           (int)render.srcRect.w, (int)render.srcRect.h};
            SDL_Rect dst = {(int)render.destRect.x, (int)render.destRect.y,
                           (int)render.destRect.w, (int)render.destRect.h};

            SDL_SetTextureColorMod(render.texture, render.tint.r, render.tint.g, render.tint.b);
            SDL_SetTextureAlphaMod(render.texture, render.tint.a);
            SDL_RenderCopyEx(renderer, render.texture, &src, &dst,
                trans.rotation, nullptr, SDL_FLIP_NONE);
        }
    }
};

// Physics/Collision system
class PhysicsSystem : public System {
public:
    void update(float dt) override {
        auto entities = EntityManager::instance().getEntitiesWithComponent<PhysicsComponent>();

        for (size_t i = 0; i < entities.size(); i++) {
            for (size_t j = i + 1; j < entities.size(); j++) {
                auto& physA = entities[i]->getComponent<PhysicsComponent>();
                auto& physB = entities[j]->getComponent<PhysicsComponent>();
                auto& transA = entities[i]->getComponent<TransformComponent>();
                auto& transB = entities[j]->getComponent<TransformComponent>();

                Rect colA = {transA.position.x + physA.collider.x,
                            transA.position.y + physA.collider.y,
                            physA.collider.w, physA.collider.h};
                Rect colB = {transB.position.x + physB.collider.x,
                            transB.position.y + physB.collider.y,
                            physB.collider.w, physB.collider.h};

                if (colA.intersects(colB)) {
                    onCollision(entities[i], entities[j]);
                }
            }
        }
    }

    void render(SDL_Renderer* renderer) override {
        // Debug rendering of colliders
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 100);
        auto entities = EntityManager::instance().getEntitiesWithComponent<PhysicsComponent>();
        for (auto* e : entities) {
            auto& phys = e->getComponent<PhysicsComponent>();
            auto& trans = e->getComponent<TransformComponent>();
            SDL_Rect r = {(int)(trans.position.x + phys.collider.x),
                         (int)(trans.position.y + phys.collider.y),
                         (int)phys.collider.w, (int)phys.collider.h};
            SDL_RenderDrawRect(renderer, &r);
        }
    }

    virtual void onCollision(Entity* a, Entity* b) {
        // Override for custom collision handling
    }
};

} // namespace echo
