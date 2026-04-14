#pragma once

#include <SDL2/SDL.h>
#include "../core/Types.hpp"
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <algorithm>

namespace echo {

class Component {
public:
    virtual ~Component() = default;
    uint entityId = 0;
};

// Transform component - position, rotation, scale
struct TransformComponent : Component {
    Vec2 position{};
    Vec2 scale{1, 1};
    float rotation = 0;
    Vec2 velocity{};
    Vec2 acceleration{};

    TransformComponent(const Vec2& pos, const Vec2& scl, float rot)
        : position(pos), scale(scl), rotation(rot) {}
    TransformComponent() = default;
};

// Renderable component
struct RenderComponent : Component {
    SDL_Texture* texture = nullptr;
    Rect srcRect{}, destRect{};
    Color tint{255, 255, 255, 255};
    int layer = 0; // For z-ordering
    bool visible = true;
};

// Physics component
struct PhysicsComponent : Component {
    Rect collider{};
    Vec2 velocity{};
    Vec2 acceleration{};
    float mass = 1.0f;
    bool isKinematic = false;
    bool isTrigger = false;
};

// Health component
struct HealthComponent : Component {
    int current = 100;
    int max = 100;
    float regenRate = 0; // per second
    bool isDead = false;

    HealthComponent(int c, int m) : current(c), max(m) {}
    HealthComponent() = default;

    void takeDamage(int amount) {
        current -= amount;
        if (current <= 0) { current = 0; isDead = true; }
    }
    void heal(int amount) {
        current = std::min(current + amount, max);
    }
};

// Input component
struct InputComponent : Component {
    bool active = true;
};

// Tag component for identification
struct TagComponent : Component {
    std::string tag;
    TagComponent(const std::string& t) : tag(t) {}
    TagComponent() = default;
};

// Script component for Lua
struct ScriptComponent : Component {
    std::string scriptName;
    void* scriptData = nullptr;
};

// AI component for behavior trees
struct AIComponent : Component {
    void* behaviorTree = nullptr;
    void* scriptData = nullptr;
    float updateTimer = 0;
    float updateInterval = 0.1f; // Update 10 times per second
};

} // namespace echo
