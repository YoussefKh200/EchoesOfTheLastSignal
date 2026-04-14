#include "Game.hpp"
#include <iostream>

namespace echo {

Game::Game() = default;

Game::~Game() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Game::init(int w, int h) {
    width = w; height = h;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        LOG_ERROR(std::string("SDL init failed: ") + SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow("Echoes of the Last Signal",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width, height, SDL_WINDOW_SHOWN);

    if (!window) {
        LOG_ERROR(std::string("Window creation failed: ") + SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!renderer) {
        LOG_ERROR(std::string("Renderer creation failed: ") + SDL_GetError());
        return false;
    }

    LOG_INFO("Game initialized successfully");
    return true;
}

void Game::run() {
    running = true;
    timer.start();

    if (currentState) currentState->enter();

    while (running) {
        float dt = timer.tick();
        timer.updateFps();

        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            if (currentState) currentState->handleEvent(e);
        }

        if (currentState) {
            currentState->update(dt);
            SDL_SetRenderDrawColor(renderer, 10, 10, 20, 255);
            SDL_RenderClear(renderer);
            currentState->render(renderer);
            SDL_RenderPresent(renderer);
        }
    }
}

void Game::quit() {
    running = false;
}

void Game::changeState(std::unique_ptr<GameState> newState) {
    if (currentState) currentState->exit();
    currentState = std::move(newState);
    if (currentState) currentState->enter();
}

} // namespace echo
