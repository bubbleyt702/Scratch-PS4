# Native Scratch 3.0 port — implementation roadmap

The product target is the full Scratch 3.0 experience in a native PS4 application, not a simplified Scratch-inspired editor and not a browser wrapper. The architecture, compatibility requirements and implementation gates are defined in [NATIVE_PARITY_ARCHITECTURE.md](NATIVE_PARITY_ARCHITECTURE.md).

## Current state

- The SDL2/OpenOrbis app is a known-working native launch/render/input foundation.
- The current project browser, palette and editor block persistence are early foundations only.
- The official Scratch editor source is tracked as a reference and compatibility source.
- The browser build is a separate reference target; it is not the native application.
- Full Scratch 3.0 parity is not implemented.

## Gate status

| Gate | Scope | Status |
|---|---|---|
| 0 | Native JavaScript/runtime feasibility spike | Not started |
| 1 | Lossless Scratch project model and SB3 import/export | Not started |
| 2 | Native Scratch workspace and block semantics | Not started |
| 3 | Scratch execution/runtime | Not started |
| 4 | Stage, sprites, costumes, backdrops and sound | Not started |
| 5 | Authoring workflows, variables/lists and extensions | Not started |
| 6 | Compatibility suite and PS4 verification | Not started |

A gate remains incomplete until its acceptance criteria are met. A GitHub Actions build is not console verification.

## Preserve known-good baseline

The existing SDL2/Piglet native renderer and OpenOrbis package workflow are the starting point. Preserve the SDL_RenderFillRect/fill-geometry path that fixed the earlier startup crash; do not restore the 1x1 GPU texture rectangle implementation. The v2.2 console-tested build is historical baseline evidence, not proof that newer builds work.

See [NATIVE_PARITY_ARCHITECTURE.md](NATIVE_PARITY_ARCHITECTURE.md) for the full technical plan and validation requirements.
