#pragma once

#include "../core/Game.hpp"
#include "../ecs/EntityManager.hpp"
#include "../ecs/System.hpp"
#include "../world/LevelGenerator.hpp"
#include "../render/Camera.hpp"
#include "../render/Renderer.hpp"
#include "../ai/EnemyAI.hpp"
#include "Player.hpp"
#include "../editor/LevelEditor.hpp"
#include "../core/EventSystem.hpp"

namespace echo {

class GameStateImpl : public GameState {
public:
    void enter() override {
        auto& em = EntityManager::instance();

        // Create player
        playerEntity = &em.createEntity();
        PlayerSystem::createPlayer(*playerEntity);
        playerEntity->getComponent<TransformComponent>().position = {400, 300};
        EnemyAI::setPlayerEntity(playerEntity);

        // Generate level
        LevelGenerator gen(12345);
        levelData = gen.generateRooms(50, 30, 8, 15);

        // Set player spawn
        playerEntity->getComponent<TransformComponent>().position = {
            levelData.playerSpawn.first * 32.0f,
            levelData.playerSpawn.second * 32.0f
        };

        // Create enemies
        for (auto& [x, y] : levelData.enemySpawns) {
            Entity& enemy = em.createEntity();
            enemy.addComponent<TransformComponent>(TransformComponent(Vec2{x * 32.0f, y * 32.0f}, Vec2{1, 1}, 0));
            enemy.addComponent<RenderComponent>();
            enemy.addComponent<PhysicsComponent>();
            enemy.addComponent<HealthComponent>(30, 30);
            enemy.addComponent<AIComponent>();
            enemy.getComponent<AIComponent>().behaviorTree =
                new BehaviorTree(EnemyAI::createPatrolChaseAttack());
        }

        systems.push_back(std::make_unique<MovementSystem>());
        systems.push_back(std::make_unique<PhysicsSystem>());
        systems.push_back(std::make_unique<RenderSystem>());

        camera.position = {400, 300};
    }

    void exit() override {
        systems.clear();
    }

    void update(float dt) override {
        InputHandler::instance().update();

        // Update player
        if (playerEntity) {
            PlayerSystem::update(*playerEntity, dt);

            // Camera follow
            auto& trans = playerEntity->getComponent<TransformComponent>();
            camera.follow(trans.position, dt, 8.0f);
        }

        // Update AI
        auto enemies = EntityManager::instance().getEntitiesWithComponent<AIComponent>();
        for (auto* e : enemies) {
            auto& ai = e->getComponent<AIComponent>();
            ai.updateTimer += dt;
            if (ai.updateTimer >= ai.updateInterval) {
                ai.updateTimer = 0;
                BehaviorTree* tree = (BehaviorTree*)ai.behaviorTree;
                if (tree) tree->update(e, dt);
            }
        }

        // Update systems
        for (auto& sys : systems) {
            sys->update(dt);
        }

        EntityManager::instance().update();
    }

    void render(SDL_Renderer* renderer) override {
        Renderer::instance().setCamera(camera);

        // Render level tiles
        for (int y = 0; y < levelData.height; y++) {
            for (int x = 0; x < levelData.width; x++) {
                Tile& tile = levelData.getTile(x, y);
                if (tile.type == TileType::Empty) continue;

                Color c;
                switch (tile.type) {
                    case TileType::Floor: c = {40, 40, 50}; break;
                    case TileType::Wall: c = {80, 80, 90}; break;
                    case TileType::Hazard: c = {150, 50, 50}; break;
                    default: c = {100, 100, 100};
                }

                Rect r{x * 32.0f, y * 32.0f, 32, 32};
                Renderer::instance().drawRect(r, c, true);
            }
        }

        // Render entities
        for (auto& sys : systems) {
            sys->render(renderer);
        }

        // Render signal vision overlay
        if (PlayerSystem::isSignalVisionActive()) {
            renderSignalVision(renderer);
        }

        // Render HUD
        renderHUD(renderer);
    }

    void handleEvent(const SDL_Event& e) override {
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
            Game::instance().quit();
        }

        // Toggle editor with Tab
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_TAB) {
            LevelEditor::instance().setActive(!LevelEditor::instance().isActive());
        }
    }

private:
    std::vector<std::unique_ptr<System>> systems;
    Entity* playerEntity = nullptr;
    LevelData levelData;
    Camera camera;

    void renderSignalVision(SDL_Renderer* renderer) {
        // Draw signal waves from player
        if (!playerEntity) return;
        auto& trans = playerEntity->getComponent<TransformComponent>();

        for (int i = 0; i < 3; i++) {
            float radius = 50 + i * 30 - signalPhase * 30;
            if (radius < 0) continue;
            Renderer::instance().drawCircle(
                trans.position + Vec2{0, 0},
                radius,
                {0, 200, 255, 80},
                false
            );
        }
        signalPhase += 0.05f;
        if (signalPhase > 3) signalPhase = 0;
    }

    void renderHUD(SDL_Renderer* renderer) {
        if (!playerEntity) return;
        auto& health = playerEntity->getComponent<HealthComponent>();

        // Health bar
        Rect barBg{10, 10, 200, 20};
        Rect barFg{10, 10, 200.0f * health.current / health.max, 20};

        Renderer::instance().drawRect(barBg, {50, 50, 50, 200}, true);
        Renderer::instance().drawRect(barFg, health.current > 30 ? Color{50, 200, 50} : Color{200, 50, 50}, true);

        // FPS counter
        // (Simplified - would need font for text)
    }

    float signalPhase = 0;
};

} // namespace echo
