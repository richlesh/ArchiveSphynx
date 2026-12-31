// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#include "ArchiveCli.h"
#include "ArchiveSecurity.h"

#include <QFileInfo>
#include <QTextStream>
#include <cstdio>
#include <cstdlib>

using namespace ArchiveSecurity;

static const char *kCommands[] = {"--create", "--test", "--manifest", "--verify", "--help"};

bool isCliCommand(const QStringList &args) {
  if (args.isEmpty()) return false;
  for (const char *c : kCommands) if (args.first() == QLatin1String(c)) return true;
  return false;
}

static void usage(QTextStream &out) {
  out << "Usage:\n"
         "  ArchiveSphynx --create OUT.zip [--encrypt] [--volume-size 10M] FILE...   create a ZIP (AES-256 with --encrypt)\n"
         "  ArchiveSphynx --test ARCHIVE         read every entry, verify CRC/authentication, print SHA-256 per entry\n"
         "  ArchiveSphynx --manifest ARCHIVE     write ARCHIVE.sha256 (volume and entry checksums)\n"
         "  ArchiveSphynx --verify MANIFEST      check every checksum listed in the manifest\n"
         "ARCHIVE may be the first volume (name.zip.001) of a split archive.\n"
         "Passwords are read from the ARCHIVESPHYNX_PASSWORD environment variable, or from the first\n"
         "line of standard input with --password-stdin. They are never accepted as arguments.\n"
         "Exit codes: 0 success, 1 integrity/verification failure, 2 usage or other error.\n";
}

static SecureBytes readPassword(bool fromStdin) {
  SecureBytes pw;
  if (fromStdin) {
    char line[1024];
    if (std::fgets(line, sizeof(line), stdin)) {
      QByteArray b(line);
      while (b.endsWith('\n') || b.endsWith('\r')) b.chop(1);
      pw.set(QString::fromUtf8(b));
      secureWipe(b);
      secureWipe(line, sizeof(line));
    }
  } else {
    QByteArray env = qgetenv("ARCHIVESPHYNX_PASSWORD");
    if (!env.isEmpty()) pw.set(QString::fromUtf8(env));
    secureWipe(env);
  }
  return pw;
}

int runCli(const QStringList &args) {
  QTextStream out(stdout), err(stderr);
  const QString cmd = args.value(0);
  if (cmd == "--help") { usage(out); return 0; }

  bool encrypt = false, pwStdin = false;
  qint64 volume = 0;
  QStringList pos;
  for (int i = 1; i < args.size(); ++i) {
    const QString &a = args[i];
    if (a == "--encrypt") encrypt = true;
    else if (a == "--password-stdin") pwStdin = true;
    else if (a == "--volume-size" && i + 1 < args.size()) {
      volume = parseSize(args[++i]);
      if (volume <= 0) { err << "Invalid volume size.\n"; return 2; }
    } else pos << a;
  }
  if (pos.isEmpty()) { usage(err); return 2; }
  SecureBytes pw = readPassword(pwStdin);

  if (cmd == "--create") {
    if (pos.size() < 2) { usage(err); return 2; }
    if (encrypt && pw.isEmpty()) { err << "--encrypt needs a password in ARCHIVESPHYNX_PASSWORD or --password-stdin.\n"; return 2; }
    QList<QPair<QString, QString>> files;
    for (int i = 1; i < pos.size(); ++i) files.append({pos[i], QFileInfo(pos[i]).fileName()});
    QStringList made;
    QString e;
    if (!createZip(pos[0], files, encrypt ? pw : SecureBytes(), volume, &made, &e)) { err << "Error: " << e << "\n"; return 2; }
    for (const QString &m : made) out << "Created " << m << "\n";
    return 0;
  }

  if (cmd == "--test") {
    TestReport r = testArchive(pos[0], pw);
    for (const auto &en : r.entries)
      out << (en.ok ? "OK      " : "FAILED  ") << en.path << (en.isDirectory ? "" : "  " + en.sha256) << (en.ok ? "" : "  (" + en.error + ")") << "\n";
    if (!r.error.isEmpty()) out << "Error: " << r.error << "\n";
    out << (r.ok ? "Archive OK: " : "Archive FAILED: ") << r.entries.size() << " entries, " << r.failedCount() << " failed\n";
    return r.ok ? 0 : 1;
  }

  if (cmd == "--manifest") {
    QString e, m = defaultManifestPath(pos[0]);
    if (!writeManifest(pos[0], pw, m, &e)) { err << "Error: " << e << "\n"; return 1; }
    out << "Wrote " << m << "\n";
    return 0;
  }

  // --verify
  VerifyReport v = verifyManifest(pos[0], pw);
  for (const auto &l : v.lines) out << (l.ok ? "OK      " : "FAILED  ") << (l.isEntry ? "entry " : "file  ") << l.name << (l.ok ? "" : "  " + l.detail) << "\n";
  if (!v.error.isEmpty()) out << "Error: " << v.error << "\n";
  out << (v.ok ? "Manifest verified\n" : "Manifest verification FAILED\n");
  return v.ok ? 0 : 1;
}
