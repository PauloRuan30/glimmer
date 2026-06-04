# Quick Start Guide

**Glimmer GPUCore** - Modern C++23 GPU-accelerated molecular docking (foundation milestone).

## Build & Run (3 Steps)

```bash
cd glimmer_gpucore
cmake --preset default && cmake --build --preset default -j$(nproc)
./build/default/glimmer-gpucore
```

**Requires:** GCC 13+, Clang 16+, or MSVC 2022+

## Usage

1. **Load Receptor** — Enter path to `.pdb` or `.mol2` file → click "Load receptor"
2. **Load Ligand** — Enter path to small molecule file → click "Load ligand"
3. **Configure** — Adjust exhaustiveness, box center/size in sidebar
4. **View** — 3D viewport shows atoms (drag to rotate, scroll to zoom)
5. **Dock** — Click "Dock" button (placeholder in this milestone)

## Features

✅ Multi-format molecule loading (PDB, PDBQT, MOL2, XYZ, etc.)  
✅ 3D visualization with ImGui docking layout  
✅ Thread-safe logging system  
✅ Cross-platform (Linux, macOS, Windows)  
❌ GPU docking (deferred to v0.2.0)

## File Structure

```
glimmer/
├── src/                 # Implementation
└── CMakeLists.txt       # Root build file
```

## Key Concepts

- **AppState** — Central data container (molecules, parameters, logger)
- **MoleculeLoader** — Loads PDB/MOL2/XYZ via Chemfiles + fallback parser
- **Logger** — Thread-safe event logging
- **Application** — Main window and event loop
- **Sidebar/LogPanel/Viewport3D** — UI components

## Troubleshooting

**Build fails with "CMake < 3.5"?**  
→ CMakeLists.txt already fixed (policy handling)

**"Chemfiles not found"?**  
→ Will auto-fetch from source if unavailable

**GPU warning?**  
→ App runs fine on CPU; GPU support planned for v0.2.0

## Next Steps

**Status:** v0.1.0 - Foundation Milestone ✅  
**Next:** GPU Integration (v0.2.0)
