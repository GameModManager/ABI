# uibase

MO2's plugin library ([ModOrganizer2/modorganizer-uibase](https://github.com/ModOrganizer2/modorganizer-uibase),
LGPL-3.0-or-later), forked at `edc09d3` and ported to Linux. GMM distributes it
as GPL-3.0-or-later (see [LICENSE](LICENSE); the rest of this repository stays MIT).

Rules (design: `docs/design/plugin-api-v3.md` in Core):

* No upstream declaration is renamed, removed or re-signed.
* GMM additions live in `include/uibase/gmm/`.
* Linux replacements for Win32 code are `*_unix.cpp`; `tests/port_test.cpp`
  covers the ones that touch the user's files.

Plugins are built with `gmm_add_plugin()` (`gmm_add_plugin.cmake`).

Known gaps:

* A process `HANDLE` carries a pid.
* `getFileVersion` / `getProductVersion` return empty (needs a PE reader).
* `memoizedlock.h`, `moassert.h` and `widgetutility.h` do not compile alone.
