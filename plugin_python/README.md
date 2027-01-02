# MO2 Python plugins

`mobase`, its pybind11 helpers and the runner come from
[modorganizer-plugin_python](https://github.com/ModOrganizer2/modorganizer-plugin_python)
at `baf0920`, GPL-3.0-or-later (see `LICENSE`).

Changed for Linux:

* `mobase`: paths are not wide strings; Windows known folders resolve in the
  game's Proton prefix; `mobase.gmm` exposes that prefix.
* `runner`: keeps the system's Python search path (PyQt6 comes from it) and
  shares an interpreter GMM may already have started.
* `proxy`: rewritten for Linux; only takes files that define
  `createPlugin`/`createPlugins`.
* `shims`: `QStandardPaths`, `%VAR%`, environment lookups and `winreg` read the
  game's prefix; `gmm_qt` covers a protected Qt call PyQt refuses on the mod list.

## Using it

Build GMM with `./build.sh --plugin-api-v3`. The build needs PyQt6 and
`sip-module` for the Python it finds; without them it warns and skips this.
Drop an MO2 Python plugin (a file or a folder) into GMM's `plugins/` folder.

At run time GMM uses the system's Python, so a plugin's own dependencies are
installed there. `basic_games` needs `vdf`, `psutil`, `yaml` (PyYAML) and, for
some games, `lzokay`.

PyQt6 must match the Qt that GMM runs on, which the system's does when GMM uses
the system Qt. A portable build falling back to its bundled Qt may not load it.
