#include "rendering.h"
#include "debug.h"
#include "world.h"

#include "raylib.h"
#include "imgui.h"
#include "colors.h"

void drawShape(const Circle& shape, const Body& body, const Cam& cam) {
    DrawCircleV(cam.toScreen(body.pos), shape.radius * cam.zoom, colors::indigo_300);
    Vec2 tip = body.toWorld({shape.radius, 0});
    DrawLineV(cam.toScreen(body.pos), cam.toScreen(tip), colors::indigo_900);
}

const Color pallet[] = {
    colors::indigo_300,
    colors::emerald_300,
    colors::amber_300,
    colors::rose_300,
    colors::cyan_300,
    colors::lime_300,
    colors::fuchsia_300
};

const size_t totalColors = sizeof(pallet) / sizeof(pallet[0]);

void drawShape(const Box& shape, const Body& body, const Cam& cam) {
    Vec2 pos = cam.toScreen(body.pos);
    const Vec2 screenHalfExtents = shape.halfExtents * cam.zoom;

    Color color = pallet[body.id % totalColors];

    DrawRectanglePro(
        Rectangle{ pos.x, pos.y, screenHalfExtents.x * 2, screenHalfExtents.y * 2 },
        screenHalfExtents,
        body.rotation * RAD2DEG,
        color
    );
}

void drawShape(const Polygon& shape, const Body& body, const Cam& cam) {
    const auto& vertices = shape.vertices;

    if (vertices.size() < 3)
        return;

    Color color = pallet[body.id % totalColors];

    for (size_t i = 0; i < vertices.size(); ++i) {
        Vec2 a = body.toWorld(vertices[i]);
        Vec2 b = body.toWorld(vertices[(i + 1) % vertices.size()]);

        DrawLineV(cam.toScreen(a), cam.toScreen(b), color);
    }
}

void drawBody(const Body& body, const Cam& cam) {
    std::visit([&](const auto& shape) {
        drawShape(shape, body, cam);
    }, body.shape);
}

void drawInspector(const World& world, bool& playing) {
    ImGui::SetNextWindowPos({12, 12}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize({320, 440}, ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Physics inspector")) {
        if (ImGui::Button(playing ? "Stop" : "Play"))
            playing = !playing;
        ImGui::SameLine();
        ImGui::TextUnformatted(playing ? "Running" : "Paused");
        ImGui::Text("Bodies %zu   Contacts %zu", world.bodies.size(), world.collisions.size());
        ImGui::TextUnformatted("C Circle   B Box   P Triangle");
        ImGui::TextUnformatted("1 Pentagon   2 Hexagon   3 Octagon");
        ImGui::TextUnformatted("4 Diamond   5 Baton   6 Marble");
        ImGui::TextUnformatted("Shift + key: static   R: clear dynamic");
        ImGui::Separator();
        debug::drawSliders();
        for (size_t i = 0; i < world.bodies.size(); ++i) {
            const Body& b = world.bodies[i];
            const Circle* circle = std::get_if<Circle>(&b.shape);
            const Box* box = std::get_if<Box>(&b.shape);
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::TreeNode("body", "#%zu  %s (%s)", i,
                    circle ? "Circle" : box ? "Box" : "Polygon",
                    b.isStatic() ? "static" : "dynamic")) {
                ImGui::Text("Position (%.2f, %.2f)", b.pos.x, b.pos.y);
                ImGui::Text("Velocity (%.2f, %.2f)", b.vel.x, b.vel.y);
                ImGui::Text("Force (%.2f, %.2f)", b.force.x, b.force.y);
                ImGui::Text("Rotation %.3f rad", b.rotation);
                ImGui::Text("Angular velocity %.3f rad/s", b.angularVel);
                ImGui::Text("Torque %.3f", b.torque);
                ImGui::Text("Inverse mass %g", b.inverseMass);
                ImGui::Text("Inverse inertia %g", b.inverseInertia);
                ImGui::Text("Restitution %.2f   Friction %.2f", b.restitution, b.friction);
                if (circle)
                    ImGui::Text("Radius %.2f", circle->radius);
                else if (box)
                    ImGui::Text("Half extents (%.2f, %.2f)", box->halfExtents.x, box->halfExtents.y);
                else {
                    const auto& vertices = std::get<Polygon>(b.shape).vertices;
                    for (size_t j = 0; j < vertices.size(); ++j)
                        ImGui::Text("Local vertex %zu (%.2f, %.2f)", j, vertices[j].x, vertices[j].y);
                }
                ImGui::TreePop();
            }
            ImGui::PopID();
        }
    }
    ImGui::End();
}

void drawGridLines(const Cam& cam) {
    float gridSpacing = 50.0f * cam.zoom;

    for (float x = std::fmod(-cam.pos.x * cam.zoom, gridSpacing); x < GetScreenWidth(); x += gridSpacing) {
        DrawLine((int) x, 0, (int) x, GetScreenHeight(), colors::zinc_800);
    }

    for (float y = std::fmod(-cam.pos.y * cam.zoom, gridSpacing); y < GetScreenHeight(); y += gridSpacing) {
        DrawLine(0, (int) y, GetScreenWidth(), (int) y, colors::zinc_800);
    }
}
