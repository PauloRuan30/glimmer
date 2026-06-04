#pragma once

#include "io/MoleculeLoader.hpp"
#include <raylib.h>
#include <optional>

namespace Glimmer::Render {

class Viewport3D {
public:
    Viewport3D();
    void UpdateCameraView();
    void Render(float x, float y, float width, float height, 
                const std::optional<IO::Molecule>& receptor, 
                const std::optional<IO::Molecule>& ligand);

private:
    Camera3D m_camera;
};

} // namespace Glimmer::Render