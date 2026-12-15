# Scratch Editor source integration

This branch integrates the official Scratch Editor monorepo as a pinned Git submodule at `vendor/scratch-editor`. It brings in the real Scratch GUI, Scratch Blocks, Scratch VM, Scratch Renderer, Scratch Paint, Scratch Storage, and SVG renderer source rather than reimplementing those systems in the old native C++ editor.

## Source pin

- Upstream: https://github.com/scratchfoundation/scratch-editor
- Pinned commit: `2968f1b6648ab9f54822f455ad099add4a2186d3`
- Upstream version at this pin: 16.1.0
- The submodule is pinned for reproducible builds. Update it deliberately, then rerun CI.

## Build and test

The `Scratch Editor web build` GitHub Actions workflow checks out the pinned submodule, installs its npm workspaces, and runs the upstream production build. The generated browser editor is uploaded as a workflow artifact for inspection.

A successful web build is not a PS4 PKG. The existing PS4 package is a native SDL2 program and has no embedded browser engine. The official Scratch GUI is a React/browser application; a separate compatible browser runtime and PS4 integration layer are still required before this source can be shipped as a standalone PS4 PKG.

## Licensing

The upstream monorepo is mostly licensed under AGPL-3.0-only. The `packages/scratch-blocks` package is Apache-2.0. Preserve the upstream license files, copyright notices, trademarks, and package-level licensing when modifying or redistributing the integrated editor. See `vendor/scratch-editor/LICENSE` and each package's own `LICENSE` file for the exact terms.

Scratch PS4 is an independent, unofficial project and is not affiliated with or endorsed by the Scratch Foundation or Sony.
