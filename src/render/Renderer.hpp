#pragma once

#include <SDL2/SDL.h>
#include "../core/Types.hpp"
#include "Camera.hpp"

namespace echo {

class Renderer {
public:
    static Renderer& instance() {
        static Renderer inst;
        return inst;
    }

    void setCamera(const Camera& cam) { camera = cam; }
    const Camera& getCamera() const { return camera; }

    void drawRect(const Rect& rect, const Color& color, bool filled = true) {
        SDL_Renderer* ren = SDL_GetRenderer(SDL_GetWindowFromID(1));
        SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, color.a);

        SDL_Rect r = {(int)rect.x, (int)rect.y, (int)rect.w, (int)rect.h};
        if (filled) SDL_RenderFillRect(ren, &r);
        else SDL_RenderDrawRect(ren, &r);
    }

    void drawTexture(SDL_Texture* tex, const Rect& src, const Rect& dst,
                     float rotation = 0, SDL_RendererFlip flip = SDL_FLIP_NONE) {
        SDL_Renderer* ren = SDL_GetRenderer(SDL_GetWindowFromID(1));
        SDL_Rect s = {(int)src.x, (int)src.y, (int)src.w, (int)src.h};
        SDL_Rect d = {(int)dst.x, (int)dst.y, (int)dst.w, (int)dst.h};
        SDL_RenderCopyEx(ren, tex, &s, &d, rotation, nullptr, flip);
    }

    void drawLine(const Vec2& a, const Vec2& b, const Color& color) {
        SDL_Renderer* ren = SDL_GetRenderer(SDL_GetWindowFromID(1));
        SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, color.a);
        SDL_RenderDrawLine(ren, (int)a.x, (int)a.y, (int)b.x, (int)b.y);
    }

    void drawCircle(const Vec2& center, float radius, const Color& color, bool filled = true) {
        SDL_Renderer* ren = SDL_GetRenderer(SDL_GetWindowFromID(1));
        SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, color.a);

        if (filled) {
            for (float y = -radius; y <= radius; y += 1) {
                float w = std::sqrt(radius*radius - y*y);
                SDL_RenderDrawLine(ren,
                    (int)(center.x - w), (int)(center.y + y),
                    (int)(center.x + w), (int)(center.y + y));
            }
        } else {
            int x = 0, y = (int)radius;
            int d = 3 - 2 * (int)radius;
            while (y >= x) {
                SDL_RenderDrawPoint(ren, center.x + x, center.y - y);
                SDL_RenderDrawPoint(ren, center.x - x, center.y - y);
                SDL_RenderDrawPoint(ren, center.x + x, center.y + y);
                SDL_RenderDrawPoint(ren, center.x - x, center.y + y);
                SDL_RenderDrawPoint(ren, center.x + y, center.y - x);
                SDL_RenderDrawPoint(ren, center.x - y, center.y - x);
                SDL_RenderDrawPoint(ren, center.x + y, center.y + x);
                SDL_RenderDrawPoint(ren, center.x - y, center.y + x);
                x++;
                if (d > 0) { y--; d = d + 4*(x-y) + 10; }
                else d = d + 4*x + 6;
            }
        }
    }

private:
    Renderer() = default;
    Camera camera;
};

} // namespace echo
