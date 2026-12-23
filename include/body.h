#pragma once

#include "vector.h"

#include <variant>
#include <vector>

// Shapes

struct Circle {
    float radius;
};


struct Box {
    Vec2 halfExtents;
};

struct Polygon {
    std::vector<Vec2> vertices;
};

using Shape = std::variant<Circle, Box, Polygon>;

struct Body {
    Shape shape;
    unsigned int id = 0;

    Vec2 pos{};
    Vec2 vel{};
    Vec2 force{};

    float rotation = 0;
    float angularVel = 0;
    float torque = 0;

    float inverseMass = 1;
    float inverseInertia = 0;

    float restitution = 0.5f;
    float friction = 0.3f;

    void applyForce(Vec2 f, Vec2 point) {
        if (isStatic()) return;

        force = force + f;
        Vec2 r = point - pos;
        torque += cross(r, force);
    }

    void applyImpulse(Vec2 impulse, Vec2 point) {
        if (isStatic()) return;

        Vec2 r = point - pos;
        vel = vel + impulse * inverseMass;
        angularVel += cross(r, impulse) * inverseInertia;
    }

    bool isStatic() const {
        return inverseMass == 0.0f;
    }

    Vec2 toWorld(Vec2 local) const {
        return rotate(local, rotation) + pos;
    }

};

float computeInertia(const Shape& shape, float mass);
Vec2 getPointVelocity(const Body& body, Vec2 point);
