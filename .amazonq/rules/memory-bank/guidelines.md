# ArchiveSphynx — Development Guidelines

## Code Style
- 2-space indentation, same-line opening braces
- Every source file starts with the copyright and `License: GPL v3.0` header
- Header guards (`#ifndef FOO_H`), not `#pragma once`
- Classes PascalCase; methods camelCase; members `m_` prefix
- User-visible strings wrapped in `tr()`

## Qt Conventions
- One `.ui` form per dialog in `cpp/ui`, loaded through `Ui::` classes
- Connect signals with the pointer-to-member syntax
- Keep libarchive calls in `ArchiveManager` where possible

## License Key
HMAC-SHA256 of `userName.toLowerCase().trim()` with the salt from `License.cpp`;
first 16 hex characters, uppercased, compared case-insensitively. The salt is a
secret: it lives only in the git-ignored `cpp/src/License.cpp` and the
`LICENSE_SALT` repository secret. Never write it into tracked files.

## Search Exclusions
- Never search build trees (`build*/`, `cpp/build*/`, `cpp/cmake-build-*/`)
