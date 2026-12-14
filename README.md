# 🎨 Scratch PS4

<p align="center">
  <strong>A native Scratch-inspired coding editor for PlayStation 4</strong><br>
  Build, arrange and explore visual code blocks — directly on your PS4.
</p>

<p align="center">
  <img alt="Platform" src="https://img.shields.io/badge/platform-PlayStation%204-003791?logo=playstation&logoColor=white">
  <img alt="Language" src="https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white">
  <img alt="Renderer" src="https://img.shields.io/badge/renderer-SDL2%20%7C%20GLES2-6C5CE7">
  <img alt="Mode" src="https://img.shields.io/badge/mode-offline-brightgreen">
  <img alt="Status" src="https://img.shields.io/badge/status-in%20development-orange">
</p>

---

## ✨ About

**Scratch PS4** is an independent, native C++ project bringing a Scratch-style visual programming experience to jailbroken PlayStation 4 consoles.

The goal is to recreate the familiar Scratch editor workflow with a controller-friendly interface, colorful blocks, a scripting workspace and a stage — without embedding a web browser.

> 🧩 Inspired by the Scratch editor. Built specifically for the PS4.

## 🖥️ Project goals

- 🎨 A modern Scratch-inspired interface with colorful block categories.
- 🧱 A visual block palette and script workspace.
- 🎮 Controller-first navigation and editing.
- 🖼️ Stage and sprite previews.
- 💾 Local, offline project storage.
- ⚡ Responsive rendering with a 60 FPS performance target.

## ✅ Current editor foundation

The project has an evolving native editor foundation. The following capabilities have been implemented in the codebase:

- 📁 Native project browser and project creation/opening foundation.
- 🎭 Stage and sprite preview foundation.
- 🌈 Block category palette.
- 🧩 Controller-driven block placement and selection.
- 🔗 Linear block links.
- 📋 Duplicate and delete operations.
- ↩️ Undo and redo.
- 💾 Project JSON and local editor-state persistence.

Some areas remain incomplete or experimental. This is not yet a complete Scratch 3.0 implementation.

## 🎨 UI and rendering direction

The interface is being developed toward the modern Scratch desktop layout:

- Left-side category and block palette.
- Central scripting workspace.
- Stage and sprite area.
- Code, Costumes and Sounds sections.
- Rounded, colorful blocks and a Scratch-inspired type style.

Rendering uses **SDL2 with the PS4 Piglet/OpenGL ES 2.0 backend**. The project previously reached approximately 60 FPS in a real-console test with its optimized renderer and GPU font atlas. The latest visual changes still need to be retested on hardware; performance can vary by scene and build.

## 🛠️ Technology

| Component | Technology |
|---|---|
| Main language | C++ |
| UI and rendering | SDL2 |
| Graphics backend | Piglet / OpenGL ES 2.0 |
| Target platform | PlayStation 4 |
| Build automation | GitHub Actions |
| Project format | Scratch-shaped JSON plus local editor state |

## 📦 Building

The repository includes a GitHub Actions workflow for building the PS4 package.

1. Open the [Actions tab](../../actions).
2. Select the PS4 build workflow.
3. Run the workflow or inspect the latest build.
4. Download the generated artifact when the workflow succeeds.

A successful CI build confirms compilation and packaging only. It does **not** confirm that the package works correctly on a PS4; console testing is required.

## 🗺️ Roadmap

- [x] Native SDL2 application foundation
- [x] Controller input and editor navigation foundation
- [x] Initial block palette and editing operations
- [x] GPU-accelerated rendering path
- [x] Code, Costumes and Sounds workspace tabs
- [x] Adjustable block-palette width
- [ ] Full resizable three-panel layout and drag handles
- [ ] Modern Scratch-style editor layout
- [ ] Smooth, antialiased Scratch-inspired typography
- [ ] Refined block shapes, edges and UI scaling
- [ ] More complete block connections and workspace navigation
- [ ] Expanded stage, sprite, costume and sound tools
- [x] Initial native block interpreter for supported block types\n- [ ] Nested C-block execution, conditions, multiple independent scripts and broadcast scheduling
- [ ] SB3 import and export

Roadmap items are goals, not claims that the features are already available.

## ⚠️ Compatibility

- Intended for a jailbroken PS4 with a compatible homebrew environment.
- This repository is a work in progress.
- Not every feature of Scratch 3.0 is implemented.
- Do not assume a build is console-tested just because GitHub Actions completed successfully.

## 📜 Credits and licensing

Scratch PS4 is an independent, unofficial project. It is **not affiliated with or endorsed by the Scratch Foundation or Sony**. Scratch is a trademark of the Scratch Foundation.

The project uses SDL2 and the PS4 Piglet/GLES2 backend. Preserve the applicable upstream licenses and notices when redistributing or reusing third-party code and assets. Check the repository's license files for the exact terms that apply.

---

<p align="center">
  Made for curious minds and creative coding on PlayStation 4. 🎮🧩
</p>
