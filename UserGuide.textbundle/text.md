<div style="float: left;margin-right:10pt;">

![](assets/app_icon_256.png){width=256}

</div>

# ArchiveSphynx User Guide

**Version 2.2.3**

ArchiveSphynx is a cross-platform archive manager for Linux, macOS, and Windows. Open and browse ZIP, 7z, RAR, TAR, and many other archive formats. Add, rename, move, and delete entries inside an archive. Extract everything or just the entries you pick, test an archive for damage, and convert between archive formats, all without installing any other tools.

---

<div style="clear: left;">

## Table of Contents

- [Getting Started](#getting-started)
- [Supported Archive Formats](#supported-archive-formats)
- [The Main Window](#the-main-window)
- [Menus](#menus)
- [Features](#features)
  - [Creating a New Archive](#creating-a-new-archive)
  - [Opening an Archive](#opening-an-archive)
  - [Browsing Archive Contents](#browsing-archive-contents)
  - [Selecting Entries](#selecting-entries)
  - [Adding Files and Folders](#adding-files-and-folders)
  - [Creating Folders](#creating-folders)
  - [Renaming Entries](#renaming-entries)
  - [Moving Entries](#moving-entries)
  - [Deleting Entries](#deleting-entries)
  - [Extracting Files](#extracting-files)
  - [Saving Archives](#saving-archives)
  - [Save As and Format Conversion](#save-as-and-format-conversion)
  - [Testing Archive Integrity](#testing-archive-integrity)
  - [Cleaning macOS Metadata](#cleaning-macos-metadata)
  - [Read-Only Archives](#read-only-archives)
  - [Settings](#settings)
  - [The About Window and the Donation Splash Screen](#the-about-window-and-the-donation-splash-screen)
- [Keyboard and Mouse Shortcuts](#keyboard-and-mouse-shortcuts)
- [File Associations and the Command Line](#file-associations-and-the-command-line)
- [AI Assistant](#ai-assistant)
- [File Locations](#file-locations)
- [Platform Support](#platform-support)
- [Privacy and Data Notes](#privacy-and-data-notes)
- [Best Practices](#best-practices)
- [Troubleshooting](#troubleshooting)
- [License Key](#license-key)
- [License](#license)

---

## Getting Started

ArchiveSphynx is installed like any other desktop application. On macOS, drag **ArchiveSphynx** to your **Applications** folder. On Windows, run the installer. On Linux, install the `.deb` or `.rpm` package.

When you start ArchiveSphynx it applies your saved theme, font size, and colors, and then shows an empty main window. If you have not entered a license key, a short donation splash screen appears first (see [The About Window and the Donation Splash Screen](#the-about-window-and-the-donation-splash-screen)).

![Main window with the sample books.zip archive open, folders expanded and one file selected](assets/main_window.png)

*Sample data for this screenshot: open a ZIP archive that contains a few nested folders and about a dozen files, for example a ZIP of a few books from `/Users/Shared/Gutenberg`.*

### Open an Existing Archive

1. Click **Open** in the toolbar, or choose **File > Open Archive...** (**Cmd/Ctrl+O**).
2. Pick an archive file.
3. Browse the contents in the table.
4. Select entries and click **Extract Selected**, or click **Extract All** to extract everything.

You can also drag an archive file from your file manager onto an empty ArchiveSphynx window, or double-click an archive in your file manager if ArchiveSphynx is registered for that type (see [File Associations and the Command Line](#file-associations-and-the-command-line)).

### Create a New Archive

1. Click **New** or choose **File > New Archive** (**Cmd/Ctrl+N**).
2. In the save dialog, choose a file name and an archive type.
3. Click **Add** (or drag files and folders from your file manager onto the window) to put content in the archive.
4. Click **Save** (**Cmd/Ctrl+S**) when finished.

---

## Supported Archive Formats

All reading and writing is done by the built-in libarchive library, so no external programs such as `zip`, `7z`, or `tar` have to be installed.

### Formats You Can Open and Browse

| Format | Extensions in the Open dialog |
|--------|-------------------------------|
| ZIP | `.zip` |
| 7-Zip | `.7z` |
| RAR | `.rar` |
| Java archive | `.jar` |
| TAR | `.tar` |
| TAR + gzip | `.tar.gz`, `.tgz` |
| TAR + bzip2 | `.tar.bz2`, `.tbz` |
| TAR + xz | `.tar.xz`, `.txz` |
| TAR + zstd | `.tar.zst`, `.tzst` |
| Debian package | `.deb` |
| RPM package | `.rpm` |
| macOS disk image | `.dmg` |
| ISO disk image | `.iso` |
| Single compressed file | `.gz`, `.bz2`, `.xz`, `.zst` |

A single compressed file (for example `report.txt.gz`) is shown as an archive with one entry named after the file with the compression extension removed (`report.txt`). ArchiveSphynx can extract it and test it, and you can use **Save As** to put it into a new archive. It cannot be modified in place.

Choose **All Files (\*)** at the bottom of the Open dialog to try a file whose extension is not in the list (for example `.lz4` or `.lzma`). If libarchive recognizes the contents, the file opens.

### Formats You Can Create and Save

| Format | Extension chosen in the New and Save As dialogs |
|--------|--------------------------------------------------|
| ZIP | `.zip` |
| 7-Zip | `.7z` |
| TAR (uncompressed) | `.tar` |
| TAR + gzip | `.tgz` |
| TAR + bzip2 | `.tbz` |
| TAR + xz | `.txz` |
| TAR + zstd | `.tzst` |

An existing `.jar` file can be opened, edited, and saved back as a JAR (it is written as a ZIP). **JAR** is not offered as a choice in the New and Save As dialogs; to make a JAR copy, choose ZIP and rename the file.

### Read-Only Formats

RAR, DEB, RPM, DMG, ISO, and single compressed files open in read-only mode. You can browse, select, extract, and test them, and use **Save As** to make a writable copy in another format. You cannot add, delete, rename, move, or clean entries (see [Read-Only Archives](#read-only-archives)).

---

## The Main Window

The main window has a toolbar, a path bar, the archive table, and a status bar.

![Main window with its four areas labeled: toolbar, path bar, archive table, and status bar](assets/main_window_areas.png)

*Sample data: the same sample ZIP as above, with one folder expanded and one entry selected. Annotate the four areas if possible.*

### Toolbar

The toolbar holds the main actions. Each button is enabled or disabled automatically, depending on whether an archive is open, whether it is read-only, whether anything is selected, and whether there are unsaved changes.

| Button | What it does | Enabled when |
|--------|--------------|--------------|
| **New** | Creates a new, empty archive | Always |
| **Open** | Opens an existing archive | Always |
| **Save** | Writes your changes to the archive file | A writable archive is open and has unsaved changes |
| **Save As...** | Writes the archive to a new file or format | An archive is open |
| **Add** | Adds files or folders | A writable archive is open |
| **New Folder** | Creates a folder in the archive | A writable archive is open |
| **Delete** | Removes the selected entries | A writable archive is open and something is selected |
| **Extract All** / **Extract Selected** | Extracts to a folder on disk. The label changes to **Extract Selected** whenever one or more entries are selected | An archive is open |
| **Test** | Reads every entry to check the archive for damage | An archive is open |
| **Clean macOS** | Removes macOS metadata entries | A writable archive is open |

The toolbar buttons are highlighted in your chosen **Button highlight color** when the pointer is over them or they are pressed. While a long operation is running (opening, saving, extracting, testing), the toolbar and menus are disabled until it finishes.

### Path Bar

The path bar above the table shows the full path of the open archive. You can select and copy the text with the mouse.

### Archive Table

The archive table shows the contents as a tree. Folders have an expand/collapse triangle, and files and symbolic links have their own icons. The columns are:

| Column | Description |
|--------|-------------|
| **Name** | The entry name. Folders contain the entries beneath them. |
| **Size** | The uncompressed size, shown in a short form such as `12.5K`, `3.2M`, or `1.1G`. Folders have no size. |
| **Date Modified** | Last modified date and time (`yyyy-MM-dd hh:mm`) stored in the archive. |
| **Permissions** | The Unix permission bits stored in the archive, in octal (for example `644` or `755`). |

### Status Bar

The status bar at the bottom shows the result of the last action, for example `Opened: /path/to/archive.zip (42 entries)`, `Added 3 item(s)`, `Archive saved: ...`, or `Extracted all to: ...`. A progress bar appears at the right end of the status bar during long operations.

### Several Windows

ArchiveSphynx opens each archive in its own window. If the current window already has an archive, **New**, **Open**, dropping an archive, or opening a file from your file manager opens another window. Each window has its own unsaved-changes state. Theme, font size, and color changes made in the Settings dialog are applied to the window that opened the dialog.

---

## Menus

On Windows and Linux ArchiveSphynx has two menus, **ArchiveSphynx** and **File**. On macOS the application items appear in the standard **ArchiveSphynx** menu next to the Apple menu, and the rest are in **File**.

### ArchiveSphynx Menu

| Item | Description |
|------|-------------|
| **About ArchiveSphynx** | Shows the About window with the version number and links |
| **Settings...** | Opens the Settings dialog (theme, font size, colors) |
| **License Key...** | Opens the License Key dialog |
| **Exit** | Closes the window (shortcut: the standard Quit key, **Cmd+Q** on macOS, **Ctrl+Q** on Linux) |

### File Menu

| Item | Shortcut | Description |
|------|----------|-------------|
| **New Archive** | Cmd/Ctrl+N | Create a new archive |
| **Open Archive...** | Cmd/Ctrl+O | Open an existing archive |
| **Save** | Cmd/Ctrl+S | Save changes to the open archive |
| **Save As...** | Cmd/Ctrl+Shift+S | Save to a new file or convert to another format |
| **Add Files...** | Cmd/Ctrl+Shift+A | Add files or folders (the toolbar button is labeled **Add**) |
| **New Folder** | Cmd/Ctrl+Shift+N | Create a folder |
| **Delete** | Delete key | Delete the selected entries |
| **Extract All** / **Extract Selected** | Cmd/Ctrl+E | Extract the archive or the selection |
| **Encryption and Volumes...** | none | Set a password (ZIP, AES-256) or a volume size for the next save |
| **Test Integrity** | Cmd/Ctrl+T | Test every entry and show per-entry SHA-256 checksums |
| **Clean macOS** | none | Remove macOS metadata entries |

On Windows and Linux the **ArchiveSphynx** menu holds **About ArchiveSphynx**, **Settings...**, **License Key...**, and **Exit**. On macOS these items appear in the standard **ArchiveSphynx** application menu instead, where **Exit** is the standard **Quit ArchiveSphynx** item.

![File menu with one entry selected, showing Extract Selected](assets/file_menu.png)

*Setup: open the sample ZIP, select one entry, and open the File menu so that Extract Selected shows.*

![ArchiveSphynx application menu on macOS](assets/app_menu.png)

*Setup: open the ArchiveSphynx menu in the menu bar.*

---

## Features

### Creating a New Archive

1. Click **New** or choose **File > New Archive** (**Cmd/Ctrl+N**).
2. In the **New Archive** dialog, type a file name and choose a type from the filter list: ZIP, 7-Zip, Tar, Tar+Gzip (`.tgz`), Tar+Bzip2 (`.tbz`), Tar+XZ (`.txz`), or Tar+Zstd (`.tzst`). If the name does not carry the extension that matches the chosen type, ArchiveSphynx corrects it.
3. The new, empty archive appears in the window. The file is not written to disk until you save, so the **Save** button is enabled immediately.

If a window already has an archive open, the new archive opens in a new window.

![New Archive dialog with the archive type list open](assets/new_archive_dialog.png)

*Setup: click New and open the file-type drop-down in the save dialog.*

### Opening an Archive

1. Click **Open** or choose **File > Open Archive...** (**Cmd/Ctrl+O**).
2. Select an archive. The Open dialog lists the supported types and also offers **All Files (\*)**.
3. A progress bar runs while ArchiveSphynx reads the entries. The tree is then filled in and sorted by name.

If a window already has an archive open, the selected archive opens in a new window. You can also open an archive by dropping it onto an empty window, from the command line, or by double-clicking it in your file manager.

If the file cannot be read, a message with the reason given by libarchive is shown.

### Browsing Archive Contents

Archive entries appear as a tree. Click the triangle next to a folder to expand or collapse it. Hold **Alt/Option** while clicking the triangle to expand or collapse every subfolder under it at once.

- **Sort:** Click a column header to sort by that column. Click again to reverse the order. Sorting ignores upper and lower case, and the tree opens sorted by name, ascending.
- **Reorder columns:** Drag a column header left or right.
- **Resize columns:** Drag the edge between two column headers.

The column order and widths are remembered between sessions. If the saved layout looks broken (for example, a column squeezed to nothing), ArchiveSphynx discards it and uses the default layout.

![Archive table with the Library folder expanded recursively](assets/browse_tree.png)

*Sample data: a ZIP with at least two levels of folders. Expand one folder recursively with Alt/Option-click.*

### Selecting Entries

| Action | Result |
|--------|--------|
| Click a row | Selects that entry only |
| **Cmd/Ctrl-click** a row | Adds the entry to the selection, or removes it |
| **Shift-click** a row | Selects the range of visible rows from the last selected entry |
| Click an empty area of the table | Clears the selection |

Selecting a folder includes everything inside it when you extract or delete.

### Adding Files and Folders

To add content to a writable archive:

1. Select the destination folder in the archive. If nothing is selected, the new entries go to the top level. If a file is selected, they go into that file's parent folder.
2. Click **Add** in the toolbar, or choose **File > Add Files...** (**Cmd/Ctrl+Shift+A**).
3. In the **Add** dialog, choose **Files** or **Folders** (or **Cancel**).
4. Pick one or more files, or one folder, in the file chooser.

Folders are added with all of their contents. You can also drag files and folders from your file manager and drop them onto the table. Dropping onto a folder adds the items to that folder, and dropping onto a file adds them to the file's parent folder. If no archive is open, dropping a file opens it as an archive instead.

Added entries show the size and modification time of the source file. The archive is marked as changed, and the files are read from disk when you click **Save**, so do not move or delete the source files before saving.

![Add box asking "What would you like to add?" with Files, Folders, and Cancel buttons](assets/add_dialog.png)

*Setup: open the sample ZIP and click Add; the "What would you like to add?" box shows the Files, Folders, and Cancel buttons.*

### Creating Folders

1. Select the folder that should contain the new folder, or clear the selection to create one at the top level.
2. Click **New Folder** or choose **File > New Folder** (**Cmd/Ctrl+Shift+N**).
3. A folder named `Untitled Folder` appears. If that name is taken, ArchiveSphynx uses `Untitled Folder 2`, `Untitled Folder 3`, and so on.
4. Double-click the new folder to rename it.

### Renaming Entries

1. Double-click the name of an entry (the **Name** column).
2. Type the new name.
3. Press **Enter** or click elsewhere to commit. Press **Escape** to cancel.

Renaming a folder changes the path of everything inside it when the archive is saved. If another entry in the same folder already has that name, ArchiveSphynx warns **An item named "..." already exists in this folder** and appends ` (copy)` to your new name. Rename again to pick a different name.

Renaming is not available in read-only archives.

![A file name in edit mode for renaming](assets/rename_entry.png)

*Setup: double-click a file name in the sample ZIP so the name field is in edit mode.*

### Moving Entries

In a writable archive, drag one or more selected entries onto a folder and drop them. The entries are moved into that folder; they are not copied. Dropping on a file moves them into that file's parent folder.

Moves take effect in the file when you save. When a moved or renamed entry is written, ArchiveSphynx writes it to its new path.

### Deleting Entries

1. Select one or more entries.
2. Click **Delete**, choose **File > Delete**, or press the **Delete** key.

Deleting a folder removes the folder and everything in it. There is no confirmation prompt and no Undo, but nothing changes in the file on disk until you click **Save**. To back out, close the window and choose **Don't Save**.

### Extracting Files

Click **Extract All** or **Extract Selected** (or press **Cmd/Ctrl+E**). The button label depends on whether anything is selected.

1. In the **Extract To** dialog, choose the destination folder.
2. ArchiveSphynx extracts the archive, or only the selected entries (selected folders include everything inside them). Folder structure is recreated under the destination.
3. A progress bar shows the progress, and the status bar reports the result, for example `Extracted all to: /path` or `Extracted 3 of 3 selected item(s) to: /path`.

If a file with the same name already exists in the destination, a **Confirm Overwrite** box asks what to do:

| Button | Meaning |
|--------|---------|
| **Replace** | Overwrite this file |
| **Replace All** | Overwrite this and every later conflict without asking |
| **Skip** | Keep the existing file |
| **Skip All** | Keep existing files for every later conflict |
| **Cancel** | Stop extracting. The status bar shows `Extraction cancelled`. |

(When extracting a single compressed file such as a `.gz`, only **Replace**, **Skip**, and **Cancel** are offered.)

Extraction works on read-only archives too.

![Confirm Overwrite box with Skip, Replace, Skip All, Replace All, and Cancel buttons](assets/confirm_overwrite.png)

*Setup: extract the sample ZIP to a folder, then extract the same selection to the same folder again.*

### Saving Archives

When you add, delete, rename, move, create a folder, or clean a writable archive, the **Save** button and **File > Save** menu item become enabled.

To save, click **Save**, choose **File > Save**, or press **Cmd/Ctrl+S**.

ArchiveSphynx writes the new archive to a temporary file next to the original (the file name with `.tmp` added), copying unchanged entries from the old archive and reading added files from disk. When the write completes, the temporary file replaces the original. If anything fails, the temporary file is removed and the original is left alone. The status bar reports, for example, `Archive saved: /path/file.zip (40 entries copied, 42 total)`.

The format and compression used for the saved file come from the file extension: ZIP and JAR files are written as ZIP, `.7z` as 7-Zip, `.tgz` / `.tar.gz` as TAR with gzip, `.tbz` as TAR with bzip2, `.txz` as TAR with xz, `.tzst` as TAR with zstd, and `.tar` as uncompressed TAR.

While a save is in progress, the toolbar, menus, and drag and drop are disabled. If you try to close the window during a save, a **Save In Progress** box asks whether to cancel the save and close.

If you close a window that has unsaved changes, an **Unsaved Changes** box asks **The archive has unsaved changes. Do you want to save before closing?** with **Save**, **Don't Save**, and **Cancel** buttons.

![Unsaved Changes box with Save, Don't Save, and Cancel buttons](assets/unsaved_changes.png)

*Setup: delete one entry from the sample ZIP and try to close the window.*

### Save As and Format Conversion

**Save As...** (**Cmd/Ctrl+Shift+S**) writes the archive to a new file. Use it to:

- save a copy under a different name,
- convert between ZIP, 7z, and the TAR variants,
- turn a read-only archive (RAR, DEB, RPM, DMG, ISO, or a single compressed file) into a writable one.

1. Open an archive.
2. Choose **Save As...**. The dialog suggests the original name and folder.
3. Pick a file name and a format from the list (ZIP, 7-Zip, Tar, Tar+Gzip, Tar+Bzip2, Tar+XZ, Tar+Zstd). ArchiveSphynx fixes the extension if it does not match the chosen format.
4. Wait for the progress bar to finish.

Any unsaved changes in the window (added files, renames, deletions) are included in the new file. After a successful Save As, the window shows the new archive. The original file is not changed. The status bar reports `Archive saved as: <file>`.

Choosing the same file that is currently open shows an error; use **Save** to change the open file.

Converting a large archive means decompressing and recompressing every entry, so it can take a while.

![Save As dialog with the archive format list open](assets/save_as_dialog.png)

*Setup: open the sample ZIP, choose Save As, and open the format list.*

### Testing Archive Integrity

**Test** (toolbar), **File > Test Integrity**, or **Cmd/Ctrl+T** reads every entry in the archive from start to finish. libarchive checks each ZIP entry's CRC-32 (and the authentication code of encrypted entries) and ArchiveSphynx computes a SHA-256 of each entry's data.

A **Test Integrity** window then lists every entry with its status (`OK` or `FAILED: <reason>`), whether it is encrypted, and its SHA-256. Failed entries are shown in red. A damaged archive does not stop the test at the first problem. If the archive itself is truncated, the window explains where it stopped.

The window also has two buttons:

- **Save SHA-256 Manifest...** writes `<archive>.sha256`. It lists one checksum line for the archive file (or one per volume of a split archive) in the format `sha256sum -c` understands, followed by `# entry` lines with the SHA-256 of every file inside.
- **Verify Manifest...** recomputes every checksum in a manifest and lists each item as OK, MISMATCH or MISSING. Use it to confirm that a copy, download or backup is intact.

Testing works on read-only archives as well. It tests the file on disk, not unsaved edits in the window.

### Encrypted Archives

ZIP archives can be protected with a password using WinZip AES-256, which 7-Zip, WinZip, Keka and most other tools can open.

- **Create:** after you choose a name in **New Archive** (or in **Save As**), the **Security and Volume Options** window offers **Encrypt with a password (AES-256)**. Encryption is only available for `.zip`. **File > Encryption and Volumes...** changes the options of the open archive; they apply on the next save.
- **Open:** ArchiveSphynx asks for the password when it needs it. A wrong password shows `The password is incorrect.` and asks again. Cancel to leave the archive closed.
- **Password handling:** the password is kept only in memory (locked and overwritten with zeros when the archive closes). It is never written to settings, logs or disk. If you forget it, the data cannot be recovered.
- Saving an encrypted ZIP keeps it encrypted. **Save As** to 7z or TAR drops the encryption after asking you to confirm.

### Split (Multi-Volume) Archives

In the options window, **Split into volumes** cuts the saved archive into pieces of the size you choose: `name.zip.001`, `name.zip.002`, and so on (the same naming 7-Zip uses; `cat name.zip.* > name.zip` rebuilds the file).

- **Open** a split archive by choosing its first volume (`.001`). ArchiveSphynx joins the volumes in a temporary file and removes it when you close the archive. Keep all the volumes in one folder.
- If a volume is missing, ArchiveSphynx names it (for example `Volume name.zip.002 is missing.`). A damaged volume shows up as a CRC or authentication failure in **Test Integrity**.
- A split archive is read-only. Use **Save As** and leave **Split into volumes** off to merge it into one file.
- Volume splitting works for every format you can create, and combines with encryption.

![Test Integrity result reporting that all entries passed](assets/test_integrity.png)

*Sample data: the sample ZIP for the success message. For a failure, copy the ZIP and truncate it (for example with `head -c` to half its size), then test the truncated copy.*

### Cleaning macOS Metadata

Archives made on a Mac often contain files that mean nothing on other systems. **Clean macOS** removes:

- `.DS_Store` files,
- the `__MACOSX` folder and everything in it,
- files whose names start with `._` (AppleDouble resource forks).

Click **Clean macOS** or choose **File > Clean macOS**. A **Clean macOS** box reports either `N macOS item(s) cleaned.` or `No macOS items found.` If anything was removed, the archive is marked as changed; click **Save** to write the cleaned archive.

Clean macOS is disabled for read-only archives.

![Clean macOS result reporting the number of items removed](assets/clean_macos.png)

*Sample data: a ZIP made with Finder's Compress command from a folder, so that it contains `__MACOSX` and `.DS_Store` entries.*

### Read-Only Archives

RAR, DEB, RPM, DMG, ISO, and single compressed files open as read-only. In a read-only archive these are disabled: **Save**, **Add**, **New Folder**, **Delete**, **Clean macOS**, renaming, and moving. These stay available: browsing, selecting, **Extract**, **Test**, and **Save As** (to create a writable copy in another format).

### Settings

Choose **ArchiveSphynx > Settings...** to open the Settings dialog.

| Setting | Choices | Notes |
|---------|---------|-------|
| **Theme** | System, Light, Dark | System follows the operating system style. Light and Dark use a fixed palette. |
| **Font Size** | Small, Medium, Large | Sets the text size of the menus, toolbar, table, path bar, and status bar to 12, 15, or 18 points. Medium is the default. |
| **Button highlight color** | Any color | Click the color button to choose. This is the color of the toolbar button under the pointer. The default is blue (`#0000ff`). |
| **Tree selection color** | Any color | The background of selected rows (and, lighter, rows under the pointer) in the table. The default is `#3399ff`. |

Click **OK** to apply and save the changes, or **Cancel** to discard them. The changes apply immediately, and the window size and column layout are saved each time you close a window.

![Settings dialog](assets/settings_dialog.png)

*Setup: open Settings with default values.*

![Main window in the Dark theme with a folder expanded and a row selected](assets/dark_theme.png)

*Setup: set Theme to Dark, then open the sample ZIP with a folder expanded and a row selected.*

### The About Window and the Donation Splash Screen

**About ArchiveSphynx** shows the application icon, the version, the copyright, the Qt version used to build the application, and links to Glowing Cat Software and to the GitHub issue page. If you have a valid license key, it also shows **Thank you for donating to Glowing Cat Software!**

Without a valid license key, a splash screen appears each time ArchiveSphynx starts, asking you to consider donating. Click it to close it. It closes by itself after 20 seconds. Entering a license key removes it.

![About ArchiveSphynx window](assets/about_window.png)

*Setup: choose About ArchiveSphynx. Use an unlicensed install, or for the licensed variant use a test key.*

![Donation splash screen shown at startup without a license key](assets/splash_screen.png)

*Setup: start the app with no license key saved. Capture within 20 seconds.*

---

## Keyboard and Mouse Shortcuts

Use **Cmd** on macOS and **Ctrl** on Windows and Linux.

| Shortcut / Action | Result |
|-------------------|--------|
| **Cmd/Ctrl+N** | New archive |
| **Cmd/Ctrl+O** | Open archive |
| **Cmd/Ctrl+S** | Save |
| **Cmd/Ctrl+Shift+S** | Save As |
| **Cmd/Ctrl+Shift+A** | Add files or folders |
| **Cmd/Ctrl+Shift+N** | New folder |
| **Delete** | Delete the selected entries |
| **Cmd/Ctrl+E** | Extract All / Extract Selected |
| **Cmd/Ctrl+T** | Test integrity |
| **Cmd+Q** (macOS) / **Ctrl+Q** (Linux) | Exit |
| Click a row | Select the entry |
| **Cmd/Ctrl-click** a row | Add to or remove from the selection |
| **Shift-click** a row | Select a range |
| Double-click a row | Rename the entry (writable archives) |
| Drag selected entries onto a folder | Move them inside the archive |
| Drag files from your file manager onto the table | Add them to the archive |
| Click a folder triangle | Expand or collapse the folder |
| **Alt/Option**-click a folder triangle | Expand or collapse the folder and all its subfolders |
| Click a column header | Sort by the column; click again to reverse |
| Drag a column header | Reorder columns |
| Drag a column edge | Resize the column |

---

## File Associations and the Command Line

The macOS app registers itself as an editor for **ZIP**, **7z**, and **TAR** files (including `.tgz`, `.tbz`, and `.txz`), with its own document icons for each. The Linux package registers a desktop entry and MIME types for ZIP, 7z, TAR, gzip, bzip2, xz, and zstd. After installation, you can use your file manager's **Open With** command, or set ArchiveSphynx as the default application for those types.

You can also start ArchiveSphynx with an archive path:

```text
archivesphynx /path/to/archive.zip
```

On Windows, pass the path to `ArchiveSphynx.exe`. On macOS, `open -a ArchiveSphynx /path/to/archive.zip` works. The archive opens in the first window. 

For scripts, four headless commands run without opening a window:

```text
ArchiveSphynx --create out.zip [--encrypt] [--volume-size 100M] FILE...
ArchiveSphynx --test archive.zip[.001]
ArchiveSphynx --manifest archive.zip[.001]
ArchiveSphynx --verify archive.zip.sha256
```

Passwords are never accepted as arguments. Put the password in the `ARCHIVESPHYNX_PASSWORD` environment variable, or pass `--password-stdin` and send it on the first line of standard input. The exit code is 0 on success, 1 when a check fails and 2 for usage errors. Any other argument is an archive to open.

---

## AI Assistant

ArchiveSphynx has no AI features. It does not send your archives or any other data to an AI service.

---

## File Locations

| File | Location | Purpose |
|------|----------|---------|
| Settings | `~/.config/glowingcat/archivesphynx-settings.json` (on Windows, `.config\glowingcat\archivesphynx-settings.json` in your user folder) | Theme, font size, colors, window size, column layout, and your license email and key |
| Temporary save file | Next to the archive, named `<archive>.tmp` | Exists only while a save is running |

The settings file and its folder are readable only by you. On first start, ArchiveSphynx moves an older settings file named `~/.archivesphynx-settings.json` into this location. You can delete the settings file to reset every setting; it is recreated the next time settings are saved.

---

## Platform Support

| Platform | Status |
|----------|--------|
| macOS (Intel x64 and Apple Silicon ARM64) | Full support, signed and notarized `.dmg` |
| Windows (x64 and ARM64) | Full support, signed installer |
| Linux (x64 and ARM64) | Full support, `.deb` and `.rpm` packages |

ArchiveSphynx is built with C++, Qt 6, and libarchive.

### Platform-Specific Notes

**macOS:**
- About, Settings, License Key, and Exit appear in the **ArchiveSphynx** application menu in the system menu bar.
- Use **Cmd** where this guide says Cmd/Ctrl.
- **Clean macOS** is mostly useful for archives that you send to Windows and Linux users.

**Windows and Linux:**
- The **ArchiveSphynx** menu is the leftmost menu in the window's menu bar and holds About, Settings, License Key, and Exit.
- Use **Ctrl** where this guide says Cmd/Ctrl.

---

## Privacy and Data Notes

ArchiveSphynx runs entirely on your computer. It does not upload your archives and needs no internet connection to work or to check a license key. The settings file holds window size, column layout, color and theme choices, and the license email and key.

---

## Best Practices

- Keep a backup of important archives before modifying them.
- Run **Test** after you create or change an archive.
- Run **Clean macOS** before sending an archive to Windows or Linux users.
- Keep the source files for added items in place until you have saved.
- Use **Save As** to convert an archive instead of rebuilding it by hand.
- Do not shut down your computer while a save or extract is running.
- For very large collections, TAR-based formats (`.tar.gz`, `.tar.xz`, `.tar.zst`) are a good choice.

---

## Troubleshooting

### The Add, Delete, Rename, New Folder, or Clean macOS controls are disabled

- No archive is open.
- The archive is read-only (RAR, DEB, RPM, DMG, ISO, or a single compressed file). Use **Save As** to make a writable copy.
- A save, open, or extract is running. Wait for it to finish.
- For **Delete**, nothing is selected.

### The Save button is disabled

**Save** is enabled only when a writable archive is open and has unsaved changes. After a save, it is disabled until you change something again.

### ArchiveSphynx cannot open an archive

- The file is damaged or is not an archive.
- The file type is not supported. Try **All Files (\*)** in the Open dialog.
- A password-protected or encrypted archive cannot be read.

Try **Test** on a copy, or re-download the file.

### Drag and drop does not add files

Check that an archive is open, that it is writable, that you drop onto the archive table, and that no save is running. If no archive is open, dropping a file opens it as an archive instead.

### Save fails

The status bar shows `Save failed: ...` with the reason. Check that the destination folder is writable and has enough free space for a second copy of the archive (the temporary file). The original archive is not changed when a save fails.

### Save As says the file is the currently open archive

Choose a different file name, or use **Save** to update the open file.

### A window will not close

During a save, closing is delayed so the file is not corrupted. Wait for the save to finish, or answer **Yes** in the **Save In Progress** box to cancel the save. If there are unsaved changes, choose **Save**, **Don't Save**, or **Cancel**.

### The settings reset or the window layout looks wrong

Close ArchiveSphynx and delete `~/.config/glowingcat/archivesphynx-settings.json`. Your license will need to be entered again.

---

### Feature Requests and Bug Reporting

You may report issues and request new features using our [GitHub issue tracker](https://github.com/richlesh/ArchiveSphynx/issues).

---

## License Key

ArchiveSphynx is free and open source software, but a license key helps support its continued development. Entering a key removes the donation splash screen shown when the app starts and shows your support for the project.

### Obtaining a License Key

1. Open the purchase page in your web browser. You can reach it from the **License Key** dialog (click the link **Donate at Glowing Cat Software to get a license key.**).
2. Complete the purchase using **the email address you want the key tied to**. The key is generated from that address, so use one you can still find later.
3. Keep the license key you receive and the email address you used. Together they are your license.

The key is **16 characters** (letters and digits), usually written in four groups of four: `XXXX-XXXX-XXXX-XXXX`.

### Entering Your License Key

1. Open the **License Key** dialog:
   - **macOS:** **ArchiveSphynx > License Key...** (the application menu, next to the Apple menu)
   - **Windows and Linux:** **ArchiveSphynx > License Key...** (the menu at the left of the menu bar)
2. Type or paste the **email address** you used for the purchase into the **User Name** field.
3. Type or paste the **16-character license key** into the **License Key** field. You can paste it with or without dashes, in upper or lower case.
4. When the email and key match, the **Save** button turns green and becomes active. Click **Save**.

![License Key dialog filled in with a made-up email and key](assets/LicenseKeyDialog.png)

*Setup: open the dialog and fill in a made-up email and key (never a real key). The Save button will stay gray; that is fine for the screenshot.*

Use **Cancel** to close the dialog without saving. The email address is not case-sensitive and extra spaces before or after it are ignored. Your license key is checked on your own computer, so no internet connection is needed.

If the email and key do not match when you click **Save**, an **Invalid Key** box says **The license key is not valid for this user name.** Enter the purchase email in the **User Name** field and re-check the key.

### Where Your License Is Stored

Your email address and license key are saved in the ArchiveSphynx settings file (see [File Locations](#file-locations)):

| System | Location |
|--------|----------|
| macOS and Linux | `~/.config/glowingcat/archivesphynx-settings.json` |
| Windows | `.config\glowingcat\archivesphynx-settings.json` in your user folder (`C:\Users\<you>`) |

The key is remembered between sessions. To move a license to another computer, enter the same email and key there. To remove a license from this computer, delete the `userName` and `licenseKey` entries from the settings file while the app is closed (or delete the settings file, which also resets your other settings).

### License Key Troubleshooting

| Problem | What to do |
|---------|-----------|
| **Save** stays gray | The email and key do not match. Check that the email is exactly the address used for the purchase (watch for typos, and for a different address than the one you expected), and that the key has 16 characters. |
| "The license key is not valid for this user name." | Enter the purchase email address in the **User Name** field and re-check the key. |
| The splash screen still appears after saving | Close and reopen the app, then open **About ArchiveSphynx** to confirm it shows the thank-you message. Re-enter the email and key if it does not. |
| The license is gone after reinstalling or on a new computer | Settings live in your home folder, not in the app. Enter the same email and key again. |
| You cannot find your key | Search your mailbox for the purchase receipt. If it is not there, contact Glowing Cat Software at [glowingcatsoftware.com](https://glowingcatsoftware.com) or through the app's GitHub issue tracker. |

### Why Support Open Source?

ArchiveSphynx is released under the GNU General Public License v3.0, which means it is free to use, study, modify, and share. Open source software like this is often maintained by small teams or individuals who rely on community support to keep improving it.

Purchasing a license key, even though the software is free, directly funds:

- **Ongoing development**: new features, platform support, and other enhancements
- **Bug fixes and maintenance**: keeping the app stable across macOS, Windows, and Linux
- **Long-term sustainability**: ensuring the project remains actively maintained

If ArchiveSphynx is useful to you, considering a license purchase is a meaningful way to help sustain the open source ecosystem.

---

## License

ArchiveSphynx is © 2026 Glowing Cat Software, released under the GNU General Public License v3.0.
