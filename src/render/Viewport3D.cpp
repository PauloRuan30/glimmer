#include "Viewport3D.hpp"
#include <rlgl.h>

namespace Glimmer::Render {

Viewport3D::Viewport3D() {
    m_camera.position = Vector3{ 0.0f, 20.0f, 45.0f };
    m_camera.target = Vector3{ 0.0f, 0.0f, 0.0f };
    m_camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    m_camera.fovy = 45.0f;
    m_camera.projection = CAMERA_PERSPECTIVE;
}

void Viewport3D::UpdateCameraView() {
    // Restricts interaction updates only if right mouse button or modifier keys are toggled
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) || GetMouseWheelMove() != 0) {
        UpdateCamera(&m_camera, CAMERA_ORBITAL);
    }
}

void Viewport3D::Render(float x, float y, float width, float height, 
                        const std::optional<IO::Molecule>& receptor, 
                        const std::optional<IO::Molecule>& ligand) {
    
    // Explicit low-level scissor test setup to constraint raylib rendering strictly within viewport space
    BeginScissorMode(static_cast<int>(x), static_cast<int>(y), static_cast<int>(width), static_cast<int>(height));
    
    ClearBackground(GetColor(0x13131AEE)); // Dark background matching modern UI
    
    BeginMode3D(m_camera);
        
        // Render reference system
        DrawGrid(40, 2.0f);

        // Helper Lambda to render molecule atomic centers via rapid primitive proxy shapes
        auto DrawMoleculeProxies = [](const IO::Molecule& mol, Color proxy_color) {
            for (const auto& atom : mol.atoms) {
                Vector3 pos{ atom.x, atom.y, atom.z };
                DrawSphere(pos, 0.4f, proxy_color);
            }
        };

        if (receptor) {
            DrawMoleculeProxies(*receptor, GetColor(0x32CD32FF)); // Green proxy elements
        }
        if (ligand) {
            DrawMoleculeProxies(*ligand, GetColor(0xDA70D6FF));   // Orchid/Magenta proxy elements
        }

    EndMode3D();
    
    // Draw on-screen HUD context helper markers inside 3D environment
    DrawText("Viewport: Hold Right Click to rotate / Mouse wheel to Zoom", static_cast<int>(x) + 15, static_cast<int>(y) + 15, 12, LIGHTGRAY);
    
    EndScissorMode();
}

} // namespace Glimmer::Render