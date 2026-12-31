# PLAN_Security: ArchiveSphynx 2.3.0 (encryption, split volumes, integrity)

## Goal / requirements (verbatim from the user)
Add encrypted archives, split/multi-volume archives, and integrity checking. Choose formats pragmatically with
respect to what libraries the app already uses: e.g. ZIP with AES-256 (WinZip AES) or 7z/other if supported by the
underlying lib; splitting into N-sized volumes (.001/.002 or .z01 style) and reassembly on open; integrity
check/test command that verifies CRC/hash for every entry (and a manifest of SHA-256 checksums for the whole archive,
with a verify action). GUI: password prompt (never logged or stored; secure memory wipe where feasible), encryption
option at create, volume size option at create, a 'Test archive integrity' action with a results dialog; CLI flags if
the app has any. Wrong-password and corrupt-volume handling with clear errors. Add tests (CTest or small scripts)
round-tripping encrypt+split+verify. Bump version to 2.3.0.

## Current state (main @ f413b29, version 2.2.0)
- C++17, Qt 6 Widgets, CMake (cpp/CMakeLists.txt, `project(... VERSION 2.2.0)`), libarchive 3.8 (Homebrew) is the only archive lib.
- Version appears only in cpp/CMakeLists.txt (Info.plist.in and About use the CMake var / APP_VERSION). Workflow files mention
  `2.2.0` only as an example in a description; README mentions `2.2.3` as an example tag.
- ArchiveManager (open/extract/save) + MainWindow (~1700 lines; saveArchive, saveArchiveAs, extractArchive, testIntegrity each
  open libarchive readers/writers directly). No password support anywhere. Existing "Test Integrity" only reports
  pass/fail at first error. Opening a zip reads all entry data (to compute compressed size) so encrypted zips would fail.
- CLI: only `ArchiveSphynx <file>` opens a file. No tests exist. `cpp/src/License.cpp` is gitignored (copy into worktree to build).
- libarchive writes ZIP with `zip:encryption=aes256` (WinZip AES) and reads ZipCrypto/AES with a passphrase. 7z writer has no
  encryption; libarchive has no multi-volume writer.

## Design decisions
- Encryption: ZIP + WinZip AES-256 only (interoperates with 7-Zip, WinZip, Keka). 7z/tar create-with-password is disabled in UI
  (offered only for .zip). Alternative (7z AES) is not writable via libarchive; shelling out to 7z rejected (README: no external tools).
- Splitting: byte-level split of the finished archive into `name.zip.001`, `.002`, ... (same convention as 7-Zip/HJSplit, joinable with
  `cat`). True `.z01` split-ZIP needs offset rewriting that libarchive lacks; rejected. On open, `.001` (or any `.NNN`) volume is
  located, contiguous numbering checked (missing volume => clear error), volumes are joined into a temp file (removed on close)
  and read by libarchive. Split archives are read-only in the GUI (Save As merges to a single file).
- Integrity: `ArchiveSecurity::testArchive` reads every entry through libarchive (which verifies ZIP CRC32 and AES auth) and also
  computes SHA-256 per entry. Manifest `<archive>.sha256` is sha256sum-compatible: one line per volume/file, plus `# entry` comment
  lines with per-entry SHA-256 (comments ignored by `sha256sum -c`). Verify action recomputes both and reports mismatches / missing volumes.
- Passwords: held only in a zeroed-on-destruction `SecureBytes` buffer (mlock where available); never written to Settings/logs/
  argv. CLI takes the password from env `ARCHIVESPHYNX_PASSWORD` or `--password-stdin`.
- Core logic lives in a Qt-Core-only static lib (ArchiveSecurity.{h,cpp}) so it is unit-tested without GUI; GUI dialogs call it.
- CLI: `ArchiveSphynx --create OUT.zip [--encrypt] [--volume-size 10M] FILES...`, `--test ARCHIVE`, `--manifest ARCHIVE`, `--verify ARCHIVE`
  run headless (QCoreApplication) before any GUI is created.

## Tasks
- [x] 0 PLAN committed; worktree builds baseline
- [x] 1 ArchiveSecurity core (SecureBytes, volumes find/split/join, testArchive, manifest write/verify, createZip)
- [x] 2 CMake: core static lib, QtTest tests, ctest registration
- [x] 3 ArchiveManager: passphrase, open error codes (PasswordRequired/WrongPassword/MissingVolume/Corrupt), split-aware open/close
- [x] 4 MainWindow: password prompt on open, create options dialog (encrypt, volume size), apply in Save/Save As, read paths use passphrase + joined file
- [x] 5 Integrity results dialog (per-entry table, manifest create/verify), replace testIntegrity messagebox
- [x] 6 CLI mode
- [x] 7 Tests: QtTest round trip (encrypt+split+join+test+manifest), wrong password, corrupt/missing volume, CLI ctest script
- [x] 8 Docs: README + UserGuide text.md
- [x] 9 Version bump 2.3.0 (own commit)
- [x] 10 Final: copy PLAN back, remove worktree

## Verification
`cmake -S cpp -B build && cmake --build build && ctest --test-dir build --output-on-failure`; manual cross-check with `7z t -pPW` on a created
archive and `cat x.zip.00* | 7z t`. GUI paths are compile-checked only (no GUI session run).

## Risks
- libarchive build must have AES support (macOS CommonCrypto OK; Linux needs nettle/openssl in libarchive; Windows vcpkg varies):
  creation reports a clear error if `archive_write_set_options` rejects encryption.
- Large split archives joined to a temp file need free disk space equal to archive size.
- MainWindow save code is duplicated (saveArchive/saveArchiveAs); changes are kept minimal to avoid regressions.
- Opening encrypted zips: header listing works without password; size scan must be skipped/deferred.

## Restart notes
- Main checkout: /Users/rich/Development/Glowing Cat Projects/ArchiveSphynx (branch main, untouched except this file)
- Worktree: $KIROCREW_SCRATCH/as-230 (= /Users/rich/.kiro/crew/scratch/8c91e018/as-230), branch `2.3.0`, base main f413b29.
- Needs `cpp/src/License.cpp` copied from main checkout (gitignored).
- Build: `cmake -S cpp -B build -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"` then `cmake --build build`; tests: `ctest --test-dir build`.

## Outcome
- Done: all tasks above. `ctest` 2/2 pass (security_core: 8 QtTest cases incl. ArchiveManager open flow; cli_roundtrip). Interop checked by hand:
  `cat o.zip.00* | 7z t -p...` OK, method "AES-256 Deflate"; manifest lines pass `shasum -a 256 -c`.
- NOT run: GUI dialogs and the MainWindow save/extract paths (compile-checked only; no interactive session). Linux/Windows builds untested
  (needs libarchive with crypto backend). True `.z01` split-ZIP not implemented (byte-split `.001` only). Split archives are read-only in the GUI.
- Also fixed: copy-through save/extract used to ignore read errors and could write truncated data; now aborts and leaves the original untouched.
- Review: Qt6::Test is optional in CMake; test dir uses TMPDIR (set to scratch when running tests).
