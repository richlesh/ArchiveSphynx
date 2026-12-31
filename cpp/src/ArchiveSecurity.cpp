// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#include "ArchiveSecurity.h"

#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <archive.h>
#include <archive_entry.h>

#ifdef Q_OS_UNIX
#include <sys/mman.h>
#endif

namespace ArchiveSecurity {

static const qint64 kChunk = 1 << 20;

void secureWipe(void *p, size_t n) {
  volatile unsigned char *v = static_cast<volatile unsigned char *>(p);
  while (n--) *v++ = 0;
}

void secureWipe(QByteArray &ba) {
  if (!ba.isEmpty()) secureWipe(ba.data(), size_t(ba.size()));
  ba.clear();
}

void SecureBytes::assign(const QByteArray &d) {
  clear();
  m_data = QByteArray(d.constData(), d.size()); // deep copy so the source can be wiped independently
  m_data.detach();
#ifdef Q_OS_UNIX
  if (!m_data.isEmpty()) mlock(m_data.constData(), size_t(m_data.size())); // best effort
#endif
}

void SecureBytes::set(const QString &s) {
  QByteArray utf8 = s.toUtf8();
  assign(utf8);
  secureWipe(utf8);
}

void SecureBytes::clear() {
  if (!m_data.isEmpty()) {
    secureWipe(m_data.data(), size_t(m_data.size()));
#ifdef Q_OS_UNIX
    munlock(m_data.constData(), size_t(m_data.size()));
#endif
  }
  m_data.clear();
}

// ---------------------------------------------------------------- volumes

static const QRegularExpression &volumeRe() {
  static const QRegularExpression re(QStringLiteral("^(.*)\\.(\\d{3})$"));
  return re;
}

bool isVolumeName(const QString &path) { return volumeRe().match(path).hasMatch(); }

QStringList findVolumes(const QString &path, ErrorKind *kind, QString *error) {
  auto fail = [&](ErrorKind k, const QString &msg) {
    if (kind) *kind = k;
    if (error) *error = msg;
    return QStringList();
  };
  auto m = volumeRe().match(path);
  if (!m.hasMatch()) return fail(ErrorKind::Other, QObject::tr("%1 is not a split volume.").arg(path));
  const QString base = m.captured(1);
  auto volName = [&](int n) { return QStringLiteral("%1.%2").arg(base).arg(n, 3, 10, QLatin1Char('0')); };

  QStringList vols;
  for (int n = 1; QFileInfo::exists(volName(n)); ++n) vols << volName(n);
  if (vols.isEmpty())
    return fail(ErrorKind::MissingVolume, QObject::tr("Volume %1 is missing.").arg(QFileInfo(volName(1)).fileName()));

  // Any later-numbered volume present after a gap means a middle volume is missing.
  QFileInfo bi(base);
  const QStringList siblings = bi.dir().entryList({bi.fileName() + ".???"}, QDir::Files);
  for (const QString &s : siblings) {
    auto sm = volumeRe().match(s);
    if (!sm.hasMatch()) continue;
    int n = sm.captured(2).toInt();
    if (n > vols.size())
      return fail(ErrorKind::MissingVolume,
                  QObject::tr("Volume %1 is missing (found %2 but not all volumes before it).")
                    .arg(QFileInfo(volName(vols.size() + 1)).fileName(), s));
  }
  // The given path must be part of the contiguous set.
  if (!vols.contains(path) && QFileInfo::exists(path))
    return fail(ErrorKind::MissingVolume, QObject::tr("Volume %1 is missing.").arg(QFileInfo(volName(vols.size() + 1)).fileName()));
  if (kind) *kind = ErrorKind::None;
  return vols;
}

bool splitFile(const QString &src, qint64 volumeSize, QStringList *volumes, QString *error) {
  if (volumeSize <= 0) { if (error) *error = QObject::tr("Invalid volume size."); return false; }
  QFile in(src);
  if (!in.open(QIODevice::ReadOnly)) { if (error) *error = QObject::tr("Cannot read %1").arg(src); return false; }
  QStringList made;
  auto cleanup = [&]() { for (const QString &v : made) QFile::remove(v); };
  int n = 0;
  QByteArray buf;
  while (!in.atEnd()) {
    if (++n > 999) { cleanup(); if (error) *error = QObject::tr("Too many volumes (maximum 999). Use a larger volume size."); return false; }
    QString vol = QStringLiteral("%1.%2").arg(src).arg(n, 3, 10, QLatin1Char('0'));
    QFile out(vol);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) { cleanup(); if (error) *error = QObject::tr("Cannot write %1").arg(vol); return false; }
    made << vol;
    qint64 left = volumeSize;
    while (left > 0 && !in.atEnd()) {
      buf = in.read(qMin(left, kChunk));
      if (buf.isEmpty()) break;
      if (out.write(buf) != buf.size()) { out.close(); cleanup(); if (error) *error = QObject::tr("Write failed (disk full?): %1").arg(vol); return false; }
      left -= buf.size();
    }
    if (!out.flush()) { cleanup(); if (error) *error = QObject::tr("Write failed (disk full?): %1").arg(vol); return false; }
  }
  in.close();
  if (made.isEmpty()) { // empty source: still produce one volume
    QFile out(src + ".001");
    if (!out.open(QIODevice::WriteOnly)) { if (error) *error = QObject::tr("Cannot write %1").arg(out.fileName()); return false; }
    made << out.fileName();
  }
  QFile::remove(src);
  if (volumes) *volumes = made;
  return true;
}

