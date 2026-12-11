# Scratch PS4 porting plan

## Product definition

The deliverable is the full Scratch 3 editor on PS4. A runtime/player that only opens existing `.sb3` projects is not sufficient.

The first target is an offline editor that can create a project, add sprites and backdrops, build scripts with Scratch blocks, run the project, and save/import/export `.sb3` files.

## Architecture under evaluation

### Scratch editor layer

Use the Scratch Editor monorepo's Scratch GUI and its VM/blocks/renderer dependencies. Build a production static bundle in CI, then package its files locally with the PS4 application. Avoid loading the Scratch website from the internet at runtime.

The upstream Scratch GUI package is AGPL-3.0-only. Preserve license notices and source-offer obligations for any distributed derivative.

### PS4 browser/rendering host

Evaluate adapting OrbisWeb's PS4 WebKit application into a focused Scratch host:
- Start directly in the bundled local editor instead of a general browser home screen.
- Hide browser chrome and expose a small PS4-specific project/file shell.
- Keep the WebKit process, JavaScript runtime and GPU rendering path intact.
- Add a native bridge for project file access only after the editor can launch reliably.

OrbisWeb is GPL-2.0-or-later and its documented build uses WSL/Ubuntu, ps4-kit, and a large dependency stack (GLib, ICU, WebKit, Mesa, and related components). This is materially different from the small OpenOrbis/SDL2 build used by PS4 Calculator. Do not assume the Calculator Makefile can compile WebKit.

### Storage model

Planned user data root:

```
/data/Scratch-PS4/
  Projects/
  Backups/
  Assets/
  Extensions/
  Settings/
  Cache/
```

Projects should remain standard `.sb3` files where possible. Autosave/recovery metadata belongs outside the exported project file.

## Milestones

### v0.1 — engine feasibility
- Pin upstream source revisions and record licenses.
- Reproduce the OrbisWeb build in a clean CI environment.
- Confirm the resulting host can load a locally bundled test page.
- Record memory use and renderer behavior on PS4 firmware 12.52.
- No Scratch editor feature is claimed complete in this milestone.

### v0.2 — Scratch GUI integration
- Build the Scratch GUI static bundle.
- Load it from local package assets in the WebKit host.
- Verify block workspace, stage rendering, audio and sprite library.
- Check memory use on the PS4.

### v0.3 — offline project persistence
- Implement local project listing and creation.
- Save and reopen projects.
- Import and export `.sb3` archives.
- Verify data survives app restarts.

### v0.4 — controller and file workflow
- Map DualShock 4 controls to pointer, click, navigation and keyboard actions.
- Test PS4 on-screen keyboard and USB keyboard/mouse.
- Add safe file dialogs for project import/export.

### v1.0 — first complete editor milestone
- Full editor opens offline.
- Create, edit, run, save, reopen, import and export a project.
- Test on real PS4 hardware and document limitations.

## Risks and gates

1. **WebKit build complexity:** OrbisWeb's documented process uses WSL and a substantial custom toolchain/dependency stack. GitHub-hosted Linux runners may need a dedicated reproducible build strategy.
2. **Firmware compatibility:** OrbisWeb's published testing notes list newer firmware targets than 12.52. Compatibility must be tested, not inferred.
3. **Memory:** A full editor is heavier than a Scratch player. Measure actual PS4 memory consumption before committing to the complete UI.
4. **Offline behavior:** All editor bundles, libraries, fonts and required assets must be packaged. Cloud-only services must not block local editing.
5. **Licensing:** Keep upstream license files, notices and required source availability for modified AGPL/GPL components.
6. **Controller usability:** Scratch is pointer-heavy. A usable controller mapping and optional USB keyboard/mouse path are required.

## Current status

Research only. The repository does not yet contain the WebKit host, Scratch GUI bundle, native bridge, or a working PKG workflow. No feature is considered PS4-tested until the user confirms it on their console.
