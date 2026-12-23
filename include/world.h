#pragma once

#include "collision.h"

#include <utility>

class World {
public:
    Vec2 gravity = {0, 600};
    std::vector<Body> bodies;
    std::vector<Collision> collisions;

    int inc = 0;

    void addStaticBody(Shape shape, Vec2 pos, float rotation = 0.0f) {
        Body body{};
        body.id = inc++;
        body.shape = std::move(shape);
        body.pos = pos;
        body.rotation = rotation;
        body.inverseMass = 0;
        bodies.push_back(std::move(body));
    }

    void clearDynamicBodies() {
        collisions.clear();
        std::erase_if(bodies, [](const Body& body) { return !body.isStatic(); });
    }

    void step(float dt) {
        integrate(dt);
        detectCollisions();
        solveCollisions();
        correctPositions();
    }

    void detectCollisions() {
        collisions.clear();

        for (size_t i = 0; i < bodies.size(); ++i) {
            for (size_t j = i + 1; j < bodies.size(); ++j) {
                Body& a = bodies[i];
                Body& b = bodies[j];

                if (a.isStatic() && b.isStatic()) continue;

                Contact contact{};

                if (detectCollision(a, b, contact)) {
                    collisions.push_back({
                        &a, &b, contact
                    });
                }
            }
        }
    }

    void integrate(float dt) {
        for (Body& body : bodies) {
            if (body.isStatic())
                continue;

            Vec2 acceleration =
                gravity + body.force * body.inverseMass;

            // Semi-implicit Euler 
            // Linear Integration
            body.vel = body.vel + acceleration * dt;
            body.pos = body.pos + body.vel * dt;

            // Angular Integration
            body.angularVel += body.torque * body.inverseInertia * dt;
            body.rotation += body.angularVel * dt;

            body.force = {};
            body.torque = 0;
        }
    }

    void solveCollisions() {
        constexpr int iterations = 16;

        for (int i = 0; i < iterations; ++i) {
            for (Collision& collision : collisions) {
                resolveCollision(collision);
            }
        }
    }

    void correctPositions() {
        for (Collision& collision : collisions) {
            correctPenetration(collision);
        }
    }
};
