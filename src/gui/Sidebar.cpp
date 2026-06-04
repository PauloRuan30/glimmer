#include "Sidebar.hpp"
#include <imgui.h>

namespace Glimmer::GUI {

void Sidebar::UpdateData(const std::optional<IO::Molecule>& receptor, const std::optional<IO::Molecule>& ligand) {
    if (receptor) m_receptor = receptor;
    if (ligand) m_ligand = ligand;
}

void Sidebar::Draw(float x, float y, float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(x, y));
    ImGui::SetNextWindowSize(ImVec2(width, height));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
    ImGui::Begin("Control Workspace", nullptr, flags);

    // Section 1: File Loader Configuration
    if (ImGui::CollapsingHeader("1. Molecular Inputs", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::InputText("Receptor File", m_receptor_path, IM_ARRAYSIZE(m_receptor_path));
        if (ImGui::Button("Load Receptor") && m_load_callback) {
            m_load_callback(m_receptor_path, true);
        }

        ImGui::Separator();

        ImGui::InputText("Ligand File", m_ligand_path, IM_ARRAYSIZE(m_ligand_path));
        if (ImGui::Button("Load Ligand") && m_load_callback) {
            m_load_callback(m_ligand_path, false);
        }
    }

    // Section 2: Docking Grid Bounds Properties
    if (ImGui::CollapsingHeader("2. Grid Box Configuration", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::DragFloat3("Center (X, Y, Z)", m_box_center, 0.1f);
        ImGui::DragFloat3("Dimensions", m_box_size, 0.1f, 1.0f, 100.0f);
        ImGui::SliderInt("Exhaustiveness", &m_exhaustiveness, 1, 64);
    }

    // Section 3: Summary Metadata
    if (ImGui::CollapsingHeader("3. Active Workspace Info", ImGuiTreeNodeFlags_DefaultOpen)) {
        if (m_receptor) {
            ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.4f, 1.0f), "Receptor: %s", m_receptor->name.c_str());
            ImGui::Text("  Atoms: %zu", m_receptor->atoms.size());
            ImGui::Text("  Residues: %zu", m_receptor->residue_count);
        } else {
            ImGui::Text("Receptor: None loaded");
        }
        
        ImGui::Separator();

        if (m_ligand) {
            ImGui::TextColored(ImVec4(0.9f, 0.4f, 0.9f, 1.0f), "Ligand: %s", m_ligand->name.c_str());
            ImGui::Text("  Atoms: %zu", m_ligand->atoms.size());
        } else {
            ImGui::Text("Ligand: None loaded");
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    
    // Core Execution triggers
    if (ImGui::Button("Run Configuration Check", ImVec2(-1, 40))) { /* Checked externally */ }
    
    ImGui::End();
}

void Sidebar::GetBoxParameters(float center[3], float size[3], int& exhaustiveness) const {
    for (int i = 0; i < 3; ++i) {
        center[i] = m_box_center[i];
        size[i] = m_box_size[i];
    }
    exhaustiveness = m_exhaustiveness;
}

} // namespace Glimmer::GUI