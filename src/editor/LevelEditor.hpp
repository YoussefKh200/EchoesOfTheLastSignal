#pragma once

#include "../world/LevelGenerator.hpp"
#include "../input/InputHandler.hpp"
#include "../render/Renderer.hpp"
#include "../core/EventSystem.hpp"
#include <string>
#include <fstream>

namespace echo {

class LevelEditor {
public:
    static LevelEditor& instance() {
        static LevelEditor inst;
        return inst;
    }

    void setActive(bool active) {
        this->active = active;
        EventSystem::instance().emitTyped<bool>(EventType::EditorModeToggled, active);
    }

    bool isActive() const { return active; }

    void setLevel(LevelData* level) { currentLevel = level; }

    void update(float dt) {
        if (!active || !currentLevel) return;

        auto& input = InputHandler::instance();

        // Toggle editor with E key
        if (input.isKeyPressed(SDL_SCANCODE_E)) {
            setActive(false);
            return;
        }

        // Mouse interaction
        int mx = input.getMouseX();
        int my = input.getMouseY();
        Vec2 worldPos = Renderer::instance().getCamera().screenToWorld({(float)mx, (float)my});
        int tileX = (int)(worldPos.x / currentLevel->tileSize);
        int tileY = (int)(worldPos.y / currentLevel->tileSize);

        if (tileX >= 0 && tileX < currentLevel->width &&
            tileY >= 0 && tileY < currentLevel->height) {

            hoveredTile = {tileX, tileY};

            // Left click - place tile
            if (input.isMouseButtonPressed(1)) {
                currentLevel->getTile(tileX, tileY).type = selectedTileType;
            }

            // Right click - pick tile type
            if (input.isMouseButtonPressed(2)) {
                selectedTileType = currentLevel->getTile(tileX, tileY).type;
            }

            // Scroll - change tile type
            if (input.isKeyPressed(SDL_SCANCODE_1)) selectedTileType = TileType::Floor;
            if (input.isKeyPressed(SDL_SCANCODE_2)) selectedTileType = TileType::Wall;
            if (input.isKeyPressed(SDL_SCANCODE_3)) selectedTileType = TileType::Hazard;
            if (input.isKeyPressed(SDL_SCANCODE_4)) selectedTileType = TileType::Empty;
        }

        // Save/Load
        if (input.isKeyPressed(SDL_SCANCODE_S) && input.isKeyDown(SDL_SCANCODE_LCTRL)) {
            saveLevel("saved_level.json");
        }
        if (input.isKeyPressed(SDL_SCANCODE_O) && input.isKeyDown(SDL_SCANCODE_LCTRL)) {
            loadLevel("saved_level.json");
        }
    }

    void render(SDL_Renderer* renderer) {
        if (!active || !currentLevel) return;

        // Draw grid
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        for (int x = 0; x <= currentLevel->width; x++) {
            Vec2 start = Renderer::instance().getCamera().worldToScreen({x * 32.0f, 0});
            Vec2 end = Renderer::instance().getCamera().worldToScreen({x * 32.0f, currentLevel->height * 32.0f});
            Renderer::instance().drawLine(start, end, {50, 50, 50, 255});
        }
        for (int y = 0; y <= currentLevel->height; y++) {
            Vec2 start = Renderer::instance().getCamera().worldToScreen({0, y * 32.0f});
            Vec2 end = Renderer::instance().getCamera().worldToScreen({currentLevel->width * 32.0f, y * 32.0f});
            Renderer::instance().drawLine(start, end, {50, 50, 50, 255});
        }

        // Highlight hovered tile
        if (hoveredTile.first >= 0) {
            Rect highlight = {
                hoveredTile.first * 32.0f,
                hoveredTile.second * 32.0f,
                32, 32
            };
            Renderer::instance().drawRect(highlight, {255, 255, 0, 100}, false);
        }

        // Draw tile palette info
        // (Would need font system - simplified for now)
    }

    bool saveLevel(const std::string& path) {
        if (!currentLevel) return false;

        std::ofstream f(path);
        if (!f.is_open()) return false;

        f << "{\n";
        f << "  \"width\": " << currentLevel->width << ",\n";
        f << "  \"height\": " << currentLevel->height << ",\n";
        f << "  \"tiles\": [\n";

        for (int y = 0; y < currentLevel->height; y++) {
            for (int x = 0; x < currentLevel->width; x++) {
                f << (int)currentLevel->getTile(x, y).type;
                if (x < currentLevel->width - 1 || y < currentLevel->height - 1) f << ",";
            }
            f << "\n";
        }

        f << "  ]\n}\n";
        f.close();

        LOG_INFO("Level saved to " + path);
        return true;
    }

    bool loadLevel(const std::string& path) {
        std::ifstream f(path);
        if (!f.is_open()) return false;

        // Simple JSON parsing (for production, use a proper library)
        std::string line;
        int w = 0, h = 0;
        std::vector<int> tiles;

        while (std::getline(f, line)) {
            if (line.find("\"width\"") != std::string::npos) {
                sscanf(line.c_str(), "  \"width\": %d", &w);
            } else if (line.find("\"height\"") != std::string::npos) {
                sscanf(line.c_str(), "  \"height\": %d", &h);
            } else {
                // Parse tile values
                std::stringstream ss(line);
                std::string token;
                while (std::getline(ss, token, ',')) {
                    try {
                        tiles.push_back(std::stoi(token));
                    } catch (...) {}
                }
            }
        }

        if (w > 0 && h > 0 && !tiles.empty()) {
            currentLevel->width = w;
            currentLevel->height = h;
            currentLevel->tiles.resize(w * h);
            for (int i = 0; i < (int)tiles.size(); i++) {
                currentLevel->tiles[i].type = (TileType)tiles[i];
            }
            LOG_INFO("Level loaded from " + path);
            return true;
        }

        return false;
    }

    TileType getSelectedTileType() const { return selectedTileType; }
    void setSelectedTileType(TileType type) { selectedTileType = type; }

private:
    LevelEditor() = default;
    bool active = false;
    LevelData* currentLevel = nullptr;
    std::pair<int, int> hoveredTile = {-1, -1};
    TileType selectedTileType = TileType::Floor;
};

} // namespace echo
