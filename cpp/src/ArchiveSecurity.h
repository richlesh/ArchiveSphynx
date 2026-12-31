// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#ifndef ARCHIVESECURITY_H
#define ARCHIVESECURITY_H

// Encryption, split volumes and integrity checking. Depends only on QtCore and libarchive
// so it can be unit-tested and used by the CLI without any GUI.

#include <QByteArray>
#include <QList>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <functional>
#include <memory>

struct archive;

namespace ArchiveSecurity {

/// Overwrite `n` bytes at `p` in a way the compiler will not optimise away.
void secureWipe(void *p, size_t n);
/// Wipe the contents of a byte array in place and clear it.
void secureWipe(QByteArray &ba);

/// A passphrase buffer that is locked in RAM when the OS allows it and zeroed on destruction.
/// Never written to disk, settings or logs.
class SecureBytes {
public:
  SecureBytes() = default;
  explicit SecureBytes(const QString &s) { set(s); }
  SecureBytes(const SecureBytes &o) { assign(o.m_data); }
  SecureBytes &operator=(const SecureBytes &o) { if (this != &o) assign(o.m_data); return *this; }
  ~SecureBytes() { clear(); }

  void set(const QString &s);
  void clear();
  bool isEmpty() const { return m_data.isEmpty(); }
  /// UTF-8 bytes, NUL terminated. Valid until the next change.
  const char *constData() const { return m_data.constData(); }

private:
  void assign(const QByteArray &d);
  QByteArray m_data;
};

enum class ErrorKind {
  None,
  PasswordRequired, ///< Archive has encrypted entries and no password was given
  WrongPassword,    ///< Password given does not decrypt the entries
  MissingVolume,    ///< A .NNN volume of a split archive is missing
  Corrupt,          ///< CRC/authentication failure or truncated data
  Other
};

// ---------------------------------------------------------------- volumes

/// True if `path` looks like a split volume (`name.zip.001`).
bool isVolumeName(const QString &path);
/// Locate every volume of the split set `path` belongs to. Volumes must be numbered 001..N
/// without gaps. On failure returns an empty list and sets `kind`/`error`.
QStringList findVolumes(const QString &path, ErrorKind *kind = nullptr, QString *error = nullptr);
/// Split `src` into `volumeSize`-byte volumes `src.001`, `src.002`, ... and delete `src`.
bool splitFile(const QString &src, qint64 volumeSize, QStringList *volumes, QString *error);
/// Concatenate `volumes` (in order) into `dest`.
bool joinVolumes(const QStringList &volumes, const QString &dest, QString *error);

/// Resolves a path to a file libarchive can read. For a split archive the volumes are joined
/// into a temporary file that is deleted with this object.
class ArchiveSource {
public:
  explicit ArchiveSource(const QString &path);
  bool ok() const { return m_kind == ErrorKind::None; }
  ErrorKind errorKind() const { return m_kind; }
  QString error() const { return m_error; }
  QString readablePath() const { return m_readable; }
  bool isSplit() const { return !m_volumes.isEmpty(); }
  QStringList volumes() const { return m_volumes; }

private:
  std::unique_ptr<QTemporaryDir> m_tmp;
  QString m_readable;
  QStringList m_volumes;
  ErrorKind m_kind = ErrorKind::None;
  QString m_error;
};

// ---------------------------------------------------------------- hashing / reading

/// SHA-256 of a file as lower-case hex; empty string with `error` set on failure.
QString sha256File(const QString &path, QString *error = nullptr);
/// Open `path` for reading with all formats/filters and, if not empty, the passphrase.
/// Returns libarchive's result code (ARCHIVE_OK on success).
int openReader(struct archive *a, const QString &path, const SecureBytes &passphrase);
/// Classify a libarchive error string.
ErrorKind classifyError(const QString &message);
/// A user-facing sentence for an error.
QString friendlyError(ErrorKind kind, const QString &detail);

// ---------------------------------------------------------------- integrity

struct EntryResult {
  QString path;
  qint64 size = 0;
  bool isDirectory = false;
  bool encrypted = false;
  bool ok = true;
  QString error;
  QString sha256; ///< of the uncompressed data (empty for directories and failed entries)
};

struct TestReport {
  bool ok = false;
  ErrorKind kind = ErrorKind::None;
  QString error; ///< archive-level error (open failure, truncation, missing volume)
  QStringList volumes;
  QList<EntryResult> entries;
  int failedCount() const;
};

/// Called after each entry with (index, total entries or -1). Return false to cancel.
using ProgressFn = std::function<bool(int)>;

/// Read every entry end to end. libarchive verifies the ZIP CRC-32 and the AES authentication
/// code; a SHA-256 of each entry's data is computed as well. `path` may be the first volume.
TestReport testArchive(const QString &path, const SecureBytes &passphrase, const ProgressFn &progress = nullptr);

// ---------------------------------------------------------------- manifest

/// Default manifest path: `<archive>.sha256` (for `x.zip.001` it is `x.zip.sha256`).
QString defaultManifestPath(const QString &archivePath);
/// Write a sha256sum-compatible manifest: one line per archive file/volume, then `# entry`
/// comment lines with the SHA-256 of each entry. Entry hashes need the password if encrypted.
bool writeManifest(const QString &archivePath, const SecureBytes &passphrase, const QString &manifestPath, QString *error);

struct VerifyLine {
  QString name;      ///< file name or entry path
  bool isEntry = false;
  bool ok = false;
  QString detail;    ///< "OK", "MISMATCH", "MISSING", ...
};
struct VerifyReport {
  bool ok = false;
  QString error;
  QList<VerifyLine> lines;
};
/// Recompute every hash listed in the manifest. Files are resolved relative to the manifest.
VerifyReport verifyManifest(const QString &manifestPath, const SecureBytes &passphrase);

// ---------------------------------------------------------------- writing

/// Switch a ZIP writer to WinZip AES-256 with the given passphrase. Call after set_format_zip,
/// before open. Returns false with `error` set if libarchive lacks AES support.
bool enableZipEncryption(struct archive *writer, const SecureBytes &passphrase, QString *error);

/// Create a ZIP from (diskPath, entryName) pairs; directories are added recursively.
/// Encrypted when `passphrase` is not empty; split when `volumeSize` > 0.
bool createZip(const QString &outPath, const QList<QPair<QString, QString>> &files, const SecureBytes &passphrase,
               qint64 volumeSize, QStringList *producedFiles, QString *error);

/// Parse "700", "10K", "10M", "2G" (also "10MB") to bytes. Returns -1 when invalid.
qint64 parseSize(const QString &text);

} // namespace ArchiveSecurity

#endif // ARCHIVESECURITY_H
