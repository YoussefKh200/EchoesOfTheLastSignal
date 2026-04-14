#pragma once

#include <SDL2/SDL.h>
#include <unordered_map>

namespace echo {

class InputHandler {
public:
    static InputHandler& instance() {
        static InputHandler inst;
        return inst;
    }

    void update() {
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        for (int i = 0; i < SDL_NUM_SCANCODES; i++) {
            bool wasDown = keysDown[i];
            keysDown[i] = state[i] != 0;
            if (keysDown[i] && !wasDown) keysPressed[i] = true;
            if (!keysDown[i] && wasDown) keysReleased[i] = true;
        }

        int mx, my;
        Uint8 btnState = SDL_GetMouseState(&mx, &my);
        mouseX = mx; mouseY = my;
        for (int i = 0; i < 8; i++) {
            bool wasDown = mouseDown[i];
            mouseDown[i] = btnState & SDL_BUTTON(i+1);
            if (mouseDown[i] && !wasDown) mousePressed[i] = true;
            if (!mouseDown[i] && wasDown) mouseReleased[i] = true;
        }
    }

    bool isKeyDown(SDL_Scancode key) const { return keysDown[key]; }
    bool isKeyPressed(SDL_Scancode key) const { return keysPressed[key]; }
    bool isKeyReleased(SDL_Scancode key) const { return keysReleased[key]; }

    bool isMouseButtonDown(int btn) const { return mouseDown[btn]; }
    bool isMouseButtonPressed(int btn) const { return mousePressed[btn]; }
    bool isMouseButtonReleased(int btn) const { return mouseReleased[btn]; }

    int getMouseX() const { return mouseX; }
    int getMouseY() const { return mouseY; }

    void clear() {
        for (int i = 0; i < SDL_NUM_SCANCODES; i++) keysPressed[i] = false;
        for (int i = 0; i < 8; i++) mousePressed[i] = false;
    }

private:
    InputHandler() = default;
    bool keysDown[SDL_NUM_SCANCODES] = {};
    bool keysPressed[SDL_NUM_SCANCODES] = {};
    bool keysReleased[SDL_NUM_SCANCODES] = {};
    bool mouseDown[8] = {};
    bool mousePressed[8] = {};
    bool mouseReleased[8] = {};
    int mouseX = 0, mouseY = 0;
};

} // namespace echo
