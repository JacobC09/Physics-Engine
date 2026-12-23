#pragma once
#include <vector.h>

struct Body;
class World;

struct Cam {
    Vec2 pos{};
    float zoom = 1.0f;

    Vec2 toScreen(Vec2 worldPos) const {
        return (worldPos - pos) * zoom;
    }

    Vec2 toWorld(Vec2 screenPos) const {
        return screenPos / zoom + pos;
    }
};

void drawBody(const Body& body, const Cam& cam);
void drawInspector(const World& world, bool& playing);
void drawGridLines(const Cam& cam);
