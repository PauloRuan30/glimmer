#include "MoleculeLoader.hpp"
#include <chemfiles.hpp>

namespace Glimmer::IO {

std::expected<Molecule, std::string> MoleculeLoader::LoadFile(const std::filesystem::path& path, bool is_receptor) {
    if (!std::filesystem::exists(path)) {
        return std::unexpected("File path does not exist: " + path.string());
    }

    try {
        chemfiles::Trajectory trajectory(path.string(), 'r');
        chemfiles::Frame frame = trajectory.read();

        Molecule molecule;
        molecule.name = path.filename().string();
        molecule.is_receptor = is_receptor;
        molecule.atoms.reserve(frame.size());

        auto positions = frame.positions();
        for (size_t i = 0; i < frame.size(); ++i) {
            molecule.atoms.push_back(AtomInfo{
                .element = frame.topology()[i].type(),
                .x = static_cast<float>(positions[i][0]),
                .y = static_cast<float>(positions[i][1]),
                .z = static_cast<float>(positions[i][2])
            });
        }

        // Extract residue calculation metrics if applicable
        molecule.residue_count = frame.topology().residues().size();

        return molecule;
    }
    catch (const chemfiles::Error& e) {
        return std::unexpected(std::string("Chemfiles Parse Exception: ") + e.what());
    }
}

} // namespace Glimmer::IO