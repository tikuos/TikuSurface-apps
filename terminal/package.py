#!/usr/bin/env python3
#
# Tiku Operating System v0.06
# Simple. Persistent. Intelligent.
# http://tiku-os.org
#
# Authors: Ambuj Varshney <ambuj@tiku-os.org>
#
# package.py - Terminal package builder
#
# Selects panel geometry and heap size for the target and compiles Stomme
# Terminal with the board keyboard and stream service.
#
# SPDX-License-Identifier: Apache-2.0

"""Package Stomme Terminal for a TikuSurface SDK with the shell stream service."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile
from zipfile import ZipFile

TERMINAL = Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, required=True)
    parser.add_argument("--desktop", help=argparse.SUPPRESS)
    parser.add_argument("--surface", type=Path, default=TERMINAL.parents[2])
    parser.add_argument("--foundation", type=Path, default=None)
    parser.add_argument("--cross", default="riscv32-esp-elf-")
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    foundation = args.foundation or args.surface / "foundation"
    with tempfile.TemporaryDirectory() as temp:
        work = Path(temp)
        sdk = work / "sdk"
        with ZipFile(args.sdk) as archive:
            archive.extractall(sdk)
        sys.path.insert(0, str(sdk))
        from app_sdk import P4X, RA8P1, S31, board_target
        target = board_target(sdk)
        width, height, heap = {P4X: (1024, 600, 3276800), RA8P1: (1024, 600, 3276800),
                               S31: (800, 480, 1773568)}[target]
        flags = ["TIKU_TERM_EXTERNAL_STREAM=1", "TIKU_APP_EMBED=1", "TIKU_TERM_ROWS=20",
                 f"TIKU_TERM_PANEL_WIDTH={width}", f"TIKU_TERM_PANEL_HEIGHT={height}"]
        if target == S31:
            flags.append("TIKU_TERM_FIXED_GRID=1")
        manifest = (TERMINAL / "terminal.manifest").read_text().splitlines()
        manifest.append(f"heap_bytes={heap}")
        app = work / "terminal.app"
        app.write_text("\n".join(manifest) + "\n")
        cli = [sys.executable, sdk / "app_sdk.py"]
        module = work / "terminal.so"
        source = foundation / "packages/apps/apps/terminal/tiku_term.c"
        defines = [arg for flag in flags for arg in ("-D", flag)]
        subprocess.run([*cli, "build", "--cross", args.cross, *defines, "-I", TERMINAL,
                        "-I", args.surface / "shell",
                        "-o", module, source], check=True)
        subprocess.run([*cli, "package", module, app, "-o", args.output.resolve()], check=True)


if __name__ == "__main__":
    main()
