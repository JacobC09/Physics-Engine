#include <algorithm>
#include <limits>
#include <utility>

#include "collision.h"
#include "debug.h"

#define INF std::numeric_limits<float>::infinity()

bool collideAABB(
    Vec2 posA, const Box& a,
    Vec2 posB, const Box& b,
    Contact& contact) {
    Vec2 delta = posB - posA;

    float px = a.halfExtents.x + b.halfExtents.x - std::abs(delta.x);

    if (px <= 0) return false;

    float py = a.halfExtents.y + b.halfExtents.y - std::abs(delta.y);

    if (py <= 0) return false;

    if (px < py) {
        contact.normal = {
            delta.x < 0 ? -1.0f : 1.0f, 0};
        contact.penetration = px;
    } else {
        contact.normal = {
            0, delta.y < 0 ? -1.0f : 1.0f};
        contact.penetration = py;
    }

    return true;
}

bool collideCircle(
    Vec2 posA, const Circle& a,
    Vec2 posB, const Circle& b,
    Contact& contact) {
    Vec2 delta = posB - posA;
    float r = a.radius + b.radius;

    float d2 = delta.lengthSquared();

    if (d2 >= r * r)
        return false;

    float distance = std::sqrt(d2);

    if (distance > 0) {
        contact.normal = delta / distance;
        contact.penetration = r - distance;
        contact.points[0] = posA + contact.normal * a.radius;
        contact.pointCount = 1;
    } else {
        contact.normal = {1, 0};
        contact.penetration = a.radius;
        contact.points[0] = posA;
        contact.pointCount = 1;
    }

    return true;
}

