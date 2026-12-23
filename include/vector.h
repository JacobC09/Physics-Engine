#pragma once

#include <cmath>

#include "raylib.h"

struct Vector2;

struct Vec2 {
    float x = 0;
    float y = 0;

    Vec2() = default;
    Vec2(float x, float y) : x{x}, y{y} {}
    Vec2(const Vector2& v) : x{v.x}, y{v.y} {}
    
    operator Vector2() const { 
        return {x, y};
    }

    Vec2 operator+(Vec2 v) const {
        return {x + v.x, y + v.y};
    }

    Vec2 operator-(Vec2 v) const {
        return {x - v.x, y - v.y};
    }

    Vec2 operator*(float s) const {
        return {x * s, y * s};
    }

    Vec2 operator/(float s) const {
        return {x / s, y / s};
    }

    float dot(Vec2 b) const {
        return x * b.x + y * b.y;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }

    float length() const {
        return std::sqrt(lengthSquared());
    }

    Vec2 normalized() const {
        float len = length();
        return len > 0 ? *this / len : Vec2{};
    }

    Vec2 tangent() const {
        return {-y, x};
    }
};

inline float cross(Vec2 a, Vec2 b) {
    return a.x * b.y - a.y * b.x;
}

inline Vec2 cross(float s, Vec2 v) {
    return {-s * v.y, s * v.x};
}

inline Vec2 rotate(Vec2 v, float angle) {
    float c = std::cos(angle);
    float s = std::sin(angle);

    return {
        v.x * c - v.y * s,
        v.x * s + v.y * c
    };
}
