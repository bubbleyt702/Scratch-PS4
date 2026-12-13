# Scratch PS4

A native C++ Scratch-style editor for jailbroken PlayStation 4. The application is designed to work offline and does not use a browser engine, WebKit, Chromium, HTML, or a remote editor.

## Current milestone: v1.0 GPU-rendering foundation

The editor is configured to build against the Piglet-backed SDL-PS4 fork. The workflow now uses the host LLVM tools to cross-compile that fork (the OpenOrbis SDK archive supplies the PS4 headers, libraries and linker script, not the clang executables). SDL is configured for its PS4 GLES2 renderer. The app requests accelerated rendering with vertical sync, rejects software-renderer fallback and logs renderer capabilities to `/data/Scratch-PS4.log`.

The v0.1–v0.5 editor foundation includes the native project browser, stage/sprite preview, category palette, controller-driven block placement, linear block links, block selection, duplicate/delete, undo/redo and project JSON save. Saved editor blocks are restored from a versioned local sidecar file when reopening a project, and the Scratch-shaped `project.json` block map can be updated repeatedly. Scripts do not execute, and SB3 import/export remains unfinished.

**Performance status:** GPU rendering is the intended path, not a verified 60 FPS claim. Sustained performance must be measured on a real PS4. GitHub Actions can validate compilation and packaging; sustained 60 FPS must be confirmed on a real PS4.

## Native-only requirement

The editor UI is written in C++ and rendered with SDL2 using the PS4 Piglet/OpenGL ES 2.0 accelerated backend. It will not embed the Scratch web GUI or a browser engine. The target is to reproduce the Scratch 3.0 workflow and appearance through native PS4 UI components.

## Planned editor scope before v1.0

- Block categories and a complete data-driven block palette.
- Script workspace with drag, drop, snapping, connections, zoom and pan.
- Stage, sprites, properties, costumes, backdrops and sounds.
- Variables, lists, operators, events, control and sensing blocks.
- Undo/redo, save, autosave and project recovery.
- Native project browser and standard SB3 import/export.
- Offline local projects and runtime integration.

The C++ Scratch Everywhere project is being evaluated as a runtime foundation only; it is not the editor. Its upstream LGPL-3.0 license and notices must be preserved if code is reused.

## Build

GitHub Actions uses OpenOrbis v0.5.4 and builds the pinned `bucanero/SDL-PS4` Piglet/GLES2 backend from source before linking the app. A successful CI package is not considered PS4-tested until it is installed and checked on real hardware.

## Project data location

Planned local storage root: /data/Scratch-PS4/ with Projects, Backups, Assets, Settings and Cache subfolders.

## Licensing

This is an independent, unofficial project and is not affiliated with the Scratch Foundation or Sony. Scratch is a trademark of the Scratch Foundation. Keep all third-party license notices with reused code and assets.
