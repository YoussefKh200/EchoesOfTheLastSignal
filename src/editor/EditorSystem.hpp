#pragma once

#include "LevelEditor.hpp"
#include "../ecs/System.hpp"

namespace echo {

class EditorSystem : public System {
public:
    void update(float dt) override {
        LevelEditor::instance().update(dt);
    }

    void render(SDL_Renderer* renderer) override {
        LevelEditor::instance().render(renderer);
    }
};

} // namespace echo
