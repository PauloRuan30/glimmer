#include "glimmer/core/molecule.h"
#include <avogadro/io/fileformatmanager.h>
#include <avogadro/core/residue.h>
#include <avogadro/core/elements.h>
#include <fstream>
#include <stdexcept>

namespace glimmer::core {

std::unique_ptr<Molecule> Molecule::fromFile(const std::string& path) {
    if (!std::ifstream(path).good()) {
        throw std::runtime_error("File not found or unreadable: " + path);
    }

    auto mol = std::unique_ptr<Molecule>(new Molecule());
    std::unique_lock<std::shared_mutex> lock(mol->m_init_mutex);

    // Avogadro auto-detects format (PDB, mmCIF, MOL2) and runs bond perception
    bool success = Avogadro::Io::FileFormatManager::instance().readFile(mol->m_avogadro_mol, path);
    if (!success) {
        throw std::runtime_error("Avogadro failed to parse file: " + path);
    }

    mol->cacheAvogadroData();
    return mol;
}

void Molecule::cacheAvogadroData() {
    const auto& avo = m_avogadro_mol;
    m_atoms.reserve(avo.atomCount());
    for (size_t i = 0; i < avo.atomCount(); ++i) {
        auto a = avo.atom(i);
        m_atoms.push_back({
            i,
            a.atomicNumber(),
            Eigen::Vector3f(a.position3d().x(), a.position3d().y(), a.position3d().z()),
            0.0f, 1.0f, 1.0f,
            Avogadro::Core::Elements::symbol(a.atomicNumber())
        });
    }

    m_bonds.reserve(avo.bondCount());
    for (size_t i = 0; i < avo.bondCount(); ++i) {
        auto b = avo.bond(i);
        m_bonds.push_back({b.atom1().index(), b.atom2().index(), static_cast<unsigned char>(b.order())});
    }

    mapResidues();
}

void Molecule::mapResidues() {
    for (const auto& avo_res : m_avogadro_mol.residues()) {
        Residue r;
        r.chain_id = std::string(1, avo_res.chainId());
        r.res_seq  = avo_res.residueId();
        r.res_name = avo_res.residueName();
        r.atom_indices.reserve(avo_res.atomCount());
        for (size_t i = 0; i < avo_res.atomCount(); ++i) {
            r.atom_indices.push_back(avo_res.atom(i).index());
        }
        m_residues.push_back(std::move(r));
    }
}

void Molecule::inferBondsIfMissing() {
    // Avogadro's PDB reader already runs distance-based bond perception.
    // If bonds are still empty, you can call:
    // Avogadro::Core::PerceiveBondOrders::perceiveBondOrders(m_avogadro_mol);
    // then re-run cacheAvogadroData().
}

std::vector<size_t> Molecule::getRotatableBondIndices() const {
    std::vector<size_t> rot;
    for (size_t i = 0; i < m_bonds.size(); ++i) {
        if (m_bonds[i].order == 1) rot.push_back(i); // Simplified; production uses ring/backbone filters
    }
    return rot;
}

Box3f Molecule::getBindingSiteBox(const std::vector<size_t>& site_atoms) const {
    Box3f box;
    for (size_t idx : site_atoms) {
        if (idx < m_atoms.size()) box.extend(m_atoms[idx].position);
    }
    return box;
}

} // namespace glimmer::core