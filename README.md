# Scratch PS4

<p align="center">
  <strong>Scratch 3.0 — native PlayStation 4 port in development</strong><br>
  The goal is the full Scratch 3.0 authoring and runtime experience in a native PS4 application.
</p>

## Project goal

This project targets the full Scratch 3.0 experience as a native PS4 application. It is not intended to stop at a Scratch-inspired editor, a browser wrapper, or a reduced block demo.

The native application must ultimately support Scratch projects, block editing and execution, sprites, costumes, backdrops, sounds, variables, lists, extensions, and familiar Scratch workspace workflows. See [the native parity architecture and implementation gates](docs/NATIVE_PARITY_ARCHITECTURE.md).

## Current status

- **Known-working native foundation:** the SDL2/OpenOrbis application has previously launched on the target PS4. It currently provides an early editor shell and project/block persistence, not full Scratch 3.0.
- **Official Scratch source:** upstream Scratch editor source is tracked as a reference and compatibility target. Its browser GUI is not the native PS4 application.
- **Browser build:** the published browser version is a development/reference build only. It is not the final native target and is not evidence of native feature parity.

No feature is marked complete for the native app until it is implemented in the native build and verified on console.

## Build and test

- [PS4 native build workflow](.github/workflows/build.yml)
- [Scratch Editor browser/reference build workflow](.github/workflows/scratch-editor-web.yml)
- [Browser reference instructions](PS4-BROWSER-RUNTIME.md)
- [GitHub Actions](../../actions)

A successful CI build confirms compilation and packaging only. It does not prove PS4 firmware compatibility or feature correctness; test on the target console.

## Licensing

Scratch PS4 is independent and unofficial. The integrated Scratch editor source is predominantly AGPL-3.0-only, with package-level licensing exceptions. Preserve upstream license and attribution notices and review obligations before distributing derived components. Scratch is a trademark of the Scratch Foundation; this project is not affiliated with or endorsed by the Scratch Foundation or Sony.

## Browser reference

The published browser editor is available at **[Launch Scratch PS4 reference](https://bubbleyt702.github.io/Scratch-PS4/)**. It is useful for comparing Scratch behavior and project compatibility, but it is not the native deliverable.

PS4 browser compatibility check: [Open the compatibility test](https://bubbleyt702.github.io/Scratch-PS4/ps4-compatibility.html).
