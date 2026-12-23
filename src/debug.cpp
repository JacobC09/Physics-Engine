#include "debug.h"
#include "imgui.h"

#include <algorithm>
#include <map>
#include <string>

namespace {
    template<class T>
    struct Slider {
        T value, minimum, maximum;
    };

    template<class T>
    auto& sliders() {
        static std::map<std::string, Slider<T>, std::less<>> entries;
        return entries;
    }

    template<class T>
    const T& registerSlider(const char* label, T initial, T minimum, T maximum) {
        auto& entries = sliders<T>();
        auto it = entries.find(label);
        if (it != entries.end()) return it->second.value;
        if (minimum > maximum) std::swap(minimum, maximum);
        return entries.emplace(label, Slider<T>{std::clamp(initial, minimum, maximum),
                                                minimum, maximum}).first->second.value;
    }
}

const float& debug::slider(const char* label, float initial, float minimum, float maximum) {
    return registerSlider(label, initial, minimum, maximum);
}

const int& debug::slider(const char* label, int initial, int minimum, int maximum) {
    return registerSlider(label, initial, minimum, maximum);
}

void debug::drawSliders() {
    if (sliders<float>().empty() && sliders<int>().empty()) return;
    if (!ImGui::CollapsingHeader("Test values", ImGuiTreeNodeFlags_DefaultOpen)) return;
    ImGui::PushID("float sliders");
    for (auto& [label, s] : sliders<float>())
        ImGui::SliderFloat(label.c_str(), &s.value, s.minimum, s.maximum,
                           "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopID();
    ImGui::PushID("int sliders");
    for (auto& [label, s] : sliders<int>())
        ImGui::SliderInt(label.c_str(), &s.value, s.minimum, s.maximum,
                         "%d", ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopID();
}
