#pragma once

#include "../ecs/Component.hpp"
#include "../input/InputHandler.hpp"
#include "../ai/EnemyAI.hpp"

namespace echo {

class PlayerSystem {
public:
    static void createPlayer(Entity& entity) {
        entity.addComponent<TransformComponent>();
        entity.addComponent<RenderComponent>();
        entity.addComponent<PhysicsComponent>();
        entity.addComponent<HealthComponent>(100, 100);
        entity.addComponent<InputComponent>();
        entity.addComponent<TagComponent>(TagComponent{"Player"});
    }

    static void update(Entity& entity, float dt) {
        auto& input = InputHandler::instance();
        auto& trans = entity.getComponent<TransformComponent>();
        auto& phys = entity.getComponent<PhysicsComponent>();

        if (!entity.getComponent<InputComponent>().active) return;

        Vec2 move{0, 0};
        if (input.isKeyDown(SDL_SCANCODE_W) || input.isKeyDown(SDL_SCANCODE_UP)) move.y -= 1;
        if (input.isKeyDown(SDL_SCANCODE_S) || input.isKeyDown(SDL_SCANCODE_DOWN)) move.y += 1;
        if (input.isKeyDown(SDL_SCANCODE_A) || input.isKeyDown(SDL_SCANCODE_LEFT)) move.x -= 1;
        if (input.isKeyDown(SDL_SCANCODE_D) || input.isKeyDown(SDL_SCANCODE_RIGHT)) move.x += 1;

        if (move.length() > 0) move = move.normalized();

        // Sprint with shift
        float speed = input.isKeyDown(SDL_SCANCODE_LSHIFT) ? 300.0f : 180.0f;
        trans.velocity = move * speed;

        // Signal vision toggle with F
        if (input.isKeyPressed(SDL_SCANCODE_F)) {
            signalVisionActive = !signalVisionActive;
        }
    }

    static bool isSignalVisionActive() { return signalVisionActive; }

    static void setSignalVisionActive(bool active) { signalVisionActive = active; }

private:
    static bool signalVisionActive;
};

bool PlayerSystem::signalVisionActive = false;

} // namespace echo
