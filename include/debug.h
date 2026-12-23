#pragma once

#include "vector.h"
#include <iostream>

namespace debug {
    // A unique label identifies a slider for the lifetime of the program.
    const float& slider(const char* label, float initial, float minimum, float maximum);
    const int& slider(const char* label, int initial, int minimum, int maximum);
    void drawSliders();
}

namespace detail {
    inline void write(const Vec2& v) {
        std::cout << '(' << v.x << ", " << v.y << ')';
    }

    inline void write(const Vector2& v) {
        write(Vec2{v.x, v.y});
    }

    template<class T>
    void write(const T& value) {
        std::cout << value;
    }
}

template<class First, class... Rest>
void print(const First& first, const Rest&... rest) {
    detail::write(first);
    ((std::cout << ' ', detail::write(rest)), ...);
    std::cout << '\n';
}
