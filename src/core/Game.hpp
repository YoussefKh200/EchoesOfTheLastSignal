#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include "Types.hpp"
#include "Timer.hpp"
#include "Logger.hpp"

namespace echo {

class GameState {
public:
    virtual ~GameState() = default;
    virtual void enter() = 0;
    virtual void exit() = 0;
    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;
    virtual void handleEvent(const SDL_Event& e) = 0;
};

class Game {
public:
    static Game& instance() {
        static Game inst;
        return inst;
    }

    Game();
    ~Game();

    bool init(int width = 1280, int height = 720);
    void run();
    void quit();

    SDL_Renderer* getRenderer() const { return renderer; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    Timer& getTimer() { return timer; }

    void changeState(std::unique_ptr<GameState> newState);

private:
    bool running = false;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int width = 1280, height = 720;
    Timer timer;
    std::unique_ptr<GameState> currentState;
};

} // namespace echo
