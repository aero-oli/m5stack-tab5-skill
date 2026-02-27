#!/usr/bin/env python3
"""Scaffold a new PlatformIO Tab5 project in the current directory.

Usage:
  python3 scripts/scaffold_platformio_tab5.py <project_dir>

Creates:
  <project_dir>/platformio.ini
  <project_dir>/src/main.cpp

This script is intentionally minimal so Codex can run/modify it safely.
"""

from __future__ import annotations
import shutil
from pathlib import Path
import sys

ASSETS_DIR = Path(__file__).resolve().parent.parent / "assets"

def main() -> int:
    if len(sys.argv) != 2:
        print("Usage: python3 scripts/scaffold_platformio_tab5.py <project_dir>")
        return 2

    project_dir = Path(sys.argv[1]).resolve()
    project_dir.mkdir(parents=True, exist_ok=True)
    (project_dir / "src").mkdir(parents=True, exist_ok=True)

    shutil.copy2(ASSETS_DIR / "platformio.ini", project_dir / "platformio.ini")
    shutil.copy2(ASSETS_DIR / "src_main.cpp", project_dir / "src" / "main.cpp")

    print(f"Created Tab5 PlatformIO project at: {project_dir}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
