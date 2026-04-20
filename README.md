# viz

High-performance C++ face-tracking pipeline for generating face-centered video clips.

## Build System
- CMake 3.27+
- Visual Studio 2022 generator presets
- vcpkg manifest mode for dependency resolution

## Key Outputs
- viz executable
- ssidlib shared library
- viz Python extension module (viz.pyd)
- xface Python extension module (xface.pyd)

## Dependency Management
Dependencies are declared in vcpkg manifest mode via [vcpkg.json](vcpkg.json).

Configure presets are defined in [CMakePresets.json](CMakePresets.json).

## Private SimpleAlign
SimpleAlign is private and not distributed with this repository.

- Controlled by `VIZ_ENABLE_SIMPLEALIGN`
- Path controlled by `VIZ_SIMPLEALIGN_DIR`
- Default in presets: disabled

When disabled, xface uses the internal fallback align path.

## Quick Start
See [USAGE.md](USAGE.md) for exact configure/build commands.
See [DEPENDENCIES.md](DEPENDENCIES.md) for dependency inventory and versions.
See [MIGRATION_ISSUES.md](MIGRATION_ISSUES.md) for migration caveats and fixes.
