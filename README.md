# Scratch PS4

A native C++ Scratch-style editor for jailbroken PlayStation 4. The application is designed to work offline and does not use a browser engine, WebKit, Chromium, HTML, or a remote editor.

## Current milestone: v0.5

The native project browser, stage/sprite preview and first controller-driven block graph editor are implemented in source.

Implemented in this milestone:
- OpenOrbis + SDL2 PS4 application entry point.
- 16:9 layout using a 1920×1080 logical canvas with proportional rendering from the 1280×720 design grid.
- Scratch-inspired editor layout: category rail, block palette, scripts workspace, stage and sprite panel.
- Native DualShock 4 navigation using the PS4 Pad API, including project selection, creation and sprite-panel selection.
- Native stage rendering with a simple backdrop, Cat and Ball sprites, and an Add Sprite action.
- Controller-driven block placement from the category palette into the scripts workspace.
- Automatic vertical stacking with Scratch-style next/parent links, block selection, duplicate/delete, undo/redo and project JSON save.
- Keyboard navigation events for development/testing.
- PS4 application icon, Makefile and GitHub Actions PKG workflow.
- Automatic release sequence: v0.1 through v0.10, then v1.0 through v1.12, then v2.0 and onward.

Implemented in v0.2–v0.5 source: local project listing/creation, a starter Scratch-shaped `project.json`, native stage and built-in sprites, a controller-operated block palette/workspace, basic block graph links, duplicate/delete, undo/redo and saving the block graph into the project's JSON. v0.5 does not yet load saved blocks back into the editor, support freeform mouse dragging, validate every Scratch connection/input, or execute scripts. SB3 ZIP import/export, costume loading, editable sprite properties and runtime execution remain unfinished. v0.3 has been confirmed working by the user; v0.5 is awaiting CI and console verification.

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
