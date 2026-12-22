# ArchiveSphynx — Project Structure

## Directory Layout
```
ArchiveSphynx/
├── cpp/
│   ├── CMakeLists.txt         # Build definition (version lives here)
│   ├── CMakePresets.json      # Debug / Release presets
│   ├── Info.plist.in          # macOS bundle metadata and document types
│   ├── src/                   # C++ sources and headers
│   ├── ui/                    # Qt Designer forms (.ui)
│   └── resources/             # Icons, resources.qrc, .desktop, MIME XML, app_icon.rc
├── .github/workflows/         # build-cpp-{mac,windows,linux}.yml release builds
├── UserGuide.textbundle/       # User guide (text.md + assets/)
└── README.md
```

## Core Components (cpp/src)
- `main.cpp` — `Application` (handles macOS FileOpen events), theme, splash, main window
- `MainWindow` — toolbar, menus, archive tree, all user actions
- `ArchiveManager` — libarchive reading/writing, entry list, read-only detection
- `ArchiveTreeView` — QTreeView with internal drag-to-move
- `Settings` — JSON settings file load/save
- `SettingsDialog`, `LicenseDialog`, `AboutDialog`, `SplashScreen` — dialogs
- `LicenseValidator` + `License.h` — HMAC-SHA256 key check; `License.cpp`
  (salt) is generated, never committed
- `BouncingProgressBar`, `Utilities` — helpers

## Patterns
- Dialogs are singletons owned by `MainWindow`; reopening calls `activateWindow()`
- Opening an archive when one is already shown opens a new `MainWindow`
- UI forms are compiled by CMake AUTOUIC from `cpp/ui`
