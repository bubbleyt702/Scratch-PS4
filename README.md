# 🎨 Scratch PS4

<p align="center">
  <strong>A native Scratch-inspired coding editor for PlayStation 4</strong><br>
  Build, arrange and explore visual code blocks — directly on your PS4.
</p>

<p align="center">
  <img alt="Platform" src="https://img.shields.io/badge/platform-PlayStation%204-003791?logo=playstation&logoColor=white">
  <img alt="Language" src="https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus">
  <img alt="Mode" src="https://img.shields.io/badge/mode-offline-brightgreen">
  <img alt="Status" src="https://img.shields.io/badge/status-in%20development-orange">
</p>

## Project

Scratch PS4 has two development targets:

- **Native editor:** the existing SDL2/OpenOrbis application. This remains the known-working console fallback.
- **Official Scratch editor:** the upstream Scratch 3 GUI, Scratch VM, blocks and renderer, integrated with a browser-side PS4 controller/project bridge.

The official GUI is built and packaged as a browser runtime artifact by GitHub Actions. It is not yet embedded into the native PKG.

## Current editor foundation

The native editor includes a project browser and creation/opening foundation, stage and sprite preview, block category palette, controller-driven block placement, linear block links, duplicate/delete, undo/redo, and local project JSON/editor-state persistence. Some areas remain incomplete or experimental. This is not yet a complete native Scratch 3.0 implementation.

The browser editor build includes the real Scratch GUI and VM plus the PS4 project panel, controller bridge and SB3 import/export adapter. Browser storage currently uses IndexedDB; native `/data` storage is not connected.

## Build and test

- [PS4 native build workflow](.github/workflows/build.yml)
- [Scratch Editor browser build workflow](.github/workflows/scratch-editor-web.yml)
- [Browser runtime instructions](PS4-BROWSER-RUNTIME.md)
- [GitHub Actions](../../actions)

A successful CI build confirms compilation and packaging only. It does not prove PS4 firmware compatibility; test on the target console.

## Licensing

Scratch PS4 is independent and unofficial. The integrated Scratch editor is predominantly AGPL-3.0-only, with package-level licensing exceptions. Preserve all upstream license and attribution notices. Scratch is a trademark of the Scratch Foundation; this project is not affiliated with or endorsed by the Scratch Foundation or Sony.

## Try the browser editor

Open the published Scratch editor: **[Launch Scratch PS4](https://bubbleyt702.github.io/Scratch-PS4/)**.

PS4 browser compatibility check: [Open the compatibility test](https://bubbleyt702.github.io/Scratch-PS4/ps4-compatibility.html).
