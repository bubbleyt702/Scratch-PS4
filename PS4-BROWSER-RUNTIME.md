# Scratch PS4 browser runtime

## Why this runtime uses an existing PS4 browser

The official Scratch 3 editor is a large React/JavaScript application. Embedding a complete browser engine directly into the existing SDL2/OpenOrbis PKG would mean porting and maintaining a second major runtime inside this project. The practical first target is to run the official editor in a PS4 browser that already provides WebKit, JavaScript, WebGL and Gamepad API support.

The current candidate is [OrbisWeb](https://github.com/iHaiDeeZ/OrbisWeb), which is based on WPE WebKit and advertises WebGL, WebAssembly and standard Gamepad API support. It is a separate homebrew application, not code copied into Scratch PS4. Its published testing notes mention PS4 firmware 13.52 and 14.00; **firmware 12.52 has not been verified**, so compatibility on this console must be tested. OrbisFox is another experimental native browser, but its current README lists important limitations including no WebAssembly and software-only rendering.

## Build output

The `Scratch Editor web build` workflow now assembles a complete browser folder and a ZIP artifact named `scratch-ps4-browser-runtime-<commit>`. It contains the upstream Scratch GUI development entry page, its JavaScript bundles, static block media, the PS4 project panel integration, and a compatibility test page.

A separate manual workflow, **Deploy Scratch PS4 browser runtime**, can publish the same build to GitHub Pages. Before the first deployment, open the repository's **Settings → Pages** and set **Build and deployment → Source** to **GitHub Actions**. Then open **Actions → Deploy Scratch PS4 browser runtime → Run workflow**. The site URL appears in the completed deployment.

## Console test sequence

1. Install and launch OrbisWeb from its official releases. Do not install an unofficial repack.
2. Open the deployed Scratch PS4 site URL in OrbisWeb.
3. Open `ps4-compatibility.html` first. Check Gamepad API, IndexedDB, WebAssembly and WebGL. Press a DualShock 4 button while the page is focused and confirm that its state appears.
4. Open the site's `index.html` page and test editor startup, block palette, stage, project save/import/export and controller actions.
5. Report the exact failure or success on the PS4 Slim 12.52. A browser build passing CI does not establish console compatibility.

The compatibility page is diagnostic only. A missing API or a crash is a browser/runtime compatibility issue, not proof that the Scratch VM or native PS4 editor is broken.

## Current boundary

This is a **browser-hosted Scratch editor**, not yet a standalone Scratch PKG. It uses the separate browser app as its rendering and JavaScript runtime. The existing native SDL2 editor remains available as the known-working fallback. The PS4 project panel currently stores projects through browser IndexedDB; a native `/data` filesystem backend and direct handoff to the native app are not implemented.

## Licensing

The upstream Scratch editor source is predominantly AGPL-3.0-only, with package-level exceptions such as Scratch Blocks under Apache-2.0. Preserve the upstream license and attribution files in the downloaded build. OrbisWeb is a separate GPL-2.0-or-later project and is not bundled here.
