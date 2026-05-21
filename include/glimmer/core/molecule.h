#pragma once

#include <memory>
#include <vector>
#include <string>
#include <string_view>
#include <shared_mutex>
#include <Eigen/Geometry>
#include <avogadro/core/molecule.h>
#include <avogadro/core/vector.h>

namespace glimmer::core {

// Lightweight public-facing structs (decoupled from Avogadro internals)
struct Atom {
    size_t index;
    unsigned char atomic_number;
    Eigen::Vector3f position;
    float charge;
    float b_factor;
    float occupancy;
    std::string element_symbol;
};

struct Bond {
    size_t atom_idx_a;
    size_t atom_idx_b;
    unsigned char order; // 1=single, 2=double, 3=triple, 5=aromatic
};

struct Residue {
    std::string chain_id;
    int res_seq;
    std::string res_name;
    std::vector<size_t> atom_indices;
};

using Box3f = Eigen::AlignedBox3f;

/**
 * @brief Thread-safe molecular container wrapping Avogadro::Core::Molecule.
 * 
 * Designed for immutable read-access after loading. All caching occurs
 * during fromFile() to guarantee lock-free const accessors during docking/viz.
 */
class Molecule {
public:
    // Factory: load from file (PDB, mmCIF, MOL2 via AvogadroLibs)
    static std::unique_ptr<Molecule> fromFile(const std::string& path);

    // Thread-safe const accessors (lock-free after initialization)
    const std::vector<Atom>& atoms() const noexcept;
    const std::vector<Bond>& bonds() const noexcept;
    const std::vector<Residue>& residues() const noexcept;

    // Docking metadata extraction
    std::vector<size_t> getRotatableBondIndices() const;
    Box3f getBindingSiteBox(const std::vector<size_t>& site_atom_indices) const;

    // Visualization hints
    enum class Representation { BallStick, Ribbon, Surface, Cartoon };
    void setPreferredRepresentation(Representation rep) noexcept;
    Representation preferredRepresentation() const noexcept;

    // Rule of 5: non-copyable, movable
    Molecule(const Molecule&) = delete;
    Molecule& operator=(const Molecule&) = delete;
    Molecule(Molecule&&) noexcept = default;
    Molecule& operator=(Molecule&&) noexcept = default;
    ~Molecule() = default;

private:
    Molecule() = default;
    
    // Internal: populate cached vectors from Avogadro molecule
    void cacheAvogadroData();
    void inferBondsIfMissing();
    void mapResidues();

    Avogadro::Core::Molecule m_avogadro_mol;
    
    // Cached flat arrays for SIMD/GPU-friendly access
    std::vector<Atom> m_atoms;
    std::vector<Bond> m_bonds;
    std::vector<Residue> m_residues;
    
    Representation m_pref_rep = Representation::BallStick;
    
    // Mutex only used during loading/caching. Const accessors are lock-free.
    mutable std::shared_mutex m_init_mutex;
};

// Inline implementations for header-only convenience
inline const std::vector<Atom>& Molecule::atoms() const noexcept { return m_atoms; }
inline const std::vector<Bond>& Molecule::bonds() const noexcept { return m_bonds; }
inline const std::vector<Residue>& Molecule::residues() const noexcept { return m_residues; }
inline void Molecule::setPreferredRepresentation(Representation rep) noexcept { m_pref_rep = rep; }
inline Molecule::Representation Molecule::preferredRepresentation() const noexcept { return m_pref_rep; }

} // namespace glimmer::core