bool joinVolumes(const QStringList &volumes, const QString &dest, QString *error) {
  QFile out(dest);
  if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) { if (error) *error = QObject::tr("Cannot write %1").arg(dest); return false; }
  for (const QString &v : volumes) {
    QFile in(v);
    if (!in.open(QIODevice::ReadOnly)) { if (error) *error = QObject::tr("Cannot read volume %1").arg(QFileInfo(v).fileName()); return false; }
    while (!in.atEnd()) {
      QByteArray b = in.read(kChunk);
      if (b.isEmpty() && in.error() != QFileDevice::NoError) { if (error) *error = QObject::tr("Read error in volume %1").arg(QFileInfo(v).fileName()); return false; }
      if (out.write(b) != b.size()) { if (error) *error = QObject::tr("Write failed (disk full?)"); return false; }
    }
  }
  return out.flush();
}

ArchiveSource::ArchiveSource(const QString &path) {
  if (!isVolumeName(path)) {
    m_readable = path;
    if (!QFileInfo::exists(path)) { m_kind = ErrorKind::Other; m_error = QObject::tr("File not found: %1").arg(path); }
    return;
  }
  m_volumes = findVolumes(path, &m_kind, &m_error);
  if (m_volumes.isEmpty()) return;
  QString base = volumeRe().match(m_volumes.first()).captured(1);
  m_tmp = std::make_unique<QTemporaryDir>();
  if (!m_tmp->isValid()) { m_kind = ErrorKind::Other; m_error = QObject::tr("Cannot create a temporary folder to join volumes."); m_volumes.clear(); return; }
  m_readable = m_tmp->filePath(QFileInfo(base).fileName());
  if (!joinVolumes(m_volumes, m_readable, &m_error)) { m_kind = ErrorKind::Other; m_volumes.clear(); m_readable.clear(); }
}

// ---------------------------------------------------------------- hashing / reading

QString sha256File(const QString &path, QString *error) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { if (error) *error = QObject::tr("Cannot read %1").arg(path); return QString(); }
  QCryptographicHash h(QCryptographicHash::Sha256);
  if (!h.addData(&f)) { if (error) *error = QObject::tr("Read error: %1").arg(path); return QString(); }
  return QString::fromLatin1(h.result().toHex());
}

int openReader(struct archive *a, const QString &path, const SecureBytes &passphrase) {
  archive_read_support_filter_all(a);
  archive_read_support_format_all(a);
  archive_read_set_format_option(a, "zip", "mac-ext", nullptr);
  if (!passphrase.isEmpty()) archive_read_add_passphrase(a, passphrase.constData());
  return archive_read_open_filename(a, path.toUtf8().constData(), 10240);
}

ErrorKind classifyError(const QString &message) {
  const QString m = message.toLower();
  if (m.contains("passphrase required") || m.contains("passphrase is required")) return ErrorKind::PasswordRequired;
  if (m.contains("incorrect passphrase") || m.contains("wrong passphrase")) return ErrorKind::WrongPassword;
  if (m.contains("crc") || m.contains("hmac") || m.contains("authentication") || m.contains("truncated") ||
      m.contains("checksum") || m.contains("bad ") || m.contains("corrupt") || m.contains("unexpected end") ||
      m.contains("invalid") || m.contains("malformed") || m.contains("premature") || m.contains("unrecognized") )
    return ErrorKind::Corrupt;
  return ErrorKind::Other;
}

