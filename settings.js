const fs = require("fs");
const path = require("path");
const { resolveConfigPath, writeConfigFile } = require("./config-paths");

const SETTINGS_NAME = "archivesphynx-settings.json";

const DEFAULTS = {
  columnOrder: ["name", "modified", "size", "compressed", "attributes", "type", "method"],
  columnWidths: {},
  selectionColor: "#0000FF",
  buttonColor: "#0000FF",
  windowBounds: { width: 1000, height: 700 },
  zstdPath: "",
  bzip2Path: "",
  gzipPath: "",
  xzPath: "",
  sevenZipPath: "",
};

function load() {
  try {
    const saved = JSON.parse(fs.readFileSync(resolveConfigPath(SETTINGS_NAME), "utf8"));
    return { ...DEFAULTS, ...saved };
  } catch {
    return { ...DEFAULTS };
  }
}

function save(settings) {
  writeConfigFile(resolveConfigPath(SETTINGS_NAME), JSON.stringify(settings, null, 2));
}

module.exports = { load, save };
