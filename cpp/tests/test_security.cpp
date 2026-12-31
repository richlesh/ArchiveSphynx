// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0
//
// Round-trip tests for encryption, split volumes and integrity checking (no GUI).

#include <QtTest>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "ArchiveSecurity.h"
#include "ArchiveManager.h"

using namespace ArchiveSecurity;

class SecurityTest : public QObject {
  Q_OBJECT

  QTemporaryDir m_dir;
  QString p(const QString &n) const { return m_dir.filePath(n); }

  static QByteArray payload(int size, int seed) {
    QByteArray b(size, 0);
    quint32 x = quint32(seed) * 2654435761u + 1;
    for (int i = 0; i < size; ++i) { x = x * 1664525u + 1013904223u; b[i] = char(x >> 24); } // incompressible
    return b;
  }
  static void write(const QString &path, const QByteArray &d) { QFile f(path); QVERIFY(f.open(QIODevice::WriteOnly)); f.write(d); }
  static QByteArray read(const QString &path) { QFile f(path); f.open(QIODevice::ReadOnly); return f.readAll(); }
  static QString sha(const QByteArray &d) { return QString::fromLatin1(QCryptographicHash::hash(d, QCryptographicHash::Sha256).toHex()); }

  QList<QPair<QString, QString>> sources() {
    write(p("a.bin"), payload(300000, 1));
    write(p("b.txt"), QByteArray("hello world\n").repeated(1000));
    QDir().mkpath(p("tree/sub"));
    write(p("tree/sub/c.bin"), payload(50000, 3));
    return {{p("a.bin"), "a.bin"}, {p("b.txt"), "b.txt"}, {p("tree"), "tree"}};
  }

private slots:
  void initTestCase() { QVERIFY(m_dir.isValid()); }

  void parseSizes() {
    QCOMPARE(parseSize("700"), 700);
    QCOMPARE(parseSize("10K"), 10 * 1024);
    QCOMPARE(parseSize("2mb"), 2 * 1024 * 1024);
    QCOMPARE(parseSize("1G"), 1024LL * 1024 * 1024);
    QCOMPARE(parseSize("x"), -1);
    QCOMPARE(parseSize("0"), -1);
  }

  void plainZipTests() {
    QString err;
    QVERIFY2(createZip(p("plain.zip"), sources(), SecureBytes(), 0, nullptr, &err), qPrintable(err));
    TestReport r = testArchive(p("plain.zip"), SecureBytes());
    QVERIFY2(r.ok, qPrintable(r.error));
    bool found = false;
    for (const auto &e : r.entries)
      if (e.path == "a.bin") { found = true; QCOMPARE(e.sha256, sha(read(p("a.bin")))); }
    QVERIFY(found);
    QVERIFY(r.entries.size() >= 5); // 2 files + tree, tree/sub, c.bin
  }

  void encryptedRoundTrip() {
    SecureBytes pw(QStringLiteral("correct horse \u00e9"));
    QString err;
    QVERIFY2(createZip(p("enc.zip"), sources(), pw, 0, nullptr, &err), qPrintable(err));

    // Ciphertext must not contain the plain text
    QVERIFY(!read(p("enc.zip")).contains("hello world"));

    TestReport ok = testArchive(p("enc.zip"), pw);
    QVERIFY2(ok.ok, qPrintable(ok.error));
    bool sawEncrypted = false;
    for (const auto &e : ok.entries) if (!e.isDirectory) sawEncrypted |= e.encrypted;
    QVERIFY(sawEncrypted);

    TestReport none = testArchive(p("enc.zip"), SecureBytes());
    QVERIFY(!none.ok);
    QCOMPARE(none.kind, ErrorKind::PasswordRequired);

    TestReport wrong = testArchive(p("enc.zip"), SecureBytes(QStringLiteral("wrong")));
    QVERIFY(!wrong.ok);
    QCOMPARE(wrong.kind, ErrorKind::WrongPassword);
  }

  void splitJoinTestVerify() {
    SecureBytes pw(QStringLiteral("s3cret"));
    QStringList vols;
    QString err;
    QVERIFY2(createZip(p("big.zip"), sources(), pw, 100 * 1024, &vols, &err), qPrintable(err));
    QVERIFY(vols.size() >= 4);
    QVERIFY(!QFile::exists(p("big.zip")));
    QCOMPARE(QFileInfo(vols.first()).size(), 100 * 1024);

    // Opening any volume finds the whole set
    QCOMPARE(findVolumes(vols.at(2)).size(), vols.size());

    TestReport r = testArchive(vols.first(), pw);
    QVERIFY2(r.ok, qPrintable(r.error));
    QCOMPARE(r.volumes.size(), vols.size());

    // Manifest: write, verify, then damage one byte of a middle volume
    QString manifest = defaultManifestPath(vols.first());
    QCOMPARE(manifest, p("big.zip.sha256"));
    QVERIFY2(writeManifest(vols.first(), pw, manifest, &err), qPrintable(err));
    VerifyReport v = verifyManifest(manifest, pw);
    QVERIFY2(v.ok, qPrintable(v.error));
    QVERIFY(v.lines.size() > vols.size()); // volumes + entries

    QFile f(vols.at(1));
    QVERIFY(f.open(QIODevice::ReadWrite));
    f.seek(5000);
    QByteArray one = f.read(1);
    f.seek(5000);
    f.write(QByteArray(1, char(one[0] ^ 0x5a)));
    f.close();

    VerifyReport bad = verifyManifest(manifest, pw);
    QVERIFY(!bad.ok);
    int failedFiles = 0;
    for (const auto &l : bad.lines) if (!l.isEntry && !l.ok) ++failedFiles;
    QCOMPARE(failedFiles, 1);

    // The corrupt volume is detected by the archive's own CRC/authentication as well
    TestReport corrupt = testArchive(vols.first(), pw);
    QVERIFY(!corrupt.ok);
    QVERIFY(corrupt.kind == ErrorKind::Corrupt || corrupt.kind == ErrorKind::WrongPassword);
  }

