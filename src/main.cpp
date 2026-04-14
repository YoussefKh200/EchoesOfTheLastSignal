#include "core/Game.hpp"
#include "core/Logger.hpp"
#include "game/GameState.hpp"
#include "audio/AudioManager.hpp"
#include "scripting/LuaManager.hpp"
#include "editor/LevelEditor.hpp"

using namespace echo;

int main(int argc, char* argv[]) {
    LOG_INFO("Starting Echoes of the Last Signal...");

    Game& game = Game::instance();

    if (!game.init(1280, 720)) {
        LOG_ERROR("Failed to initialize game");
        return 1;
    }

    // Initialize audio
    AudioManager::instance().init();

    // Initialize Lua scripting
    LuaManager::instance();

    LOG_INFO("All systems initialized");

    // Change to game state
    game.changeState(std::make_unique<GameStateImpl>());

    game.run();

    LOG_INFO("Game shutdown complete");
    return 0;
}
