#pragma once

#include "io/MoleculeLoader.hpp"
#include <functional>
#include <optional>

namespace Glimmer::GUI {

class Sidebar {
public:
    using LoadCallback = std::function<void(const std::string&, bool)>;

    void RegisterLoadCallback(LoadCallback cb) { m_load_callback = cb; }
    void UpdateData(const std::optional<IO::Molecule>& receptor, const std::optional<IO::Molecule>& ligand);
    void Draw(float x, float y, float width, float height);

    // Bounding Box Config Getters exposed for the eventual calculation algorithms
    void GetBoxParameters(float center[3], float size[3], int& exhaustiveness) const;

private:
    LoadCallback m_load_callback;
    std::optional<IO::Molecule> m_receptor;
    std::optional<IO::Molecule> m_ligand;

    // Simulation space input variables
    float m_box_center[3] = {0.0f, 0.0f, 0.0f};
    float m_box_size[3] = {15.0f, 15.0f, 15.0f};
    int m_exhaustiveness = 8;
    char m_receptor_path[256] = "";
    char m_ligand_path[256] = "";
};

} // namespace Glimmer::GUI