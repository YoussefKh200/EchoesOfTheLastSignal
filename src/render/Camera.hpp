#pragma once

#include "../core/Types.hpp"

namespace echo {

class Camera {
public:
    Vec2 position{};
    float zoom = 1.0f;
    float shakeIntensity = 0;

    void follow(const Vec2& target, float dt, float smoothness = 5.0f) {
        Vec2 desired = target - Vec2(640, 360); // Center on 1280x720
        position += (desired - position) * smoothness * dt;
    }

    Vec2 worldToScreen(const Vec2& world) const {
        return (world - position) * zoom;
    }

    Vec2 screenToWorld(const Vec2& screen) const {
        return screen / zoom + position;
    }

    Rect getViewport() const {
        return {position.x, position.y, 1280 / zoom, 720 / zoom};
    }

    void addShake(float intensity) {
        shakeIntensity = intensity;
    }

    Vec2 applyShake() {
        if (shakeIntensity <= 0) return {};
        float x = (rand() % 100 - 50) / 100.0f * shakeIntensity;
        float y = (rand() % 100 - 50) / 100.0f * shakeIntensity;
        shakeIntensity = std::max(0.0f, shakeIntensity - 1.0f);
        return {x, y};
    }
};

} // namespace echo
