#pragma once

#include <vector>
#include <cmath>

namespace echo {

class PerlinNoise {
public:
    PerlinNoise(unsigned int seed = 12345) {
        for (int i = 0; i < 256; i++) p[i] = i;
        // Shuffle using seed
        for (int i = 255; i > 0; i--) {
            int j = seed % (i + 1);
            std::swap(p[i], p[j]);
            p[i + 256] = p[i];
        }
    }

    float noise(float x, float y) const {
        int X = (int)floor(x) & 255;
        int Y = (int)floor(y) & 255;
        x -= floor(x);
        y -= floor(y);
        float u = fade(x);
        float v = fade(y);
        int A = p[X] + Y, B = p[X + 1] + Y;
        return lerp(v, lerp(u, grad(p[A], x, y), grad(p[B], x - 1, y)),
                       lerp(u, grad(p[A + 1], x, y - 1), grad(p[B + 1], x - 1, y - 1)));
    }

    // Octaved noise for more natural terrain
    float octaveNoise(float x, float y, int octaves, float persistence) const {
        float total = 0, frequency = 1, amplitude = 1, maxValue = 0;
        for (int i = 0; i < octaves; i++) {
            total += noise(x * frequency, y * frequency) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            frequency *= 2;
        }
        return total / maxValue;
    }

private:
    int p[512];

    static float fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }
    static float lerp(float t, float a, float b) { return a + t * (b - a); }
    static float grad(int hash, float x, float y) {
        int h = hash & 3;
        return ((h & 1) == 0 ? x : y) * ((h & 2) == 0 ? 1 : -1);
    }
};

} // namespace echo
