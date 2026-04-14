#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <string>

namespace echo {

class TextureManager {
public:
    static TextureManager& instance() {
        static TextureManager inst;
        return inst;
    }

    SDL_Texture* load(const std::string& path) {
        auto it = textures.find(path);
        if (it != textures.end()) return it->second;

        SDL_Surface* surface = IMG_Load(path.c_str());
        if (!surface) {
            LOG_WARN("Failed to load texture: " + path);
            return nullptr;
        }

        SDL_Texture* tex = SDL_CreateTextureFromSurface(
            Game::instance().getRenderer(), surface);
        SDL_FreeSurface(surface);

        if (!tex) {
            LOG_WARN("Failed to create texture: " + path);
            return nullptr;
        }

        textures[path] = tex;
        return tex;
    }

    void unload(const std::string& path) {
        auto it = textures.find(path);
        if (it != textures.end()) {
            SDL_DestroyTexture(it->second);
            textures.erase(it);
        }
    }

    void clear() {
        for (auto& [path, tex] : textures) {
            SDL_DestroyTexture(tex);
        }
        textures.clear();
    }

private:
    TextureManager() = default;
    std::unordered_map<std::string, SDL_Texture*> textures;
};

} // namespace echo
