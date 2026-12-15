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
