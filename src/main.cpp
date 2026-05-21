#include <iostream>
#include <string>
#include "glimmer/core/molecule.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_pdb>\n";
        return 1;
    }

    std::string path = argv[1];
    std::cout << "🔬 Loading: " << path << "...\n";

    try {
        auto mol = glimmer::core::Molecule::fromFile(path);
        std::cout << "✅ Success!\n"
                  << "   Atoms:    " << mol->atoms().size() << "\n"
                  << "   Bonds:    " << mol->bonds().size() << "\n"
                  << "   Residues: " << mol->residues().size() << "\n";

        if (!mol->residues().empty()) {
            const auto& r = mol->residues().front();
            std::cout << "   First residue: " << r.chain_id << ":" 
                      << r.res_seq << ":" << r.res_name 
                      << " (" << r.atom_indices.size() << " atoms)\n";
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Failed: " << e.what() << "\n";
        return 1;
    }
}