# Native Scratch PS4 development plan

## Non-negotiable architecture

- Native C++ application for PS4.
- SDL2 for native drawing and controller input.
- No browser, WebKit, Chromium, HTML UI, React, or embedded web content.
- Scratch 3.0-inspired editor workflow recreated with native UI components.
- Offline-first local project storage.
- Do not call a feature complete until it works in the built application and is checked on the PS4.

## v0.1 — native editor shell

Implemented in source:
- SDL2 application entry point and 1280×720 layout.
- Scratch-inspired top bar, category rail, block palette, scripts workspace, stage and sprite panel.
- Native PS4 Pad API input for DualShock 4 navigation.
- Keyboard event navigation for development.
- PS4 Makefile, app icon and GitHub Actions build/release workflow.

Still to verify:
- GitHub Actions compilation and PKG validation.
- Installation and launch on the user's PS4 Slim 12.52.
- Actual controller navigation and stable rendering on console.

v0.1 is only the native UI/input foundation. It is not yet a functional Scratch editor.

## v0.2 — native project browser and local project creation

Implemented in source:
- Native 16:9 project browser with a 1920×1080 logical canvas.
- DualShock 4 and keyboard navigation through project list and New Project action.
- Create local project folders under `/data/Scratch-PS4/Projects/`.
- Generate a starter Scratch 3.0-shaped `project.json` and Assets folder.
- Enumerate and open locally stored project folders after checking for a `targets` field.

Not implemented in v0.2: `.sb3` ZIP extraction/import, full JSON parsing, rename/delete, or editing/saving Scratch targets. The UI must not imply these are supported.

## v0.3 — stage and sprites

Implemented in source:
- Native SDL2 stage backdrop and sprite drawing; no web renderer or external media dependency.
- Cat sprite rendered on the stage.
- Add Sprite action creates a second built-in Ball sprite.
- Sprite-panel navigation and selection for the available sprites.
- Basic sprite cards show name and placeholder X/Y/size properties.

Not implemented yet: loading costume/media files, editing coordinates/size/direction, saving sprite state into project JSON, or full Scratch costume/backdrop behavior. These remain part of the pre-v1.0 editor scope.

## v0.4 — intermediate milestone (not separately released)

The palette/category foundation was already present in the editor shell. The remaining freeform pointer, workspace pan and zoom work is still pending and is not claimed as implemented.

## v0.5 — native block graph editing

Implemented in source:
- Select a category and one of its six palette blocks with the DualShock 4.
- Add selected blocks to the scripts workspace.
- Automatically stack blocks vertically and maintain basic `next`/`parent` links.
- Select workspace blocks, duplicate with Triangle, delete with Square.
- Undo with L1 and redo with R1.
- Save the current block graph into the selected project's `project.json` using Scratch-shaped block records.

Implemented after the initial milestone: saved editor block state is restored when a project is reopened, and the project JSON block object is replaced safely on repeated saves. The workspace scrolls its visible block window to keep the selected block on-screen. Still not implemented: full Scratch input/field/shadow semantics, connection validation, freeform pointer dragging, workspace pan/zoom, or script execution. This remains a first editable graph foundation, not a complete Scratch block editor.

## v0.6 — runtime integration

Evaluate the C++ Scratch Everywhere runtime as an execution library. It is a runtime foundation, not a visual editor. Confirm the current PS4 build configuration, public APIs and LGPL-3.0 obligations before integration.

## v0.7 — project persistence

- Save/reopen projects.
- SB3 import/export.
- Atomic writes and rolling backups.

## v0.8 — remaining editor tools

- Costumes, backdrops and sound editing.
- Variables and lists.
- Sprite properties and project settings.

## v0.9 — compatibility and usability

- Controller-first navigation and pointer mode.
- Keyboard/mouse support only where the PS4 backend supports it.
- Broad project compatibility tests and explicit unsupported-block reporting.

## v0.10 — complete editor candidate

All core authoring flows connected. The target is to complete the editor before v1.0, not to postpone major features to v1.x.

## v1.0 — first console-verified complete milestone

Verify on the user's PS4:
- Create, open, edit and run a project.
- Save and reopen without data loss.
- Import and export SB3.
- Use stage, sprites, costumes, sounds, variables and lists.
- Confirm controller usability and offline operation.

## Project data layout

Planned data root: /data/Scratch-PS4/ with Projects, Backups, Assets, Settings and Cache subfolders.

## Build and testing rules

Use the PS4 Calculator project as the reference for the OpenOrbis/SDL2 build and packaging setup. CI success is not console success. Preserve the user's PS4 error/fix history and only mark fixes verified after the user tests them.
