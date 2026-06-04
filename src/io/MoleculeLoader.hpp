#pragma once

#include <string>
#include <vector>
#include <expected>
#include <filesystem>

namespace Glimmer::IO {

struct AtomInfo {
    std::string element;
    float x, y, z;
};

struct Molecule {
    std::string name;
    std::vector<AtomInfo> atoms;
    size_t residue_count{0};
    bool is_receptor{false};
};

class MoleculeLoader {
public:
    static std::expected<Molecule, std::string> LoadFile(const std::filesystem::path& path, bool is_receptor);
};

} // namespace Glimmer::IO