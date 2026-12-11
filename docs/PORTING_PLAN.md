# Native Scratch PS4 porting plan

## Non-negotiable target

Build a **native C++ Scratch editor for PS4**. Do not use WebKit, Chromium, an embedded browser, HTML, React, or the Scratch web GUI as the application interface.

A project player alone is not sufficient. The finished application must let users author and edit Scratch projects on the console.

## Architecture

### 1. Native application

- C++ application built for PS4 with the OpenOrbis toolchain.
- Use the PS4 Calculator repository as the known build/package reference.
- SDL2 is a candidate for drawing, controller input and audio, but verify the exact PS4 port and link setup before adopting it.
- Render the entire editor UI natively.
- Target 1080p TV use and DualShock 4 navigation.
- Add optional USB mouse and keyboard support where the PS4 APIs and SDL backend permit it.

### 2. Native editor UI

Implement independent native panels:
- Top toolbar: project name, save, undo, redo, run and stop.
- Block category and block palette.
- Script workspace with pan, zoom, drag, snap and block connections.
- Stage preview with green-flag and stop controls.
- Sprite list and sprite properties.
- Costume/backdrop and sound editors.
- Variables and lists panels.

The first editor should use a deliberately small, readable block set and expand toward Scratch 3 opcode coverage. Block shapes, colors and connectors should be data-driven rather than hard-coded separately for every block.

### 3. Runtime foundation

Evaluate the C++ runtime in ScratchEverywhere/ScratchEverywhere. It already has a PS4 target and is designed to execute Scratch 3 projects. Integrate it behind a clean project/runtime interface if its current PS4 build and license permit.

Important distinction: Scratch Everywhere supplies runtime functionality, not the full visual editor. We must implement the editor, project authoring, and the bridge between edited block graphs and runtime data ourselves.

Do not assume every Scratch opcode, extension, audio effect or renderer feature is supported. Maintain an explicit compatibility matrix and test projects on the PS4.

### 4. Native project model and .sb3

A Scratch 3 `.sb3` is a ZIP archive with project JSON and media files. Implement:
- ZIP read/write.
- JSON parse/serialize.
- Asset extraction and stable asset references.
- Sprite/target, block graph, variable/list, costume and sound models.
- Preservation of unrecognized fields and opcodes during load/save.
- Atomic save and rolling backups.

Planned data root:

```
/data/Scratch-PS4/
  Projects/
  Backups/
  Assets/
  Settings/
  Cache/
```

## Milestones

### v0.1 — native app proof
- Verify Calculator-based OpenOrbis build workflow.
- Create a native SDL2/C++ screen with controller input.
- Confirm drawing, frame timing and input on PS4.
- No browser or WebKit dependencies.

### v0.2 — project browser and archive
- Native project browser.
- Create a blank project.
- Read a known-good `.sb3` archive and parse project JSON.
- Preserve and list embedded assets.

### v0.3 — stage and sprites
- Draw stage backdrop and sprites.
- Load bitmap assets and establish vector asset strategy.
- Select and reorder sprites.

### v0.4 — visual block editor
- Native block palette and category selection.
- Workspace pan/zoom.
- Drag blocks, snap connections and show valid connection feedback.

### v0.5 — authoring model
- Block graph model for inputs, fields, shadows and next/parent links.
- Edit, duplicate and delete blocks.
- Undo/redo.
- Serialize edited block graphs into Scratch project JSON.

### v0.6 — runtime integration
- Build or adapt Scratch Everywhere's PS4 C++ runtime.
- Run a loaded project from the native editor.
- Map editor project model to runtime model.
- Test variables, control flow, operators, events, motion, looks and sound.

### v0.7 — persistence
- Save and reopen edited projects.
- Import/export standard `.sb3`.
- Backups and crash-safe writes.

### v0.8 — remaining editor panels
- Costumes and backdrops.
- Sounds.
- Variables and lists.
- Sprite properties and project settings.

### v0.9 — usability and compatibility
- DualShock 4 navigation and pointer mode.
- USB keyboard/mouse where supported.
- Test a broad set of Scratch projects.
- Track unsupported blocks and runtime differences.

### v0.10 — native editor candidate
- All core authoring flows connected.
- No browser dependencies.
- Full offline workflow.

### v1.0 — console-verified release
- Install and test on the user's PS4 Slim firmware 12.52.
- Verify create, edit, run, save, reopen, import and export.
- Only mark features working after the user confirms console testing.

## Risks

1. **Scope:** Scratch's editor is a large product. A complete native editor is a substantial C++ implementation, not a quick wrapper.
2. **Runtime compatibility:** Scratch Everywhere is a work-in-progress runtime. Its supported opcode and platform feature set must be checked against the current source.
3. **.sb3 fidelity:** Saving must not silently discard project fields that the native editor does not yet understand.
4. **PS4 resources:** Stage rendering, media decoding and large projects need memory/performance testing.
5. **Input:** A controller-first interface is required; a pointer-only desktop design would be unsuitable.
6. **Licensing:** Preserve LGPL-3.0 notices and source obligations for any Scratch Everywhere code reused or modified.

## Current status

Planning/architecture only. The native editor UI, project model, archive layer, runtime bridge and PKG have not yet been implemented or tested.
