# Scratch PS4

A native, offline-first Scratch 3.0 editor for jailbroken PlayStation 4.

**No browser engine, WebKit, HTML UI, or remote editor.** The application is intended to be a native C++ PS4 homebrew program. Its editor interface, project handling, rendering, input and storage will run locally.

## Project status

**Architecture reset — native editor implementation not started.** No working editor PKG has been built or tested yet.

A Scratch project player is not the goal. The target is a visual programming editor that can create and modify projects on the PS4.

## Native editor target

- Native C++ application using the PS4 homebrew toolchain.
- Native block palette and draggable block workspace.
- Native stage renderer and sprite list.
- Sprite, backdrop, costume and sound management.
- Scratch-compatible project runtime.
- Local project creation, editing, save and autosave.
- Import and export standard `.sb3` project archives.
- DualShock 4 controls, with optional USB keyboard and mouse.
- Offline operation; no Scratch account or network connection required for normal editing.

## Technical architecture

### Native application and UI

Use the existing PS4 Calculator project as the reference for the known OpenOrbis/SDL2 build and packaging workflow. The new editor will use native C++ UI drawing and input handling; SDL2 is a candidate for windowing, input and 2D drawing, subject to verification against the Calculator build.

The UI will be purpose-built for a TV and controller. It will not embed Scratch GUI or a browser.

### Scratch runtime

Evaluate integrating the C++ runtime from [Scratch Everywhere](https://github.com/ScratchEverywhere/ScratchEverywhere), which already targets PS4 and runs Scratch 3 projects. It is a runtime foundation, not an editor; the visual editor and project authoring layer must be developed separately.

Preserve the upstream LGPL-3.0 license and notices for any reused or modified code. Track unsupported opcodes and platform limitations rather than claiming complete Scratch compatibility prematurely.

### Project format

Scratch 3 projects use `.sb3` archives containing project JSON and media assets. The native project layer must:
- Read and write the archive format.
- Preserve sprite, costume, sound, variable, list, block and target data.
- Keep unknown or not-yet-editable fields when saving, to avoid damaging projects.
- Support local project folders and recovery backups.

Planned user data root:

```
/data/Scratch-PS4/
  Projects/
  Backups/
  Assets/
  Settings/
  Cache/
```

## Milestones

- `v0.1`: native PS4 app shell, input and drawing proof.
- `v0.2`: local project browser and `.sb3` archive reader.
- `v0.3`: stage renderer, sprites and asset loading.
- `v0.4`: native block palette and workspace interaction.
- `v0.5`: block editing, connections, snapping and undo/redo.
- `v0.6`: connect editor data to the C++ Scratch runtime.
- `v0.7`: save, reopen, import and export projects.
- `v0.8`: costumes, sounds, variables, lists and backdrop editing.
- `v0.9`: controller usability, keyboard/mouse support and stability.
- `v0.10`: feature-complete first native editor candidate.
- `v1.0`: first complete milestone verified on the user's PS4.

The sequence continues `v1.1` through `v1.12`, then `v2.0`, following the project's release loop.

## Build and testing

GitHub Actions will build the PKG using a verified native PS4 toolchain. Build success is not the same as console success. A milestone is only marked PS4-tested after installation and feature testing on real hardware.

## Licensing and attribution

Scratch is a trademark of the Scratch Foundation. This is an independent, unofficial homebrew project and is not affiliated with or endorsed by the Scratch Foundation or Sony. Any reused runtime code and assets must retain their upstream licenses and notices.
