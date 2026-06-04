#pragma once

#include "gui/GuiManager.hpp"
#include "render/Viewport3D.hpp"
#include "io/MoleculeLoader.hpp"
#include <memory>
#include <optional>

namespace Glimmer::App {

class Application {
public:
    Application(int width, int height, const std::string& title);
    ~Application();

    void Run();

private:
    void HandleFileLoading(const std::string& path, bool is_receptor);

    int m_width;
    int m_height;
    std::unique_ptr<GUI::GuiManager> m_gui;
    std::unique_ptr<Render::Viewport3D> m_viewport;
    
    std::optional<IO::Molecule> m_loaded_receptor;
    std::optional<IO::Molecule> m_loaded_ligand;
};

} // namespace Glimmer::App