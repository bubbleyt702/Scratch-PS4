# PS4 runtime integration adapter

This directory is the browser-host integration layer for the official Scratch GUI.
It provides DualShock-compatible Gamepad API input, IndexedDB project persistence,
and SB3 file import/export hooks. The SB3 codec is injected by the host so the
official Scratch VM/storage serializer remains authoritative.

## Current boundary

The official Scratch GUI is a browser application. The existing PS4 package is
a native SDL2/OpenOrbis application and does not contain a browser engine or
JavaScript runtime. This adapter is compiled and checked in CI, but it is not
yet loaded inside the native PKG. A PS4-compatible embedded browser host and a
native-to-browser filesystem/input bridge are still required for a standalone
Scratch GUI PKG.

The native v2.2 editor remains the fallback. Do not describe a web artifact as
a PS4 PKG or as console-tested.

## Integration contract

The GUI host should instantiate DualShockGamepad, route scratch-ps4-input to
its focus manager, and use ProjectStorage for archive autosave/recovery.
Connect importSb3 and exportSb3 to the upstream Scratch VM/storage codec.
A future native host can implement the same contract using SDL controller
events and /data/Scratch-PS4/Projects, with browser messages passed through an
explicitly implemented bridge.
