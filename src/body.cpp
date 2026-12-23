#include "body.h"

float computeInertia(const Circle& shape, float mass) {
    return 0.5f * mass * shape.radius * shape.radius;
}

float computeInertia(const Box& shape, float mass) {
    float w = shape.halfExtents.x * 2;
    float h = shape.halfExtents.y * 2;

    return mass * (w * w + h * h) / 12.0f;
}

float computeInertia(const Polygon& shape, float mass) {
    const auto& vertices = shape.vertices;

    float numerator = 0;
    float denominator = 0;

    for (size_t i = 0; i < vertices.size(); ++i) {
        Vec2 a = vertices[i];
        Vec2 b = vertices[(i + 1) % vertices.size()];

        float area = cross(a, b);

        numerator += area * (a.dot(a) + a.dot(b) + b.dot(b));
        denominator += area;
    }

    if (std::abs(denominator) < 0.000001f)
        return 0.0f;

    return mass * numerator / (6.0f * denominator);
}

float computeInertia(const Shape& shape, float mass) {
    return std::visit([&](const auto& s) {
        return computeInertia(s, mass);
    }, shape);
}

Vec2 getPointVelocity(const Body& body, Vec2 point) {
    if (body.isStatic()) return {};

    Vec2 r = point - body.pos;

    return body.vel + cross(body.angularVel, r);
}
