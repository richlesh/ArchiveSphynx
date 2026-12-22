# ArchiveSphynx — Technology Stack

- **Language**: C++17
- **UI**: Qt 6 Widgets (AUTOMOC, AUTOUIC, AUTORCC)
- **Archives**: libarchive (all formats and compression filters; no external tools)
- **Build**: CMake ≥ 3.21, Ninja recommended

## Dependencies by platform
| Platform | How |
|---|---|
| macOS | `brew install qt@6 libarchive cmake ninja` |
| Debian/Ubuntu | `apt-get install qt6-base-dev libarchive-dev cmake ninja-build` |
| Windows | Qt online installer (MSVC 2022), `vcpkg install libarchive` |

## Build
```bash
cmake -S cpp -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
cmake --build build
```
`cpp/src/License.cpp` must exist first (it holds the license salt; CI writes it
from the `LICENSE_SALT` secret).

## Release workflows (manual, take a release tag)
| Workflow | Output |
|---|---|
| build-cpp-mac.yml | DMG, arm64 + x64, signed and notarized |
| build-cpp-windows.yml | NSIS installer, x64 + arm64, Azure Artifact Signing |
| build-cpp-linux.yml | DEB + RPM |

## Utility
- `generate_license_key.py` — local only (git-ignored), standard library only
