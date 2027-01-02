// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#include "SecurityDialogs.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTreeWidget>
#include <QVBoxLayout>

using namespace ArchiveSecurity;

bool promptPassword(QWidget *parent, const QString &archiveName, bool wrong, SecureBytes *out) {
  QDialog dlg(parent);
  dlg.setWindowTitle(QObject::tr("Password Required"));
  auto *lay = new QVBoxLayout(&dlg);
  auto *msg = new QLabel(QObject::tr("\"%1\" is encrypted. Enter the password to open it.").arg(archiveName));
  msg->setWordWrap(true);
  lay->addWidget(msg);
  if (wrong) {
    auto *err = new QLabel(QObject::tr("The password was incorrect. Try again."));
    err->setStyleSheet("color: #c0392b;");
    lay->addWidget(err);
  }
  auto *edit = new QLineEdit;
  edit->setEchoMode(QLineEdit::Password);
  edit->setPlaceholderText(QObject::tr("Password"));
  lay->addWidget(edit);
  auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
  QObject::connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
  QObject::connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  lay->addWidget(buttons);
  dlg.setMinimumWidth(380);

  bool ok = dlg.exec() == QDialog::Accepted && !edit->text().isEmpty();
  if (ok) out->set(edit->text());
  edit->clear();
  return ok;
}

// ---------------------------------------------------------------- options

SecurityOptionsDialog::SecurityOptionsDialog(QWidget *parent, bool encryptionAvailable, bool encryptedNow, qint64 volumeSizeNow)
    : QDialog(parent) {
  setWindowTitle(tr("Security and Volume Options"));
  auto *lay = new QVBoxLayout(this);

  m_encrypt = new QCheckBox(tr("Encrypt with a password (AES-256)"));
  m_encrypt->setEnabled(encryptionAvailable);
  m_encrypt->setChecked(encryptionAvailable && encryptedNow);
  if (!encryptionAvailable) m_encrypt->setToolTip(tr("Encryption is available for ZIP archives only."));
  lay->addWidget(m_encrypt);

  auto *form = new QFormLayout;
  m_pw1 = new QLineEdit; m_pw1->setEchoMode(QLineEdit::Password); m_pw1->setPlaceholderText(tr("Password"));
  m_pw2 = new QLineEdit; m_pw2->setEchoMode(QLineEdit::Password); m_pw2->setPlaceholderText(tr("Confirm password"));
  form->addRow(tr("Password:"), m_pw1);
  form->addRow(tr("Confirm:"), m_pw2);
  form->setContentsMargins(0, 0, 0, 0);
  auto *pwBox = new QWidget;
  pwBox->setLayout(form);
  lay->addWidget(pwBox);
  // Only ZIP can be encrypted: for other formats the password controls are not shown at all.
  if (!encryptionAvailable) {
    m_encrypt->setVisible(false);
    pwBox->setVisible(false);
    setWindowTitle(tr("Volume Options"));
  }

  m_split = new QCheckBox(tr("Split into volumes (.001, .002, …)"));
  lay->addWidget(m_split);
  auto *row = new QHBoxLayout;
  m_size = new QDoubleSpinBox; m_size->setDecimals(1); m_size->setRange(0.1, 100000.0); m_size->setValue(100.0);
  m_unit = new QComboBox; m_unit->addItems({tr("MB"), tr("GB"), tr("KB")});
  row->addWidget(new QLabel(tr("Volume size:")));
  row->addWidget(m_size);
  row->addWidget(m_unit);
  row->addStretch();
  lay->addLayout(row);
  if (volumeSizeNow > 0) {
    m_split->setChecked(true);
    if (volumeSizeNow % (1024LL * 1024 * 1024) == 0) { m_unit->setCurrentIndex(1); m_size->setValue(double(volumeSizeNow >> 30)); }
    else m_size->setValue(double(volumeSizeNow) / (1024.0 * 1024.0));
  }

  m_hint = new QLabel;
  m_hint->setWordWrap(true);
  m_hint->setStyleSheet("color: #c0392b;");
  lay->addWidget(m_hint);
  QString noteText = tr("Split archives are opened by selecting the first volume (.001). Keep all volumes together.");
  if (encryptionAvailable)
    noteText += tr(" The password is not stored anywhere; if you lose it the data cannot be recovered.");
  auto *note = new QLabel(noteText);
  note->setWordWrap(true);
  lay->addWidget(note);

  auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
  m_ok = buttons->button(QDialogButtonBox::Ok);
  connect(buttons, &QDialogButtonBox::accepted, this, &SecurityOptionsDialog::accept);
  connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
  lay->addWidget(buttons);

  for (auto *w : {static_cast<QWidget *>(m_encrypt), static_cast<QWidget *>(m_split)})
    connect(qobject_cast<QCheckBox *>(w), &QCheckBox::toggled, this, &SecurityOptionsDialog::validate);
  connect(m_pw1, &QLineEdit::textChanged, this, &SecurityOptionsDialog::validate);
  connect(m_pw2, &QLineEdit::textChanged, this, &SecurityOptionsDialog::validate);
  setMinimumWidth(420);
  validate();
}

SecurityOptionsDialog::~SecurityOptionsDialog() {
  m_pw1->clear();
  m_pw2->clear();
}

