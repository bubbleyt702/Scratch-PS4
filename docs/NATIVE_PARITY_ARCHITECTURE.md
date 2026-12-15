# Native Scratch 3.0 parity architecture

## Product requirement

Deliver the Scratch 3.0 editor and runtime as a **native PS4 application**. The browser build is a reference and compatibility oracle only; it is not the final application and must not be embedded as a web wrapper and presented as native.

"Parity" means preserving the user-visible Scratch workflows and project behavior: the familiar editor layout, block shapes and connections, fields and inputs, drag/drop and keyboard/controller editing, sprite/stage model, costumes, sounds, variables/lists/broadcasts, project save/load, and script execution. It also means opening and exporting ordinary Scratch 3 SB3 projects without silently discarding data.

A native implementation will not literally run React/DOM components as native widgets. The GUI layer must be ported to SDL2/native rendering and input. Official Scratch source remains the behavioral and compatibility reference. Differences must be tracked explicitly rather than hidden behind a "complete" label.

## Current baseline (not feature-complete)

- src/main.cpp: SDL2/Piglet native rendering and controller-driven editor shell.
- src/project_store.*: local project folders and a limited editor block persistence format.
- .github/workflows/build.yml: OpenOrbis PKG build/release workflow.
- vendor/scratch-editor: upstream Scratch editor source reference.
- browser-runtime: browser reference build; not part of the native runtime.

The existing native editor is a useful launch/render/input baseline, not a full Scratch implementation. Preserve its known-working SDL2 rectangle rendering path; do not reintroduce the old 1x1-texture rectangle workaround that caused startup crashes.

## Runtime and source strategy

### Official sources to track

Keep upstream Scratch editor source pinned and record the exact commit used for each compatibility update. Use official source as the authority for:

- Block opcode definitions, input/field schemas, connection rules and toolbox/category metadata.
- Scratch project serialization and SB3 asset conventions.
- Runtime behavior, including threads, broadcasts, clones, variables, lists, events, sensing, operators and extensions.
- Sprite/costume/stage semantics and paint/audio workflows.

Retain required upstream license notices and perform license review before distributing derived code. The upstream Scratch GUI/VM is predominantly AGPL-3.0-only.

### Native execution boundary

The PS4 executable remains a native OpenOrbis application using SDL2/Piglet and native controller, input, audio and storage APIs. Do not make the final product depend on OrbisWeb, a remote website, or an embedded browser.

The Scratch VM is JavaScript, but it cannot be assumed to drop directly into an embedded JavaScript engine: its dependency graph includes browser-oriented rendering, audio, storage, worker and DOM-facing integrations. The runtime spike must isolate the VM execution core from those adapters. Evaluate an embedded ECMAScript engine (QuickJS is a candidate, not yet approved) for the portable execution layer. Replace browser-specific adapters with native host services. If the VM cannot be hosted reliably, implement a compatibility runtime against upstream opcode and behavior specifications; do not claim upstream VM reuse unless it is actually running.

The native GUI is a separate SDL2 implementation of the Scratch workspace. It must use upstream block metadata and serialization semantics, not the current simplified linear block list. It needs proper block geometry, connection types, snapping, nested inputs, shadow blocks, fields, comments, zoom/pan, selection and drag/drop.

## Implementation gates

Each gate must have source-level tests and a PS4 build. A gate is not console-verified until the user tests that build on their PS4.

### Gate 0 — native runtime feasibility spike

- Build a small embedded-JavaScript-engine test for the OpenOrbis target, or document a concrete toolchain blocker.
- Demonstrate that the engine can load and execute a deterministic Scratch-compatible script with native callbacks.
- Measure memory, startup time and frame-time impact on PS4 hardware.
- Identify and isolate VM dependencies on DOM, Canvas, WebGL, Web Audio, IndexedDB, Web Workers and browser networking.
- Decision record: embedded VM adaptation versus a native compatibility runtime. No guessed compatibility claims.

### Gate 1 — canonical Scratch project model

- Replace the current limited editor-only block representation with a lossless project model for targets, blocks, inputs, fields, variables, lists, broadcasts, comments, monitors, extensions, costumes and sounds.
- Implement SB3 ZIP import/export, including asset preservation and validation.
- Round-trip fixtures: import → save → export → compare project JSON and asset hashes.
- Unknown fields/opcodes/assets must be preserved where possible; unsupported executable features must be reported, not silently deleted.

### Gate 2 — native Scratch workspace

- Rebuild the Scratch workspace interaction model in SDL2: block shapes, typed connections, snapping, nested C-blocks, shadow blocks, fields, dropdowns, text/number editors, comments, context menus, zoom and pan.
- Support controller and keyboard/mouse input.
- Match Scratch category colors, toolbox organization, block labels and core visual conventions.
- Validate connection behavior and serialized graphs against upstream fixtures.

### Gate 3 — Scratch execution

- Implement the Scratch scheduler/thread model, green-flag and stop-all behavior, waits, loops, conditionals, broadcasts, clones, variables/lists, sensing and operators.
- Run multiple scripts concurrently with deterministic stop/reset behavior.
- Use upstream Scratch VM fixtures as behavioral tests.

