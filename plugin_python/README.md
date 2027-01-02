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
