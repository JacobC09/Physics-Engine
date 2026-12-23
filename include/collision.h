#pragma once

#include "body.h"

struct Contact {
    Vec2 normal;
    float penetration;
    Vec2 points[2]{};
    int pointCount = 0;

    // Impulse accumlators
    float normalImpulse[2]{};
    float tangentImpulse[2]{};
    float bounceVelocity[2]{};
};

struct Collision {
    Body* a;
    Body* b;
    Contact contact;
};

bool detectCollision(const Body& a, const Body& b, Contact& contact);
void resolveCollision(Collision& collision);
void correctPenetration(Collision& collision);
