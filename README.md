# Scratch PS4

A native C++ Scratch-style editor for jailbroken PlayStation 4. The application is designed to work offline and does not use a browser engine, WebKit, Chromium, HTML, or a remote editor.

## Current milestone: v0.3

The native project browser, offline project creation flow, stage renderer and basic sprite system are implemented in source.

Implemented in this milestone:
- OpenOrbis + SDL2 PS4 application entry point.
- 16:9 layout using a 1920×1080 logical canvas with proportional rendering from the 1280×720 design grid.
- Scratch-inspired editor layout: category rail, block palette, scripts workspace, stage and sprite panel.
- Native DualShock 4 navigation using the PS4 Pad API, including project selection, creation and sprite-panel selection.
- Native stage rendering with a simple backdrop, Cat and Ball sprites, and an Add Sprite action.
- Keyboard navigation events for development/testing.
- PS4 application icon, Makefile and GitHub Actions PKG workflow.
- Automatic release sequence: v0.1 through v0.10, then v1.0 through v1.12, then v2.0 and onward.

Implemented in v0.2/v0.3 source: local project listing and creation, a starter Scratch-shaped `project.json`, a native stage backdrop, Cat and Ball sprite rendering, sprite selection and a basic Add Sprite action. SB3 ZIP extraction/import, full JSON parsing, editable sprite properties, costume loading, block editing, project serialization and runtime execution are not implemented yet. CI and console verification are tracked separately; the user has confirmed v0.2 works, while v0.3 still requires build and PS4 testing.

## Native-only requirement

The editor UI is written in C++ and rendered with SDL2. It will not embed the Scratch web GUI or a browser engine. The target is to reproduce the Scratch 3.0 workflow and appearance through native PS4 UI components.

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

GitHub Actions uses the PS4 Calculator repository's proven OpenOrbis v0.5.4 + SDL2 v1.0 build/package pattern. A successful CI package is not considered PS4-tested until it is installed and checked on real hardware.

## Project data location

Planned local storage root: /data/Scratch-PS4/ with Projects, Backups, Assets, Settings and Cache subfolders.

## Licensing

This is an independent, unofficial project and is not affiliated with the Scratch Foundation or Sony. Scratch is a trademark of the Scratch Foundation. Keep all third-party license notices with reused code and assets.
