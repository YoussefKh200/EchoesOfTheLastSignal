#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <functional>
#include <cmath>
#include <algorithm>

namespace echo {

// Basic type aliases
using uint = unsigned int;
using byte = unsigned char;

// 2D Vector for positions, velocities, etc.
struct Vec2 {
    float x = 0, y = 0;
    Vec2() = default;
    Vec2(float x, float y) : x(x), y(y) {}
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    Vec2 operator/(float s) const { return s != 0 ? Vec2{x / s, y / s} : Vec2{}; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    float length() const { return std::sqrt(x*x + y*y); }
    Vec2 normalized() const { float l = length(); return l > 0 ? *this * (1/l) : Vec2{}; }
};

// Rectangle for collision and rendering
struct Rect {
    float x = 0, y = 0, w = 0, h = 0;
    Rect() = default;
    Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}
    bool intersects(const Rect& o) const {
        return x < o.x + o.w && x + w > o.x && y < o.y + o.h && y + h > o.y;
    }
    bool contains(float px, float py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

// Color with alpha
struct Color {
    byte r, g, b, a;
    Color(byte r=255, byte g=255, byte b=255, byte a=255) : r(r), g(g), b(b), a(a) {}
};

// Unique ID generator
inline uint nextId() {
    static uint id = 1;
    return id++;
}

} // namespace echo