QString friendlyError(ErrorKind kind, const QString &detail) {
  switch (kind) {
    case ErrorKind::PasswordRequired: return QObject::tr("This archive is encrypted. A password is required.");
    case ErrorKind::WrongPassword: return QObject::tr("The password is incorrect.");
    case ErrorKind::MissingVolume: return detail;
    case ErrorKind::Corrupt: return QObject::tr("The archive is damaged or incomplete: %1").arg(detail);
    default: return detail;
  }
}

// ---------------------------------------------------------------- integrity

int TestReport::failedCount() const {
  int n = 0;
  for (const auto &e : entries) if (!e.ok) ++n;
  return n;
}

TestReport testArchive(const QString &path, const SecureBytes &passphrase, const ProgressFn &progress) {
  TestReport rep;
  ArchiveSource src(path);
  if (!src.ok()) { rep.kind = src.errorKind(); rep.error = src.error(); return rep; }
  rep.volumes = src.isSplit() ? src.volumes() : QStringList{path};

  struct archive *a = archive_read_new();
  if (openReader(a, src.readablePath(), passphrase) != ARCHIVE_OK) {
    QString msg = QString::fromUtf8(archive_error_string(a));
    rep.kind = classifyError(msg);
    if (rep.kind == ErrorKind::Other) rep.kind = ErrorKind::Corrupt;
    rep.error = friendlyError(rep.kind, msg);
    archive_read_free(a);
    return rep;
  }

  QByteArray buf(int(kChunk), 0);
  struct archive_entry *entry = nullptr;
  int idx = 0;
  bool cancelled = false;
  for (;;) {
    int r = archive_read_next_header(a, &entry);
    if (r == ARCHIVE_EOF) break;
    if (r < ARCHIVE_WARN) {
      QString msg = QString::fromUtf8(archive_error_string(a));
      rep.kind = classifyError(msg);
      if (rep.kind == ErrorKind::Other) rep.kind = ErrorKind::Corrupt;
      rep.error = friendlyError(rep.kind, msg);
      break;
    }
    EntryResult er;
    er.path = QString::fromUtf8(archive_entry_pathname(entry));
    er.size = archive_entry_size_is_set(entry) ? archive_entry_size(entry) : 0;
    er.isDirectory = archive_entry_filetype(entry) == AE_IFDIR;
    er.encrypted = archive_entry_is_encrypted(entry) != 0;
    if (!er.isDirectory) {
      QCryptographicHash h(QCryptographicHash::Sha256);
      la_ssize_t n;
      while ((n = archive_read_data(a, buf.data(), size_t(buf.size()))) > 0) h.addData(QByteArrayView(buf.constData(), n));
      if (n < 0) {
        er.ok = false;
        QString msg = QString::fromUtf8(archive_error_string(a));
        ErrorKind k = classifyError(msg);
        er.error = (k == ErrorKind::PasswordRequired || k == ErrorKind::WrongPassword) ? friendlyError(k, msg) : msg;
        if (rep.kind == ErrorKind::None || k == ErrorKind::PasswordRequired || k == ErrorKind::WrongPassword) rep.kind = k;
      } else {
        er.sha256 = QString::fromLatin1(h.result().toHex());
      }
    }
    rep.entries.append(er);
    ++idx;
    if (progress && !progress(idx)) { cancelled = true; rep.error = QObject::tr("Cancelled."); break; }
    if (r == ARCHIVE_FATAL) break;
  }
  archive_read_free(a);

  if (rep.failedCount() > 0 && rep.kind == ErrorKind::None) rep.kind = ErrorKind::Corrupt;
  rep.ok = !cancelled && rep.error.isEmpty() && rep.failedCount() == 0;
  return rep;
}

// ---------------------------------------------------------------- manifest

QString defaultManifestPath(const QString &archivePath) {
  auto m = volumeRe().match(archivePath);
  return (m.hasMatch() ? m.captured(1) : archivePath) + QStringLiteral(".sha256");
}