void SecurityOptionsDialog::validate() {
  const bool enc = m_encrypt->isChecked();
  m_pw1->setEnabled(enc);
  m_pw2->setEnabled(enc);
  m_size->setEnabled(m_split->isChecked());
  m_unit->setEnabled(m_split->isChecked());
  QString problem;
  if (enc && m_pw1->text().isEmpty()) problem = tr("Enter a password.");
  else if (enc && m_pw1->text() != m_pw2->text()) problem = tr("The passwords do not match.");
  m_hint->setText(problem);
  m_ok->setEnabled(problem.isEmpty());
}

void SecurityOptionsDialog::accept() {
  m_password.clear();
  if (m_encrypt->isChecked()) m_password.set(m_pw1->text());
  m_pw1->clear();
  m_pw2->clear();
  m_volumeSize = 0;
  if (m_split->isChecked()) {
    double mul = m_unit->currentIndex() == 1 ? 1024.0 * 1024 * 1024 : m_unit->currentIndex() == 2 ? 1024.0 : 1024.0 * 1024;
    m_volumeSize = qint64(m_size->value() * mul);
  }
  QDialog::accept();
}

// ---------------------------------------------------------------- results

IntegrityDialog::IntegrityDialog(QWidget *parent, const QString &archivePath, const TestReport &rep, const SecureBytes &passphrase)
    : QDialog(parent), m_archivePath(archivePath), m_passphrase(passphrase) {
  setWindowTitle(tr("Test Integrity"));
  resize(760, 420);
  auto *lay = new QVBoxLayout(this);

  QString summary;
  if (rep.ok)
    summary = tr("All %1 entries passed the integrity check (CRC and, for encrypted entries, authentication).").arg(rep.entries.size());
  else if (!rep.error.isEmpty())
    summary = tr("Integrity check FAILED: %1").arg(rep.error);
  else
    summary = tr("Integrity check FAILED: %1 of %2 entries are damaged.").arg(rep.failedCount()).arg(rep.entries.size());
  auto *head = new QLabel(summary);
  head->setWordWrap(true);
  QFont f = head->font(); f.setBold(true); head->setFont(f);
  head->setStyleSheet(rep.ok ? "color: #1e8449;" : "color: #c0392b;");
  lay->addWidget(head);

  if (rep.volumes.size() > 1)
    lay->addWidget(new QLabel(tr("Split archive: %1 volumes").arg(rep.volumes.size())));

  auto *tree = new QTreeWidget;
  tree->setRootIsDecorated(false);
  tree->setColumnCount(4);
  tree->setHeaderLabels({tr("Entry"), tr("Status"), tr("Encrypted"), tr("SHA-256")});
  for (const auto &e : rep.entries) {
    auto *it = new QTreeWidgetItem(tree, {e.path, e.ok ? tr("OK") : tr("FAILED: %1").arg(e.error),
                                           e.encrypted ? tr("Yes") : QString(), e.sha256});
    if (!e.ok) for (int c = 0; c < 4; ++c) it->setForeground(c, QColor("#c0392b"));
  }
  tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
  tree->header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
  lay->addWidget(tree, 1);

  auto *row = new QHBoxLayout;
  auto *save = new QPushButton(tr("Save SHA-256 Manifest…"));
  auto *verify = new QPushButton(tr("Verify Manifest…"));
  save->setEnabled(rep.ok);
  connect(save, &QPushButton::clicked, this, &IntegrityDialog::saveManifest);
  connect(verify, &QPushButton::clicked, this, &IntegrityDialog::verifyManifest);
  auto *close = new QPushButton(tr("Close"));
  close->setDefault(true);
  connect(close, &QPushButton::clicked, this, &QDialog::accept);
  row->addWidget(save);
  row->addWidget(verify);
  row->addStretch();
  row->addWidget(close);
  lay->addLayout(row);
}

void IntegrityDialog::saveManifest() {
  QString path = QFileDialog::getSaveFileName(this, tr("Save SHA-256 Manifest"), defaultManifestPath(m_archivePath),
                                              tr("SHA-256 manifest (*.sha256)"));
  if (path.isEmpty()) return;
  QString err;
  QApplication::setOverrideCursor(Qt::WaitCursor);
  bool ok = writeManifest(m_archivePath, m_passphrase, path, &err);
  QApplication::restoreOverrideCursor();
  if (ok) QMessageBox::information(this, tr("Manifest Saved"), tr("Wrote %1").arg(path));
  else QMessageBox::warning(this, tr("Manifest Failed"), err);
}

void IntegrityDialog::verifyManifest() {
  QString path = QFileDialog::getOpenFileName(this, tr("Verify SHA-256 Manifest"), defaultManifestPath(m_archivePath),
                                              tr("SHA-256 manifest (*.sha256);;All files (*)"));
  if (path.isEmpty()) return;
  QApplication::setOverrideCursor(Qt::WaitCursor);
  VerifyReport v = ArchiveSecurity::verifyManifest(path, m_passphrase);
  QApplication::restoreOverrideCursor();
  QStringList lines;
  int bad = 0;
  for (const auto &l : v.lines) {
    if (!l.ok) ++bad;
    lines << QStringLiteral("%1 %2 %3%4").arg(l.ok ? "OK    " : "FAILED", l.isEntry ? "entry" : "file ", l.name, l.ok ? QString() : "  (" + l.detail + ")");
  }
  QMessageBox box(this);
  box.setWindowTitle(tr("Verify Manifest"));
  box.setIcon(v.ok ? QMessageBox::Information : QMessageBox::Warning);
  box.setText(v.ok ? tr("All checksums in the manifest match.")
                   : tr("Verification FAILED: %1").arg(v.error.isEmpty() ? tr("%1 item(s) do not match.").arg(bad) : v.error));
  box.setDetailedText(lines.join('\n'));
  box.exec();
}
