// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#ifndef SECURITYDIALOGS_H
#define SECURITYDIALOGS_H

#include <QDialog>
#include "ArchiveSecurity.h"

class QCheckBox;
class QLineEdit;
class QDoubleSpinBox;
class QComboBox;
class QLabel;
class QPushButton;

/// Ask for the password of an encrypted archive. `wrong` adds a "password was incorrect" note.
/// The line edit is cleared before returning; the password is returned in locked memory only.
bool promptPassword(QWidget *parent, const QString &archiveName, bool wrong, ArchiveSecurity::SecureBytes *out);

/// Encryption and volume-size options shown when creating (or saving as) an archive.
class SecurityOptionsDialog : public QDialog {
  Q_OBJECT
public:
  /// `zipOnly` is false for formats that cannot be encrypted (7z, tar...): that option is then disabled.
  SecurityOptionsDialog(QWidget *parent, bool encryptionAvailable, bool encryptedNow, qint64 volumeSizeNow);
  ~SecurityOptionsDialog() override;
  ArchiveSecurity::SecureBytes password() const { return m_password; }
  qint64 volumeSize() const { return m_volumeSize; } ///< 0 = single file

private slots:
  void validate();
  void accept() override;

private:
  QCheckBox *m_encrypt = nullptr;
  QLineEdit *m_pw1 = nullptr;
  QLineEdit *m_pw2 = nullptr;
  QCheckBox *m_split = nullptr;
  QDoubleSpinBox *m_size = nullptr;
  QComboBox *m_unit = nullptr;
  QLabel *m_hint = nullptr;
  QPushButton *m_ok = nullptr;
  ArchiveSecurity::SecureBytes m_password;
  qint64 m_volumeSize = 0;
};

/// Per-entry results of an integrity test, with manifest create/verify buttons.
class IntegrityDialog : public QDialog {
  Q_OBJECT
public:
  IntegrityDialog(QWidget *parent, const QString &archivePath, const ArchiveSecurity::TestReport &report,
                  const ArchiveSecurity::SecureBytes &passphrase);

private slots:
  void saveManifest();
  void verifyManifest();

private:
  QString m_archivePath;
  ArchiveSecurity::SecureBytes m_passphrase;
};

#endif // SECURITYDIALOGS_H
