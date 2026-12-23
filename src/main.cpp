#include "debug.h"
#include "rendering.h"
#include "world.h"

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include "colors.h"

static Polygon regularPolygon(int sides, float radius) {
    Polygon polygon;
    for (int i = 0; i < sides; ++i) {
        const float angle = 2.0f * PI * i / sides - PI / 2.0f;
        polygon.vertices.push_back({radius * std::cos(angle), radius * std::sin(angle)});
    }
    return polygon;
}

static void buildPlayground(World& world) {
    world.addStaticBody(Box{{500, 50}}, {500, 700});
    world.addStaticBody(Box{{10, 325}}, {10, 325});
    world.addStaticBody(Box{{10, 325}}, {990, 325});

    // Leave the left side open for stacking and drop tests.
    world.addStaticBody(Box{{110, 10}}, {460, 190}, 24 * DEG2RAD);
    world.addStaticBody(Box{{110, 10}}, {870, 190}, -24 * DEG2RAD);
    world.addStaticBody(Circle{22}, {665, 318});
    world.addStaticBody(Circle{22}, {555, 420});
    world.addStaticBody(Circle{22}, {775, 420});

    for (float x : {355.0f, 555.0f, 775.0f})
        world.addStaticBody(Box{{9, 53}}, {x, 597});
}

int main() {
    InitWindow(1000, 700, "Physics Engine");
    SetTargetFPS(144);

    rlImGuiSetup(true);
    bool playing = true;
    World world;
    Cam cam{};
    buildPlayground(world);

    auto spawnBody = [&](Shape shape, float angularVelocity = 0.0f) {
        Vec2 pos = cam.toWorld({(float)GetMouseX(), (float)GetMouseY()});

        if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
            world.addStaticBody(std::move(shape), pos);
            return;
        }

        Body body{};
        body.id = world.inc++;
        body.shape = std::move(shape);
        body.pos = pos;
        body.angularVel = angularVelocity;
        body.inverseInertia = 1.0f / computeInertia(body.shape, 1.0f);

        world.bodies.push_back(std::move(body));
    };

    constexpr float PHYSICS_DT = 1.0f / 120.0f;

    const auto& camSpeed = debug::slider("Camera speed", 300.0f, 0.0f, 1000.0f);
    float zoomSpeed = 1.5f;
    float zoomVelocity = 0;
    Vec2 zoomLimits = {0.1f, 5.0f};
    float accumulator = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Vector2 mousePos = { (float)GetMouseX(), (float)GetMouseY() };

        BeginDrawing();
        
        ClearBackground(colors::zinc_900);
        drawGridLines(cam);
        // DrawFPS(10, 10);

        rlImGuiBegin();
        drawInspector(world, playing);

        if (playing) accumulator += std::min(dt, 0.25f);

        while (accumulator >= PHYSICS_DT) {
            world.step(PHYSICS_DT);
            accumulator -= PHYSICS_DT;
        }

        if (!ImGui::GetIO().WantCaptureKeyboard) {
            if (IsKeyDown(KEY_W)) cam.pos.y -= camSpeed * dt;
            if (IsKeyDown(KEY_S)) cam.pos.y += camSpeed * dt;
            if (IsKeyDown(KEY_A)) cam.pos.x -= camSpeed * dt;
            if (IsKeyDown(KEY_D)) cam.pos.x += camSpeed * dt;

            if (IsKeyPressed(KEY_R)) world.clearDynamicBodies();
            if (IsKeyPressed(KEY_C)) spawnBody(Circle{30});
            if (IsKeyPressed(KEY_B)) spawnBody(Box{{30, 30}});
            if (IsKeyPressed(KEY_P)) spawnBody(Polygon{{{-30, -20}, {30, -20}, {0, 40}}});
            if (IsKeyPressed(KEY_ONE)) spawnBody(regularPolygon(5, 32));
            if (IsKeyPressed(KEY_TWO)) spawnBody(regularPolygon(6, 32));
            if (IsKeyPressed(KEY_THREE)) spawnBody(regularPolygon(8, 32));
            if (IsKeyPressed(KEY_FOUR)) spawnBody(Polygon{{{0, -38}, {22, 0}, {0, 38}, {-22, 0}}});
            if (IsKeyPressed(KEY_FIVE)) spawnBody(Box{{48, 9}}, 4.0f);
            if (IsKeyPressed(KEY_SIX)) spawnBody(Circle{12});
        }

        if (!ImGui::GetIO().WantCaptureMouse) {
            float wheel = GetMouseWheelMove();
            zoomVelocity += wheel * zoomSpeed;

            if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
                const Vec2 mouseDelta = GetMouseDelta();

                cam.pos = cam.pos - mouseDelta / cam.zoom;
            }
        }

        if (zoomVelocity != 0) {
            Vec2 worldBeforeZoom = cam.toWorld(mousePos);

            float zoom = cam.zoom + zoomVelocity * dt;
            cam.zoom = std::clamp(zoom, zoomLimits.x, zoomLimits.y);
            zoomVelocity *= 0.9f;

            Vec2 worldAfterZoom = cam.toWorld(mousePos);
            cam.pos = cam.pos + (worldBeforeZoom - worldAfterZoom);
        }

        for (const Body& body : world.bodies) {
            drawBody(body, cam);
        }

        for (const Collision& collision : world.collisions) {
            const Contact& contact = collision.contact;

            for (int i = 0; i < contact.pointCount; ++i) {
                DrawCircleV(
                    cam.toScreen(contact.points[i]),
                    4.0f,
                    RED
                );
            }
        }

        rlImGuiEnd();
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
}
