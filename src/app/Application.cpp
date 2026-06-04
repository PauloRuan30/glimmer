#include "Application.hpp"
#include <raylib.h>
#include <rlImGui.h>
#include <imgui.h>

namespace Glimmer::App {

Application::Application(int width, int height, const std::string& title) 
    : m_width(width), m_height(height) {
    
    InitWindow(m_width, m_height, title.c_str());
    SetTargetFPS(60);
    SetWindowState(FLAG_WINDOW_RESIZABLE);

    rlImGuiSetup(true); // Share current OpenGL context seamlessly with ImGui layers

    m_gui = std::make_unique<GUI::GuiManager>();
    m_viewport = std::make_unique<Render::Viewport3D>();

    // Bind file loaders across layers
    m_gui->GetSidebar().RegisterLoadCallback([this](const std::string& path, bool is_rec) {
        this->HandleFileLoading(path, is_rec);
    });

    m_gui->GetLogPanel().Log("GlimmerGPU Desktop Platform initialized successfully.");
}

Application::~Application() {
    rlImGuiShutdown();
    CloseWindow();
}

void Application::HandleFileLoading(const std::string& path, bool is_receptor) {
    auto result = IO::MoleculeLoader::LoadFile(path, is_receptor);
    
    if (result) {
        if (is_receptor) {
            m_loaded_receptor = *result;
            m_gui->GetLogPanel().Log("Successfully read receptor structures data. Name: " + result->name);
        } else {
            m_loaded_ligand = *result;
            m_gui->GetLogPanel().Log("Successfully loaded ligand target configurations. Name: " + result->name);
        }
        m_gui->GetSidebar().UpdateData(m_loaded_receptor, m_loaded_ligand);
    } else {
        m_gui->GetLogPanel().Log(result.error(), GUI::LogLevel::Error);
    }
}

void Application::Run() {
    while (!WindowShouldClose()) {
        m_width = GetScreenWidth();
        m_height = GetScreenHeight();

        // 1. Process Interactions and State
        m_viewport->UpdateCameraView();

        // 2. Rendering Cycle Execution
        BeginDrawing();
            ClearBackground(DARKGRAY);

            // Frame layout spaces math calculations
            float sidebar_width = 380.0f;
            float log_panel_height = 220.0f;
            float viewport_width = static_cast<float>(m_width) - sidebar_width;
            float viewport_height = static_cast<float>(m_height) - log_panel_height;

            // Render 3D environment viewport inside calculated dimensions
            m_viewport->Render(sidebar_width, 0, viewport_width, viewport_height, m_loaded_receptor, m_loaded_ligand);

            // Execute Immediate UI frame processing overlays
            rlImGuiBegin();
                m_gui->RenderLayout(static_cast<float>(m_width), static_cast<float>(m_height));
            rlImGuiEnd();

        EndDrawing();
    }
}

} // namespace Glimmer::App