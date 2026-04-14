#pragma once

#include <SDL2/SDL_mixer.h>
#include <unordered_map>
#include <string>

namespace echo {

class AudioManager {
public:
    static AudioManager& instance() {
        static AudioManager inst;
        return inst;
    }

    bool init() {
        if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
            LOG_ERROR("SDL_mixer init failed: " + std::string(Mix_GetError()));
            return false;
        }
        return true;
    }

    Mix_Music* loadMusic(const std::string& path) {
        auto it = music.find(path);
        if (it != music.end()) return it->second;

        Mix_Music* m = Mix_LoadMUS(path.c_str());
        if (!m) {
            LOG_WARN("Failed to load music: " + path);
            return nullptr;
        }
        music[path] = m;
        return m;
    }

    Mix_Chunk* loadSFX(const std::string& path) {
        auto it = sfx.find(path);
        if (it != sfx.end()) return it->second;

        Mix_Chunk* c = Mix_LoadWAV(path.c_str());
        if (!c) {
            LOG_WARN("Failed to load SFX: " + path);
            return nullptr;
        }
        sfx[path] = c;
        return c;
    }

    void playMusic(const std::string& path, int loops = -1) {
        Mix_Music* m = loadMusic(path);
        if (m) Mix_PlayMusic(m, loops);
    }

    void playSFX(const std::string& path, int loops = 0) {
        Mix_Chunk* c = loadSFX(path);
        if (c) Mix_PlayChannel(-1, c, loops);
    }

    void setMusicVolume(int volume) {
        Mix_VolumeMusic(std::clamp(volume, 0, 128));
    }

    void setSFXVolume(int volume) {
        Mix_Volume(-1, std::clamp(volume, 0, 128));
    }

    void stopMusic() { Mix_HaltMusic(); }
    void stopAllSFX() { Mix_HaltChannel(-1); }
    void pauseMusic() { Mix_PauseMusic(); }
    void resumeMusic() { Mix_ResumeMusic(); }

    ~AudioManager() {
        for (auto& [path, m] : music) Mix_FreeMusic(m);
        for (auto& [path, c] : sfx) Mix_FreeChunk(c);
        Mix_CloseAudio();
    }

private:
    AudioManager() = default;
    std::unordered_map<std::string, Mix_Music*> music;
    std::unordered_map<std::string, Mix_Chunk*> sfx;
};

} // namespace echo