### Gate 4 — stage, sprites and assets

- Native stage renderer with Scratch coordinate system, layers, rotation styles, effects and backdrop switching.
- Sprite creation, selection, duplication, deletion and properties.
- Costume and backdrop import, thumbnailing and editing.
- Sound import, playback, volume and timing.
- Preserve costume/sound assets through SB3 round trips.

### Gate 5 — Scratch workflows and extensions

- Undo/redo, copy/paste/duplicate/delete, block search, autosave/recovery and project browser.
- Variables and lists editor, broadcasts, monitors and project settings.
- Extension architecture with explicit support status and native adapters. Extensions requiring browser-only APIs must be reported unsupported until ported.

### Gate 6 — compatibility and console verification

- Run a curated suite of official/sample SB3 projects.
- Verify import, edit, run, save, close, reopen and export on PS4.
- Test large projects, asset-heavy projects and controller navigation.
- Record frame time, memory use, crash logs and known limitations.
- Publish a release only with an accurate feature matrix; CI success is not console verification.

## Engineering rules

- Keep native and browser workflows separate. The browser workflow may validate behavior but must never be described as the native PKG.
- Prefer complete, testable subsystems over cosmetic placeholder controls.
- Keep the last console-tested PKG usable as a fallback.
- Do not replace the existing stable renderer without a measured reason and regression test.
- Never mark a fix or feature as working on PS4 until it has been tested on the user's console.
- Update this document and the feature matrix whenever a gate changes status.


## Bundled WinePS4 execution route (preferred feasibility candidate)

The user's required launch behavior is a single PS4 PKG: selecting Scratch on the PS4 home screen must start Scratch automatically, without asking the user to install or launch WinePS4 separately. A native Orbis launcher may host a bundled WinePS4 runtime and launch the official Windows Scratch Desktop build. This is a native PS4 package/runtime integration, but Scratch's editor UI itself remains the official Electron application running through Wine; do not describe the editor as a native SDL2 rewrite.

The current WinePS4 source has a critical Chromium constraint. Its one-process compatibility mode adds the flags --single-process, --no-sandbox, --in-process-gpu, --disable-gpu and --disable-breakpad to Chromium/CEF/Electron applications. Its process selector also sends Chromium web helpers and selected launchers to wineps4-lite.bin, which omits Mesa. This is suitable for CPU-rendered launcher pages, not yet suitable for Scratch's GPU-backed stage. The full WinePS4 image includes Mesa RADV/Vulkan and EGL + desktop OpenGL through Zink, but that does not prove Electron's WebGL path works.

Scratch Desktop is an Electron application. The current upstream scratch-desktop package manifest reports Electron 42.11.18 and Scratch Desktop 3.32.0. Treat this as a pinned test candidate, not a guarantee of compatibility with WinePS4.

### Required prototype gates

1. Build a minimal Windows Electron test app that opens a WebGL context and renders a deterministic animated scene. Include a CPU-rendered fallback and a visible status readout so GPU acceleration can be distinguished from software rendering.
2. Build a Scratch-specific WinePS4 variant/profile. Keep Chromium within the PS4 process budget, but test removing the --disable-gpu flag while retaining the single-process/no-sandbox/in-process-GPU constraints. Route the Scratch Electron process to the full Mesa-enabled image; leave unrelated Windows background services on the lite image. Do not globally disable the lite image unless memory measurements justify it.
3. Test on the user's base PS4: launch, GPU context creation, correct rendering, input, audio, stability, memory use and frame pacing. Record Wine logs and frame-time measurements. A successful CI build is not a console pass.
4. Only after the WebGL probe passes, launch the official Scratch Desktop build and test its editor, stage, block workspace, project open/save and controller/keyboard input.
5. Integrate the tested runtime and Scratch Desktop into one PS4 PKG with a direct launcher. Keep the existing SDL2/OpenOrbis build as a separate fallback until the bundled runtime passes console testing.

### Known risks and constraints

- The PS4 app process budget and shared memory limit are hard constraints; Electron's Chromium renderer, GPU and helper behavior may exceed them even in single-process mode.
- Removing --disable-gpu may expose driver, ANGLE, Vulkan/OpenGL or Electron-version incompatibilities. The available Zink path is not proof of WebGL support.
- The PS4's WinePS4 full image is substantially larger than its lite image. Keep helper routing selective and measure memory before expanding it.
- If Electron WebGL cannot pass the probe, do not force a Scratch Desktop package. Resume the native SDL2 implementation using official Scratch formats and behavior as its reference.
- Preserve Scratch's AGPL-3.0-only notices and WinePS4's LGPL and third-party notices in any distributed combined package.

Source references: [WinePS4 build instructions](https://github.com/iHaiDeeZ/WinePS4/blob/main/docs/BUILDING.md), [WinePS4 notes](https://github.com/iHaiDeeZ/WinePS4/blob/main/NOTES.md), [WinePS4 process/image selection](https://github.com/iHaiDeeZ/WinePS4/blob/main/port/ps4_spawn_desk.c), and [Scratch Desktop package manifest](https://github.com/scratchfoundation/scratch-desktop/blob/develop/package.json).
