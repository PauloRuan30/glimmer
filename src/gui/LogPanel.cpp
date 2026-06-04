#include "LogPanel.hpp"
#include <imgui.h>

namespace Glimmer::GUI {

void LogPanel::Log(std::string_view message, LogLevel level) {
    m_entries.push_back({std::string(message), level});
}

void LogPanel::Clear() {
    m_entries.clear();
}

void LogPanel::Draw(float x, float y, float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(x, y));
    ImGui::SetNextWindowSize(ImVec2(width, height));
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Console Output Log", nullptr, flags);
    if (ImGui::Button("Clear Log")) Clear();
    
    ImGui::Separator();
    ImGui::BeginChild("ScrollingRegion", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);

    for (const auto& entry : m_entries) {
        ImVec4 color;
        switch (entry.level) {
            case LogLevel::Info:    color = ImVec4(0.3f, 0.8f, 1.0f, 1.0f); break; // Light cyan
            case LogLevel::Warning: color = ImVec4(1.0f, 0.8f, 0.2f, 1.0f); break; // Amber
            case LogLevel::Error:   color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break; // Vivid crimson
        }
        ImGui::TextColored(color, "%s", entry.message.c_str());
    }

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    
    ImGui::EndChild();
    ImGui::End();
}

} // namespace Glimmer::GUI