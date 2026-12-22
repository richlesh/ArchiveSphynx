# ArchiveSphynx — Product Overview

## Purpose
ArchiveSphynx is a cross-platform archive manager for Linux, macOS and Windows,
written in C++ with Qt 6 and libarchive. It opens, browses, edits, extracts,
tests and converts archives.

## Version
Set in `cpp/CMakeLists.txt` (`project(ArchiveSphynx VERSION …)`); the release
workflows overwrite it from the release tag.

## Key Features
- Open ZIP, 7z, RAR, JAR, TAR (+ gzip/bzip2/xz/zstd), DEB, RPM, DMG, ISO, and
  single compressed files
- Add, rename, move, delete entries; create folders; extract all or selected
- Read-only mode for RAR, DEB, RPM, DMG, ISO
- Save As with conversion between writable formats
- Test integrity; clean macOS metadata
- Settings: theme, font size, highlight colors
  (`~/.config/glowingcat/archivesphynx-settings.json`)
- HMAC-SHA256 license key, donation splash for unlicensed users, About dialog

## Distribution
Signed and notarized macOS DMGs, signed Windows NSIS installers, Linux DEB and
RPM packages, built by GitHub Actions.
