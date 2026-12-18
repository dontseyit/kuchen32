# Screens

An LVGL Pro Editor project: the launcher, timer, Units and Settings of kuchen32 (410 x 502, LVGL 9.6).

1. Open this folder in the editor and change the screens.
2. Export (Ctrl+E). The editor rewrites the `*_gen.c` and `*_gen.h` files; never edit those.
3. Build and flash the firmware.

The firmware relies on these names. Renaming or removing one needs a firmware change:

- **Subjects** in `globals.xml`: the firmware writes them.
- **Callbacks** in `event_cb`: the firmware defines them.
- **Named areas** the firmware fills: `digits` and `disc` in `timer.xml`, `list` in `units.xml`. Leave them empty.

Everything else (layout, colors, sizes, fonts, texts) can change freely. `AGENTS.md` is the editor's guide to its XML.
