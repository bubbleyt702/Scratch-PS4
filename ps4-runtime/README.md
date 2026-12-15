# PS4 runtime integration

This folder connects the official Scratch VM to browser-host services used by the PS4-facing editor.

## Implemented browser integration

- `DualShockGamepad` reads the standard browser Gamepad API, including left-stick axes and D-pad buttons, then emits `scratch-ps4-input` and keyboard-compatible events. The GUI can route these into its focus manager and action handlers.
- `ScratchPs4Runtime` connects to the real Scratch VM API: `saveProjectSb3()` produces SB3 archives and `loadProject()` parses and loads them. Import/export therefore uses the VM's own SB3 serializer rather than a placeholder codec.
- `ProjectRepository` defines list/save/load/delete. `ProjectStorage` implements it with IndexedDB for browser builds.
- The host exposes project save, restore, import, export, delete, and debounced autosave. Pass the GUI's project-change subscription as `subscribeToProjectChanges`.
- D-pad buttons are handled in addition to analog stick movement.

## Host wiring

The web build now applies `integrate_gui.py` to the pinned upstream GUI before its production build. This mounts `ScratchPs4Runtime` beside the official editor, connects the VM's `PROJECT_CHANGED` event to autosave, routes controller run/stop actions to the VM, and adds a project panel for save/open/delete/import/export. The panel uses the VM's actual SB3 serializer and loader.

A native PS4 host can implement `ProjectRepository` using `/data/Scratch-PS4/Projects` and pass that implementation to the runtime. The repository interface is the boundary; this commit does not pretend that the native filesystem bridge already exists.

## Current platform boundary

The official Scratch GUI is a browser application. The existing PS4 package is a native SDL2/OpenOrbis application and does not contain a browser engine or JavaScript runtime. These files provide and type-check the browser-side integration, but they are not yet loaded inside the native PKG. A PS4-compatible embedded browser runtime and native input/filesystem bridge are still required for a standalone official Scratch GUI PKG.

The native v2.2 editor remains the known-working fallback. A successful web build is not a PS4 PKG and is not console verification.

