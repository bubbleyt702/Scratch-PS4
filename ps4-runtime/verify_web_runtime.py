#!/usr/bin/env python3
"""Fail the browser-runtime build if required Scratch GUI files are missing."""
from pathlib import Path
import re
import sys

root = Path(sys.argv[1] if len(sys.argv) > 1 else "browser-runtime")
required = [
    root / "index.html",
    root / "standalone.html",
    root / "static" / "blocks-media" / "default",
    root / "ps4-compatibility.html",
]
missing = [str(path) for path in required if not path.exists()]
if missing:
    raise SystemExit("Missing browser runtime files: " + ", ".join(missing))

html = (root / "index.html").read_text(errors="replace")
scripts = re.findall(r'<script[^>]+src=["\']([^"\']+\.js(?:\?[^"\']*)?)["\']', html)
if not scripts:
    raise SystemExit("index.html does not reference a JavaScript bundle")

for script in scripts:
    relative = script.split("?", 1)[0].lstrip("/")
    if not (root / relative).is_file():
        raise SystemExit(f"Missing JavaScript bundle referenced by index.html: {script}")

if not list((root / "static" / "blocks-media" / "default").glob("*")):
    raise SystemExit("Scratch block media directory is empty")

print(f"Browser runtime verified: {root}")
print(f"JavaScript bundles referenced by index.html: {len(scripts)}")
