# Usage

## Prerequisites
- Visual Studio 2022
- CMake 3.27+
- vcpkg available via one of:
  - `VCPKG_ROOT` environment variable
  - `./vcpkg` folder in repository root

## Debug Configure and Build
```powershell
cmake --preset windows-vcpkg-debug
cmake --build --preset build-debug
```

## Release Configure and Build
```powershell
cmake --preset windows-vcpkg-release
cmake --build --preset build-release
```

## Fresh Configure (recommended after major dependency changes)
```powershell
cmake --preset windows-vcpkg-debug --fresh
cmake --preset windows-vcpkg-release --fresh
```

## Optional Private SimpleAlign
Enable only when local private sources are available:

```powershell
cmake --preset windows-vcpkg-debug -DVIZ_ENABLE_SIMPLEALIGN=ON -DVIZ_SIMPLEALIGN_DIR="F:/CodeRepo/Bachelor/SimpleAlign"
cmake --build --preset build-debug
```

## Python Module Smoke Test
```powershell
$env:PYTHONPATH = "$(Resolve-Path build/windows-vcpkg-debug/Debug);$(Resolve-Path build/windows-vcpkg-debug/xface/Debug)"
python -c "import viz; import xface; print('ok')"
```

## Notes
- If configure cannot find vcpkg toolchain, set `VCPKG_ROOT`.
- NumPy support in xface is optional; ndarray output is enabled only when NumPy headers are found.
