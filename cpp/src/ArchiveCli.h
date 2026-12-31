// Copyright (c) 2026, Richard Lesh. All Rights Reserved.
// License: GPL v3.0

#ifndef ARCHIVECLI_H
#define ARCHIVECLI_H

#include <QStringList>

/// True if `args` (without the program name) starts with a headless command.
bool isCliCommand(const QStringList &args);

/// Run a headless command and return the process exit code (0 = success, 1 = check failed, 2 = usage/other error).
/// Commands: --create, --test, --manifest, --verify, --help. Passwords come from the
/// ARCHIVESPHYNX_PASSWORD environment variable or, with --password-stdin, the first line of stdin.
int runCli(const QStringList &args);

#endif // ARCHIVECLI_H