bool writeManifest(const QString &archivePath, const SecureBytes &passphrase, const QString &manifestPath, QString *error) {
  ArchiveSource src(archivePath);
  if (!src.ok()) { if (error) *error = src.error(); return false; }
  const QStringList files = src.isSplit() ? src.volumes() : QStringList{archivePath};

  QByteArray out = "# ArchiveSphynx SHA-256 manifest. Lines without '#' are checkable with: sha256sum -c\n";
  for (const QString &f : files) {
    QString err;
    QString h = sha256File(f, &err);
    if (h.isEmpty()) { if (error) *error = err; return false; }
    out += h.toLatin1() + "  " + QFileInfo(f).fileName().toUtf8() + "\n";
  }
  TestReport rep = testArchive(archivePath, passphrase);
  if (!rep.ok) {
    if (error) {
      QString why = rep.error;
      if (why.isEmpty()) for (const auto &e : rep.entries) if (!e.ok) { why = e.path + ": " + e.error; break; }
      *error = QObject::tr("Cannot write entry checksums: %1").arg(why);
    }
    return false;
  }
  for (const auto &e : rep.entries)
    if (!e.isDirectory) out += "# entry " + e.sha256.toLatin1() + "  " + e.path.toUtf8() + "\n";

  QFile f(manifestPath);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate) || f.write(out) != out.size()) {
    if (error) *error = QObject::tr("Cannot write %1").arg(manifestPath);
    return false;
  }
  return true;
}

VerifyReport verifyManifest(const QString &manifestPath, const SecureBytes &passphrase) {
  VerifyReport rep;
  QFile f(manifestPath);
  if (!f.open(QIODevice::ReadOnly)) { rep.error = QObject::tr("Cannot read manifest %1").arg(manifestPath); return rep; }
  const QString dir = QFileInfo(manifestPath).absolutePath();
  static const QRegularExpression lineRe(QStringLiteral("^([0-9a-fA-F]{64})  (.+)$"));

  QStringList fileNames;
  QList<QPair<QString, QString>> entryHashes; // path, hash
  QList<QPair<QString, QString>> fileHashes;
  while (!f.atEnd()) {
    QString line = QString::fromUtf8(f.readLine()).trimmed();
    if (line.isEmpty()) continue;
    bool isEntry = line.startsWith(QStringLiteral("# entry "));
    if (line.startsWith('#') && !isEntry) continue;
    auto m = lineRe.match(isEntry ? line.mid(8) : line);
    if (!m.hasMatch()) { rep.error = QObject::tr("Malformed manifest line: %1").arg(line); return rep; }
    (isEntry ? entryHashes : fileHashes).append({m.captured(2), m.captured(1).toLower()});
  }
  if (fileHashes.isEmpty()) { rep.error = QObject::tr("The manifest lists no files."); return rep; }

  bool allOk = true;
  for (const auto &fh : fileHashes) {
    VerifyLine vl;
    vl.name = fh.first;
    QString p = QDir(dir).filePath(fh.first);
    if (!QFileInfo::exists(p)) { vl.detail = QObject::tr("MISSING"); allOk = false; }
    else {
      QString err;
      QString h = sha256File(p, &err);
      vl.ok = (h == fh.second);
      vl.detail = h.isEmpty() ? err : (vl.ok ? QObject::tr("OK") : QObject::tr("MISMATCH (file changed or damaged)"));
      if (!vl.ok) allOk = false;
    }
    rep.lines.append(vl);
  }

  if (!entryHashes.isEmpty()) {
    // Entry hashes are only meaningful if the archive files themselves were found.
    QString first = QDir(dir).filePath(fileHashes.first().first);
    TestReport tr = QFileInfo::exists(first) ? testArchive(first, passphrase) : TestReport();
    if (!QFileInfo::exists(first)) {
      allOk = false;
    } else {
      QHash<QString, QString> got;
      QHash<QString, QString> errs;
      for (const auto &e : tr.entries) { got[e.path] = e.sha256; if (!e.ok) errs[e.path] = e.error; }
      for (const auto &eh : entryHashes) {
        VerifyLine vl;
        vl.name = eh.first;
        vl.isEntry = true;
        if (errs.contains(eh.first)) vl.detail = errs[eh.first];
        else if (!got.contains(eh.first)) vl.detail = QObject::tr("MISSING from archive");
        else { vl.ok = got[eh.first] == eh.second; vl.detail = vl.ok ? QObject::tr("OK") : QObject::tr("MISMATCH"); }
        if (!vl.ok) allOk = false;
        rep.lines.append(vl);
      }
      if (!tr.error.isEmpty()) { rep.error = tr.error; allOk = false; }
    }
  }
  rep.ok = allOk && rep.error.isEmpty();
  return rep;
}

// ---------------------------------------------------------------- writing