  void missingVolume() {
    QStringList vols;
    QString err;
    QVERIFY2(createZip(p("gap.zip"), sources(), SecureBytes(), 100 * 1024, &vols, &err), qPrintable(err));
    QVERIFY(vols.size() >= 4);
    QVERIFY(QFile::remove(vols.at(1)));
    TestReport r = testArchive(vols.first(), SecureBytes());
    QVERIFY(!r.ok);
    QCOMPARE(r.kind, ErrorKind::MissingVolume);
    QVERIFY2(r.error.contains("gap.zip.002"), qPrintable(r.error));

    // First volume missing
    QVERIFY(QFile::remove(vols.first()));
    ErrorKind k;
    QVERIFY(findVolumes(vols.at(2), &k).isEmpty());
    QCOMPARE(k, ErrorKind::MissingVolume);
  }

  void truncatedVolume() {
    QStringList vols;
    QString err;
    QVERIFY2(createZip(p("trunc.zip"), sources(), SecureBytes(), 100 * 1024, &vols, &err), qPrintable(err));
    QFile f(vols.last());
    QVERIFY(f.open(QIODevice::ReadWrite));
    f.resize(f.size() / 2);
    f.close();
    TestReport r = testArchive(vols.first(), SecureBytes());
    QVERIFY(!r.ok);
  }

  void splitFileMatchesCat() {
    QByteArray d = payload(250000, 9);
    write(p("raw.dat"), d);
    QStringList vols;
    QString err;
    QVERIFY2(splitFile(p("raw.dat"), 100000, &vols, &err), qPrintable(err));
    QCOMPARE(vols.size(), 3);
    QVERIFY(joinVolumes(vols, p("raw.joined"), &err));
    QCOMPARE(read(p("raw.joined")), d);
  }

  void managerOpensEncryptedAndSplit() {
    SecureBytes pw(QStringLiteral("mgr-pass"));
    QStringList vols;
    QString err;
    QVERIFY2(createZip(p("mgr.zip"), sources(), pw, 0, nullptr, &err), qPrintable(err));
    QVERIFY2(createZip(p("mgrs.zip"), sources(), pw, 100 * 1024, &vols, &err), qPrintable(err));

    for (const QString &path : {p("mgr.zip"), vols.first()}) {
      ArchiveManager m;
      QVERIFY(!m.open(path));
      QCOMPARE(m.lastErrorKind(), ErrorKind::PasswordRequired);
      m.setPassphrase(SecureBytes(QStringLiteral("nope")));
      QVERIFY(!m.open(path));
      QCOMPARE(m.lastErrorKind(), ErrorKind::WrongPassword);
      m.setPassphrase(pw);
      QVERIFY2(m.open(path), qPrintable(m.lastError()));
      QVERIFY(m.entries().size() >= 5);
      QCOMPARE(m.isSplit(), path != p("mgr.zip"));
      QCOMPARE(m.isReadOnly(), path != p("mgr.zip"));

      // Extraction round-trips the bytes
      QString out = p(QFileInfo(path).fileName() + "_out");
      QDir().mkpath(out);
      QVERIFY2(m.extractTo(out), qPrintable(m.lastError()));
      QCOMPARE(read(out + "/a.bin"), read(p("a.bin")));
      QCOMPARE(read(out + "/tree/sub/c.bin"), read(p("tree/sub/c.bin")));
    }

    // Missing volume gives a named, specific error
    QVERIFY(QFile::remove(vols.at(1)));
    ArchiveManager m;
    m.setPassphrase(pw);
    QVERIFY(!m.open(vols.first()));
    QCOMPARE(m.lastErrorKind(), ErrorKind::MissingVolume);
    QVERIFY(m.lastError().contains("mgrs.zip.002"));
  }

  void passphraseWiped() {
    QByteArray b("secret");
    secureWipe(b);
    QVERIFY(b.isEmpty());
    char buf[6] = {'s', 'e', 'c', 'r', 'e', 't'};
    secureWipe(buf, sizeof(buf));
    for (char c : buf) QCOMPARE(c, char(0));
  }
};

QTEST_APPLESS_MAIN(SecurityTest)
#include "test_security.moc"
