#!/usr/bin/env python3
"""Scaffold a new PlatformIO Tab5 project.

Usage:
  python3 scripts/scaffold_platformio_tab5.py <project_dir> [--force]

Creates:
  <project_dir>/platformio.ini
  <project_dir>/src/main.cpp
"""

from __future__ import annotations

import argparse
import shutil
from pathlib import Path

ASSETS_DIR = Path(__file__).resolve().parent.parent / "assets"


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Scaffold a PlatformIO project for M5Stack Tab5.")
    parser.add_argument("project_dir", help="Destination directory for the new project.")
    parser.add_argument(
        "--force",
        action="store_true",
        help="Overwrite platformio.ini and src/main.cpp if they already exist.",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()

    project_dir = Path(args.project_dir).resolve()
    src_dir = project_dir / "src"
    platformio_ini = project_dir / "platformio.ini"
    main_cpp = src_dir / "main.cpp"

    project_dir.mkdir(parents=True, exist_ok=True)
    src_dir.mkdir(parents=True, exist_ok=True)

    existing = [path for path in (platformio_ini, main_cpp) if path.exists()]
    if existing and not args.force:
        print("Refusing to overwrite existing files. Re-run with --force if that is intended:")
        for path in existing:
            print(f"  - {path}")
        return 1

    shutil.copy2(ASSETS_DIR / "platformio.ini", platformio_ini)
    shutil.copy2(ASSETS_DIR / "src_main.cpp", main_cpp)

    print(f"Created Tab5 PlatformIO project at: {project_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
