# viz

High-performance C++ face-tracking pipeline for generating face-centered video clips.
Rewoked from a legacy CMake setup to a modern vcpkg-managed CMake configuration.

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


## Dependencies (vcpkg manifest)

| Dependency | Source | Version observed | Purpose |
|---|---|---|---|
| boost-python | vcpkg | 1.90.0 | Python bindings for viz/xface |
| dlib | vcpkg | 20.0 | Face detection and image utilities |
| opencv4 | vcpkg | 4.12.0 | Video I/O and image processing |
| python3[extensions] | vcpkg | 3.12.13 | Python runtime and development headers |

Version observations come from configure/install output while building with presets on April 20, 2026.

## Additional Runtime/Build Dependencies (transitive)
- openblas 0.3.29
- lapack-reference 3.12.1
- fftw3 3.3.10
- protobuf 6.33.4
- libpng 1.6.55
- libjpeg-turbo 3.1.3
- tiff 4.7.1
- sqlite3 3.52.0

## Private/Non-public Dependencies
- SimpleAlign (private repository, optional)
  - Not installed through vcpkg
  - Only used when `VIZ_ENABLE_SIMPLEALIGN=ON`

## NumPy
NumPy C-API headers are not a vcpkg dependency in this repository.

- If NumPy headers are available in the selected Python environment, xface returns NumPy arrays.
- If not available, xface falls back to a Python-list based return path.
