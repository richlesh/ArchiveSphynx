const fs = require("fs");
const path = require("path");
const os = require("os");

const IS_WIN = process.platform === "win32";

function configDir() {
  return path.join(os.homedir(), ".config", "glowingcat");
}

function chmodQuiet(target, mode) {
  if (IS_WIN) return;
  try { fs.chmodSync(target, mode); } catch {}
}

function ensureConfigDir() {
  const dir = configDir();
  fs.mkdirSync(dir, { recursive: true, mode: 0o700 });
  chmodQuiet(dir, 0o700);
  return dir;
}

// Returns the path of a config file in ~/.config/glowingcat, creating the
// directory and moving the legacy ~/.<name> file there on first use.
// name has no leading dot, e.g. "bengalcalc-settings.json".
function resolveConfigPath(name) {
  const dir = ensureConfigDir();
  const file = path.join(dir, name);
  const legacy = path.join(os.homedir(), "." + name);
  if (!fs.existsSync(file) && fs.existsSync(legacy)) {
    try {
      fs.renameSync(legacy, file);
    } catch {
      try {
        fs.copyFileSync(legacy, file);
        fs.unlinkSync(legacy);
      } catch {}
    }
    chmodQuiet(file, 0o600);
  }
  return file;
}

// Writes owner-only; chmod too because mode only applies on creation.
function writeConfigFile(file, data) {
  fs.writeFileSync(file, data, { encoding: "utf8", mode: 0o600 });
  chmodQuiet(file, 0o600);
}

module.exports = { configDir, ensureConfigDir, resolveConfigPath, writeConfigFile };
