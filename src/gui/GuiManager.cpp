#include "GuiManager.hpp"
#include <imgui.h>

namespace Glimmer::GUI {

GuiManager::GuiManager() {
    InitializeTheme();
}

void GuiManager::InitializeTheme() {
    // Establishing visual palette matching dark styling constraints
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    style.WindowRounding = 5.0f;
    style.FrameRounding = 4.0f;
    style.FramePadding = ImVec2(6, 4);

    colors[ImGuiCol_Text]                   = ImVec4(0.90f, 0.90f, 0.93f, 1.00f);
    colors[ImGuiCol_WindowBg]               = ImVec4(0.09f, 0.09f, 0.12f, 1.00f);
    colors[ImGuiCol_ChildBg]                = ImVec4(0.12f, 0.12f, 0.15f, 1.00f);
    colors[ImGuiCol_Header]                 = ImVec4(0.18f, 0.18f, 0.24f, 1.00f);
    colors[ImGuiCol_HeaderHovered]          = ImVec4(0.25f, 0.25f, 0.35f, 1.00f);
    colors[ImGuiCol_HeaderActive]           = ImVec4(0.30f, 0.30f, 0.45f, 1.00f);
    colors[ImGuiCol_Button]                 = ImVec4(0.20f, 0.22f, 0.30f, 1.00f);
    colors[ImGuiCol_ButtonHovered]          = ImVec4(0.28f, 0.32f, 0.45f, 1.00f);
    colors[ImGuiCol_ButtonActive]           = ImVec4(0.35f, 0.40f, 0.60f, 1.00f);
    colors[ImGuiCol_FrameBg]                = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
}

void GuiManager::RenderLayout(float screen_width, float screen_height) {
    const float sidebar_width = 380.0f;
    const float log_panel_height = 220.0f;

    // Calculate dimensions dynamically to support responsive layout constraints
    m_sidebar.Draw(0, 0, sidebar_width, screen_height - log_panel_height);
    m_log_panel.Draw(sidebar_width, screen_height - log_panel_height, screen_width - sidebar_width, log_panel_height);
}

} // namespace Glimmer::GUI