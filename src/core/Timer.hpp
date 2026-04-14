#pragma once

#include <chrono>

namespace echo {

class Timer {
public:
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
        paused = false;
    }

    void pause() {
        if (!paused) {
            pauseTime = std::chrono::high_resolution_clock::now();
            paused = true;
        }
    }

    void resume() {
        if (paused) {
            startTime += std::chrono::high_resolution_clock::now() - pauseTime;
            paused = false;
        }
    }

    // Returns delta time in seconds
    float tick() {
        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float>(now - startTime).count();
        startTime = now;
        return dt;
    }

    // FPS calculation
    void updateFps() {
        frameCount++;
        auto now = std::chrono::high_resolution_clock::now();
        if (std::chrono::duration<float>(now - fpsTime).count() >= 1.0f) {
            fps = frameCount;
            frameCount = 0;
            fpsTime = now;
        }
    }

    int getFps() const { return fps; }

private:
    std::chrono::high_resolution_clock::time_point startTime{};
    std::chrono::high_resolution_clock::time_point pauseTime{};
    std::chrono::high_resolution_clock::time_point fpsTime{};
    bool paused = false;
    int frameCount = 0;
    int fps = 0;
};

} // namespace echo