bool collideCircleBox(
    Vec2 circlePos, const Circle& circle,
    Vec2 boxPos, const Box& box,
    Contact& contact) {
    Vec2 min = boxPos - box.halfExtents;
    Vec2 max = boxPos + box.halfExtents;

    Vec2 closest = {
        std::clamp(circlePos.x, min.x, max.x),
        std::clamp(circlePos.y, min.y, max.y)};

    Vec2 delta = closest - circlePos;
    float d2 = delta.lengthSquared();

    if (d2 >= circle.radius * circle.radius)
        return false;

    if (d2 > 0) {
        float distance = std::sqrt(d2);

        contact.normal = delta / distance;
        contact.penetration = circle.radius - distance;
        contact.points[0] = closest;
        contact.pointCount = 1;
    } else {
        float distances[] = {
            circlePos.x - min.x,  // left face
            max.x - circlePos.x,  // right face
            circlePos.y - min.y,  // min-y face
            max.y - circlePos.y   // max-y face
        };

        Vec2 outward[] = {
            {-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        int face = 0;

        for (int i = 1; i < 4; ++i) {
            if (distances[i] < distances[face])
                face = i;
        }

        contact.normal = outward[face] * -1;
        contact.penetration = circle.radius + distances[face];
        contact.points[0] = circlePos + outward[face] * distances[face];
        contact.pointCount = 1;
    }

    return true;
}

/*

Seperating Axis Theorem (SAT)
> Two convex shapes DO NOT overlap if there is at least one axis onto which their projections do not overlap
Pick candidate axes: In 2D, test axes perpendicular (normal) to each edge of both convex polygons

*/

struct Projection {
    float min;
    float max;
};

Projection project(
    const std::vector<Vec2>& vertices,
    Vec2 axis) {
    float min = vertices[0].dot(axis);
    float max = min;

    for (Vec2 vertex : vertices) {
        float p = vertex.dot(axis);

        min = std::min(min, p);
        max = std::max(max, p);
    }

    return {min, max};
}

Projection supportSpan(
    const std::vector<Vec2>& vertices, Vec2 normal, float support, Vec2 tangent) {
    constexpr float tolerance = 0.001f;
    Projection span{INF, -INF};

    for (Vec2 vertex : vertices) {
        if (std::abs(vertex.dot(normal) - support) <= tolerance) {
            float along = vertex.dot(tangent);
            span.min = std::min(span.min, along);
            span.max = std::max(span.max, along);
        }
    }

    return span;
}

bool collidePolygons(
    const std::vector<Vec2>& a,
    const std::vector<Vec2>& b,
    Contact& contact) {
    if (a.size() < 3 || b.size() < 3)
        return false;

    float minDepth = INF;

    Vec2 axisOfMinPenetration;

    auto testAxes = [&](const auto& vertices) {
        for (size_t i = 0; i < vertices.size(); ++i) {
            Vec2 edge = vertices[(i + 1) % vertices.size()] - vertices[i];

            if (edge.lengthSquared() == 0) continue;

            Vec2 axis = Vec2{-edge.y, edge.x}.normalized();

            Projection pa = project(a, axis);
            Projection pb = project(b, axis);

            if (pa.max <= pb.min || pb.max <= pa.min) return false;

            float positiveOverlap = pa.max - pb.min;
            float negativeOverlap = pb.max - pa.min;

            float depth = std::min(positiveOverlap, negativeOverlap);

            if (depth < minDepth) {
                minDepth = depth;

                axisOfMinPenetration = positiveOverlap <= negativeOverlap ? axis : axis * -1;
            }
        }

        return true;
    };

    if (!testAxes(a) || !testAxes(b) || minDepth == INF)
        return false;

    contact.normal = axisOfMinPenetration;
    contact.penetration = minDepth;

    // Find the edge facing the other polygon
    auto findEdge = [](const std::vector<Vec2>& vertices, Vec2 direction) {
        size_t index = 0;
        float furthest = vertices[0].dot(direction);

        for (size_t i = 1; i < vertices.size(); ++i) {
            float distance = vertices[i].dot(direction);

            if (distance > furthest) {
                furthest = distance;
                index = i;
            }
        }

        size_t count = vertices.size();

        Vec2 current = vertices[index];
        Vec2 previous = vertices[(index + count - 1) % count];
        Vec2 next = vertices[(index + 1) % count];

        Vec2 left = (previous - current).normalized();
        Vec2 right = (next - current).normalized();

        // Choose the edge most perpendicular to the normal
        if (std::abs(left.dot(direction)) <
            std::abs(right.dot(direction))) {
            return std::pair{previous, current};
        }

        return std::pair{current, next};
    };

    auto edgeA = findEdge(a, contact.normal);
    auto edgeB = findEdge(b, contact.normal * -1.0f);

    Vec2 dirA = (edgeA.second - edgeA.first).normalized();
    Vec2 dirB = (edgeB.second - edgeB.first).normalized();

    // Choose the reference edge
    bool referenceIsA =
        std::abs(dirA.dot(contact.normal)) <=
        std::abs(dirB.dot(contact.normal));

    auto reference = referenceIsA ? edgeA : edgeB;
    auto incident = referenceIsA ? edgeB : edgeA;

    Vec2 normal = referenceIsA
                      ? contact.normal
                      : contact.normal * -1.0f;

    Vec2 tangent = (reference.second - reference.first).normalized();
    float length = (reference.second - reference.first).length();

    // Clip the incident edge against the reference edge
    Vec2 p0 = incident.first;
    Vec2 p1 = incident.second;

    auto clip = [&](Vec2 axis, float limit) {
        float d0 = p0.dot(axis) - limit;
        float d1 = p1.dot(axis) - limit;

        if (d0 > 0 && d1 > 0)
            return false;

        if (d0 > 0 || d1 > 0) {
            float t = d0 / (d0 - d1);
            Vec2 intersection = p0 + (p1 - p0) * t;

            if (d0 > 0)
                p0 = intersection;
            else
                p1 = intersection;
        }

        return true;
    };

    float start = reference.first.dot(tangent);

    if (!clip(tangent * -1.0f, -start))
        return false;

    if (!clip(tangent, start + length))
        return false;

    // Generate contact points
    contact.pointCount = 0;

    auto addContact = [&](Vec2 point) {
        float separation = (point - reference.first).dot(normal);

        constexpr float contactTolerance = 0.1f;

        if (separation > contactTolerance)
            return;

        Vec2 midpoint = point - normal * (separation * 0.5f);

        if (contact.pointCount == 1 &&
            (midpoint - contact.points[0]).lengthSquared() < 0.000001f)
            return;

        contact.points[contact.pointCount++] = midpoint;
    };

    addContact(p0);
    addContact(p1);

    return contact.pointCount > 0;
}

bool collideCirclePolygon(
    Vec2 circlePos, const Circle& circle,
    const std::vector<Vec2>& polygon,
    Contact& contact) {
    if (polygon.size() < 3)
        return false;

    float minDistance = INF;
    Vec2 closestPoint;
    Vec2 edge;
    bool hasPositiveSide = false;
    bool hasNegativeSide = false;

    for (size_t i = 0; i < polygon.size(); ++i) {
        Vec2 a = polygon[i];
        Vec2 b = polygon[(i + 1) % polygon.size()];

        Vec2 ab = b - a;
        if (ab.lengthSquared() == 0)
            continue;

        Vec2 ac = circlePos - a;
        float side = cross(ab, ac);
        hasPositiveSide |= side > 0;
        hasNegativeSide |= side < 0;

        float t = std::clamp(ac.dot(ab) / ab.lengthSquared(), 0.0f, 1.0f);

        Vec2 pointOnEdge = a + ab * t;

        float distanceSquared = (circlePos - pointOnEdge).lengthSquared();

        if (distanceSquared < minDistance) {
            minDistance = distanceSquared;
            closestPoint = pointOnEdge;
            edge = ab;
        }
    }

    bool inside = !hasPositiveSide || !hasNegativeSide;
    if (minDistance == INF || (!inside && minDistance >= circle.radius * circle.radius))
        return false;

    float distance = std::sqrt(minDistance);

    if (distance > 0) {
        contact.normal = (closestPoint - circlePos) / distance;
        if (inside) contact.normal = contact.normal * -1;
        contact.penetration = circle.radius + (inside ? distance : -distance);
    } else {
        Vec2 inwardNormal{-edge.y, edge.x};
        if (hasNegativeSide)
            inwardNormal = inwardNormal * -1;

        contact.normal = inwardNormal.normalized();
        contact.penetration = circle.radius;
    }
    contact.points[0] = closestPoint;
    contact.pointCount = 1;

    return true;
}

std::vector<Vec2> worldVertices(
    const Polygon& polygon,
    const Body& body) {
    std::vector<Vec2> vertices;
    vertices.reserve(polygon.vertices.size());

    for (Vec2 vertex : polygon.vertices)
        vertices.push_back(body.toWorld(vertex));

    return vertices;
}

std::vector<Vec2> worldVertices(const Box& box, const Body& body) {
    return {
        body.toWorld({-box.halfExtents.x, -box.halfExtents.y}),
        body.toWorld({box.halfExtents.x, -box.halfExtents.y}),
        body.toWorld({box.halfExtents.x, box.halfExtents.y}),
        body.toWorld({-box.halfExtents.x, box.halfExtents.y})};
}

bool collide(
    const Circle& a, const Body& bodyA,
    const Circle& b, const Body& bodyB,
    Contact& contact) {
    return collideCircle(
        bodyA.pos, a,
        bodyB.pos, b,
        contact);
}

bool collide(
    const Box& a, const Body& bodyA,
    const Box& b, const Body& bodyB,
    Contact& contact) {
    return collidePolygons(
        worldVertices(a, bodyA),
        worldVertices(b, bodyB),
        contact);
}

bool collide(
    const Circle& a, const Body& bodyA,
    const Box& b, const Body& bodyB,
    Contact& contact) {
    Vec2 localCenter = rotate(bodyA.pos - bodyB.pos, -bodyB.rotation);
    if (!collideCircleBox(localCenter, a, {}, b, contact))
        return false;

    contact.normal = rotate(contact.normal, bodyB.rotation);
    contact.points[0] = bodyB.toWorld(contact.points[0]);
    contact.pointCount = 1;
    return true;
}

bool collide(
    const Box& a, const Body& bodyA,
    const Circle& b, const Body& bodyB,
    Contact& contact) {
    if (!collide(b, bodyB, a, bodyA, contact))
        return false;

    contact.normal = contact.normal * -1;
    return true;
}

bool collide(
    const Circle& a, const Body& bodyA,
    const Polygon& b, const Body& bodyB,
    Contact& contact) {
    return collideCirclePolygon(
        bodyA.pos, a,
        worldVertices(b, bodyB),
        contact);
}

bool collide(
    const Polygon& a, const Body& bodyA,
    const Circle& b, const Body& bodyB,
    Contact& contact) {
    if (!collideCirclePolygon(
            bodyB.pos, b,
            worldVertices(a, bodyA),
            contact))
        return false;

    contact.normal = contact.normal * -1;
    return true;
}

bool collide(
    const Box& a, const Body& bodyA,
    const Polygon& b, const Body& bodyB,
    Contact& contact) {
    return collidePolygons(
        worldVertices(a, bodyA),
        worldVertices(b, bodyB),
        contact);
}

bool collide(
    const Polygon& a, const Body& bodyA,
    const Box& b, const Body& bodyB,
    Contact& contact) {
    return collidePolygons(
        worldVertices(a, bodyA),
        worldVertices(b, bodyB),
        contact);
}

bool collide(
    const Polygon& a, const Body& bodyA,
    const Polygon& b, const Body& bodyB,
    Contact& contact) {
    return collidePolygons(
        worldVertices(a, bodyA),
        worldVertices(b, bodyB),
        contact);
}

bool detectCollision(
    const Body& a,
    const Body& b,
    Contact& contact) {
    return std::visit(
        [&](const auto& shapeA, const auto& shapeB) {
            return collide(
                shapeA, a,
                shapeB, b,
                contact);
        },
        a.shape,
        b.shape);
}

void prepareCollision(Collision& collision) {
    Body& a = *collision.a;
    Body& b = *collision.b;
    Contact& contact = collision.contact;

    float e = std::min(a.restitution, b.restitution);

    for (int i = 0; i < contact.pointCount; ++i) {
        Vec2 p = contact.points[i];

        Vec2 rv = getPointVelocity(b, p)
                - getPointVelocity(a, p);

        float vn = rv.dot(contact.normal);

        contact.bounceVelocity[i] = vn < -20.0f
            ? -e * vn
            : 0.0f;
    }
}

void resolvePoint(Body& a, Body& b, const Contact& contact, int pointIndex) {
    Vec2 n = contact.normal;
    Vec2 p = contact.points[pointIndex];

    Vec2 ra = p - a.pos;
    Vec2 rb = p - b.pos;

    // Velocity of each body at the contact point
    Vec2 va = getPointVelocity(a, p);
    Vec2 vb = getPointVelocity(b, p);

    // speed of b relative to a at the contact point,
    Vec2 rv = vb - va;

    // Relative velocity along the normal
    float vn = rv.dot(n);

    if (vn >= 0)
        return;

    float e = std::min(a.restitution, b.restitution);

    if (std::abs(vn) < 20.0f)
        e = 0;

    // const Body& box = a.isStatic() ? b : a;
    // print("contact offset x", p.x - box.pos.x,
    //             "spin", box.angularVel);

    // Rotational contribution
    float raCrossN = cross(ra, n);
    float rbCrossN = cross(rb, n);

    float denominator =
        a.inverseMass + b.inverseMass +
        raCrossN * raCrossN * (a.isStatic() ? 0.0f : a.inverseInertia) +
        rbCrossN * rbCrossN * (b.isStatic() ? 0.0f : b.inverseInertia);

    if (denominator <= 0)
        return;

    float j = -(1 + e) * vn / denominator;
    Vec2 impulse = n * j;

    a.applyImpulse(impulse * -1, p);
    b.applyImpulse(impulse, p);

    // Friction

    rv = getPointVelocity(b, p) - getPointVelocity(a, p);

    Vec2 tangent = n.tangent();
    float slipSpeed = rv.dot(tangent);

    float raCrossT = cross(ra, tangent);
    float rbCrossT = cross(rb, tangent);

    float tangentDenominator =
        a.inverseMass + b.inverseMass +
        raCrossT * raCrossT * (a.isStatic() ? 0.0f : a.inverseInertia) +
        rbCrossT * rbCrossT * (b.isStatic() ? 0.0f : b.inverseInertia);

    if (tangentDenominator <= 0.0f)
        return;

    float jt = -slipSpeed / tangentDenominator;

    float friction = std::sqrt(a.friction * b.friction);
    float maxFrictionImpulse = friction * j;
    jt = std::clamp(jt, -maxFrictionImpulse, maxFrictionImpulse);

    Vec2 frictionImpulse = tangent * jt;
    a.applyImpulse(frictionImpulse * -1.0f, p);
    b.applyImpulse(frictionImpulse, p);
}

void resolveCollision(Collision& collision) {
    const Contact& contact = collision.contact;
    
    prepareCollision(collision);

    for (int i = 0; i < collision.contact.pointCount; ++i) {
        resolvePoint(
            *collision.a,
            *collision.b,
            contact,
            i);
    }
}

void correctPenetration(Collision& collision) {
    Body& a = *collision.a;
    Body& b = *collision.b;

    constexpr float percent = 0.8f;
    constexpr float slop = 0.005f;

    float sum = a.inverseMass + b.inverseMass;

    if (sum == 0)
        return;

    float depth = std::max(
        collision.contact.penetration - slop,
        0.0f);

    Vec2 correction = collision.contact.normal * (depth / sum * percent);

    a.pos = a.pos - correction * a.inverseMass;
    b.pos = b.pos + correction * b.inverseMass;
}
