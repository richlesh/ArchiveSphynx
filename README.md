![ArchiveSphynx icon](cpp/resources/icons/app_icon.png)

# ArchiveSphynx

A cross-platform archive management tool built in C++ with Qt 6 and
[libarchive](https://libarchive.org).

*by Richard Lesh*

---

## Features

- Open and browse ZIP, 7z, RAR, JAR, TAR (.gz, .bz2, .xz, .zst), DEB, RPM, DMG,
  and ISO archives, plus single compressed files (.gz, .bz2, .xz, .zst, .lz4,
  .lzma)
- Add files and folders (including by drag and drop), create folders, rename,
  delete and move entries
- Extract everything or just the selected entries
- Read-only mode for formats that cannot be written (RAR, DEB, RPM, DMG, ISO)
- Save As with conversion between the writable formats (ZIP, 7z, JAR, TAR and
  its gzip, bzip2, xz and zstd variants)
- Password-protected ZIP archives (WinZip AES-256), with a password prompt on open
- Split archives (`name.zip.001`, `.002`, ...) at a size you choose; opening the first
  volume reassembles them
- Test archive integrity: per-entry CRC/authentication check and SHA-256, a
  `sha256sum`-compatible manifest, and a manifest verify action
- Clean macOS metadata (`.DS_Store`, `__MACOSX`, `._` files) with one click
- All compression and decompression is done by libarchive, with no external
  tools needed
- Light, Dark and System themes, font size, and highlight colors in Settings
- File associations and document icons for ZIP, 7z and TAR archives
- License key validation (HMAC-SHA256), a donation splash screen, and an About
  window
- Signed and notarized macOS builds, signed Windows installers, and Linux
  `.deb`/`.rpm` packages, built by GitHub Actions

Settings are saved to `~/.config/glowingcat/archivesphynx-settings.json`.

---

## Building

Requirements:

- CMake 3.21 or later
- A C++17 compiler
- Qt 6 (Widgets)
- libarchive

Install the dependencies:

```bash
# macOS (Homebrew)
brew install qt@6 libarchive cmake ninja

# Debian / Ubuntu
sudo apt-get install qt6-base-dev libarchive-dev cmake ninja-build

# Windows: install Qt 6 with the Qt online installer, then libarchive with vcpkg
vcpkg install libarchive:x64-windows
```

The license salt lives in `cpp/src/License.cpp`, which is not in git. Create it
before the first build:

```cpp
#include "License.h"

const QByteArray LICENSE_SALT = "<your salt>";
```

Configure and build (on macOS, Homebrew's libarchive is found automatically):

```bash
cmake -S cpp -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
cmake --build build
```

The app is `build/ArchiveSphynx.app` on macOS and `build/ArchiveSphynx` (or
`ArchiveSphynx.exe`) elsewhere. An archive path can be given on the command
line.

### Command line

```bash
ArchiveSphynx --create out.zip --encrypt --volume-size 100M file1 dir2   # AES-256, split
ArchiveSphynx --test out.zip.001        # verify CRC/auth, print SHA-256 per entry
ArchiveSphynx --manifest out.zip.001    # write out.zip.sha256
ArchiveSphynx --verify out.zip.sha256   # recheck every checksum
```

The password comes from `ARCHIVESPHYNX_PASSWORD` or `--password-stdin`, never from an
argument. Exit code 0 means success, 1 a failed check, 2 a usage error.

### Tests

```bash
ctest --test-dir build --output-on-failure
```

`test_security` (Qt Test) round-trips encryption, splitting, wrong passwords, missing and
corrupt volumes and manifests. `cli_roundtrip` runs the same flow through the command line.
AES encryption needs a libarchive built with a crypto backend (Homebrew's macOS build has one).

---

## Releases

Three GitHub Actions workflows, started by hand with a release tag (for
example `2.3.0`), build and upload the release assets:

| Workflow | Output |
|---|---|
| `build-cpp-mac.yml` | Signed and notarized `.dmg` for Apple Silicon and Intel |
| `build-cpp-windows.yml` | Signed NSIS installer for x64 and ARM64 |
| `build-cpp-linux.yml` | `.deb` and `.rpm` packages |

Each workflow writes `cpp/src/License.cpp` from the `LICENSE_SALT` secret and
sets the version in `cpp/CMakeLists.txt` from the tag.

---

## Project Structure

```
ArchiveSphynx/
├── cpp/
│   ├── CMakeLists.txt       # Build definition
│   ├── CMakePresets.json    # Debug and Release presets
│   ├── Info.plist.in        # macOS bundle metadata and file types
│   ├── src/                 # C++ sources (MainWindow, ArchiveManager, ArchiveSecurity, dialogs…)
│   ├── tests/               # Qt Test and CLI round-trip tests
│   ├── ui/                  # Qt Designer forms
│   └── resources/           # Icons, Qt resource file, .desktop and MIME files
├── .github/workflows/       # Release builds for macOS, Windows and Linux
├── UserGuide.textbundle/    # User guide (text.md + screenshots)
└── LICENSE
```

---

## License Key

Generate a license key for a user (the script is kept locally, not in git):

```bash
python3 generate_license_key.py user@example.com
```

---

## License

GNU General Public License v3.0. See [LICENSE](LICENSE) for details.

© 2026 Richard Lesh
