# Scratch PS4

A full, offline-first Scratch 3.0 editor for jailbroken PlayStation 4.

This project targets the **editor**, not only a Scratch project player. The goal is to create, edit, run, save, import and export Scratch 3 projects locally on the PS4.

## Project status

**Pre-port / engine integration research.** No PS4 PKG has been built or tested yet.

The repository is being developed in stages. A successful GitHub Actions build will not be described as PS4-working until it has been installed and tested on real hardware.

## Target features

- Full Scratch 3.0 editor interface: blocks palette, scripting workspace, stage, sprite list, costumes and sounds.
- Scratch 3 project runtime and extensions supported by the chosen editor build.
- Offline-first operation after installation; no Scratch account or cloud connection required for local projects.
- Local project browser with create, open, rename, duplicate and delete.
- Import and export standard `.sb3` files.
- Local autosave and recovery.
- DualShock 4 navigation and pointer support, with optional USB keyboard and mouse.
- Project data stored under `/data/Scratch-PS4/`.

## Technical direction

Scratch's editor is a web application. The PS4 homebrew SDK does not provide a modern browser engine by itself, so the project is evaluating a WebKit-based host rather than attempting to recreate Scratch's editor in SDL.

[OrbisWeb](https://github.com/iHaiDeeZ/OrbisWeb) is a PS4 WebKit implementation with JavaScript, WebAssembly and WebGL support. Its source and build process are being evaluated as the possible rendering host. The Scratch GUI source is maintained in the [Scratch Editor monorepo](https://github.com/scratchfoundation/scratch-editor).

The existing [PS4 Calculator](https://github.com/bubbleyt702/PS4-Calculator) repository is the reference for the known OpenOrbis + SDL2 package workflow. Its packaging files will be reused only where they remain technically appropriate.

See [docs/PORTING_PLAN.md](docs/PORTING_PLAN.md) for the staged plan and current technical risks.

## Build and testing

A PKG workflow will be added after the WebKit host integration path is validated. Until then, this repository does not claim to produce a working Scratch editor PKG.

Every milestone must pass:
1. Source/build validation in GitHub Actions.
2. PKG structure validation.
3. Installation and launch on the target PS4.
4. Feature testing on the console before the milestone is marked complete.

## Version sequence

Automated releases will follow the project version loop:
- `v0.1` through `v0.10`
- then `v1.0`, `v1.1`, and onward
- after `v1.12`, continue at `v2.0`; after `v2.12`, continue at `v3.0`

## Licensing

Scratch Editor components are licensed under AGPL-3.0-only. OrbisWeb is GPL-2.0-or-later. Any code or assets imported from those projects must retain their required notices and license terms. Scratch is a trademark of the Scratch Foundation; this is an independent, unofficial homebrew project and is not affiliated with or endorsed by the Scratch Foundation or Sony.