bool enableZipEncryption(struct archive *w, const SecureBytes &passphrase, QString *error) {
  if (archive_write_set_options(w, "zip:encryption=aes256") != ARCHIVE_OK) {
    if (error) *error = QObject::tr("AES-256 encryption is not available in this build of libarchive: %1")
                          .arg(QString::fromUtf8(archive_error_string(w)));
    return false;
  }
  if (archive_write_set_passphrase(w, passphrase.constData()) != ARCHIVE_OK) {
    if (error) *error = QString::fromUtf8(archive_error_string(w));
    return false;
  }
  return true;
}

static void addPath(QList<QPair<QString, QString>> &out, const QString &disk, const QString &name) {
  out.append({disk, name});
  QFileInfo fi(disk);
  if (fi.isDir() && !fi.isSymLink()) {
    QDirIterator it(disk, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden, QDirIterator::Subdirectories);
    QDir base(disk);
    while (it.hasNext()) {
      QString p = it.next();
      out.append({p, name + "/" + base.relativeFilePath(p)});
    }
  }
}

bool createZip(const QString &outPath, const QList<QPair<QString, QString>> &files, const SecureBytes &passphrase,
               qint64 volumeSize, QStringList *producedFiles, QString *error) {
  QList<QPair<QString, QString>> all;
  for (const auto &f : files) addPath(all, f.first, f.second);

  struct archive *a = archive_write_new();
  archive_write_set_format_zip(a);
  if (!passphrase.isEmpty() && !enableZipEncryption(a, passphrase, error)) { archive_write_free(a); return false; }
  const QString tmp = outPath + ".tmp";
  if (archive_write_open_filename(a, tmp.toUtf8().constData()) != ARCHIVE_OK) {
    if (error) *error = QString::fromUtf8(archive_error_string(a));
    archive_write_free(a);
    return false;
  }
  QByteArray buf(int(kChunk), 0);
  bool ok = true;
  for (const auto &f : all) {
    QFileInfo fi(f.first);
    struct archive_entry *e = archive_entry_new();
    archive_entry_set_pathname(e, f.second.toUtf8().constData());
    archive_entry_set_mtime(e, fi.lastModified().toSecsSinceEpoch(), 0);
    if (fi.isDir()) {
      archive_entry_set_filetype(e, AE_IFDIR);
      archive_entry_set_perm(e, 0755);
      ok = archive_write_header(a, e) == ARCHIVE_OK;
    } else {
      QFile in(f.first);
      if (!in.open(QIODevice::ReadOnly)) { if (error) *error = QObject::tr("Cannot read %1").arg(f.first); archive_entry_free(e); ok = false; break; }
      archive_entry_set_filetype(e, AE_IFREG);
      archive_entry_set_perm(e, 0644);
      archive_entry_set_size(e, fi.size());
      ok = archive_write_header(a, e) == ARCHIVE_OK;
      while (ok && !in.atEnd()) {
        qint64 n = in.read(buf.data(), buf.size());
        if (n <= 0) break;
        ok = archive_write_data(a, buf.constData(), size_t(n)) == n;
      }
    }
    archive_entry_free(e);
    if (!ok) { if (error) *error = QString::fromUtf8(archive_error_string(a)); break; }
  }
  if (archive_write_close(a) != ARCHIVE_OK && ok) { ok = false; if (error) *error = QString::fromUtf8(archive_error_string(a)); }
  archive_write_free(a);
  if (!ok) { QFile::remove(tmp); return false; }

  QFile::remove(outPath);
  if (!QFile::rename(tmp, outPath)) { if (error) *error = QObject::tr("Cannot write %1").arg(outPath); QFile::remove(tmp); return false; }
  if (volumeSize > 0) return splitFile(outPath, volumeSize, producedFiles, error);
  if (producedFiles) *producedFiles = {outPath};
  return true;
}

qint64 parseSize(const QString &text) {
  static const QRegularExpression re(QStringLiteral("^\\s*(\\d+(?:\\.\\d+)?)\\s*([kKmMgG]?)[bB]?\\s*$"));
  auto m = re.match(text);
  if (!m.hasMatch()) return -1;
  double v = m.captured(1).toDouble();
  QString u = m.captured(2).toLower();
  qint64 mul = u == "k" ? 1024LL : u == "m" ? 1024LL * 1024 : u == "g" ? 1024LL * 1024 * 1024 : 1;
  qint64 r = qint64(v * double(mul));
  return r > 0 ? r : -1;
}

} // namespace ArchiveSecurity
