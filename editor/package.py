#!/usr/bin/env python3
#
# Tiku Operating System v0.06
# Simple. Persistent. Intelligent.
# http://tiku-os.org
#
# Authors: Ambuj Varshney <ambuj@tiku-os.org>
#
# package.py - Editor package builder
#
# Combines the board editor and shared Stomme sources and selects the heap
# reservation for the target SDK.
#
# SPDX-License-Identifier: Apache-2.0

"""Build the TikuDesktop Editor for a board SDK with the Editor kit and BASIC jobs."""
import argparse
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from zipfile import ZipFile

EDITOR = Path(__file__).resolve().parent


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--sdk", type=Path, required=True)
    p.add_argument("--desktop", help=argparse.SUPPRESS)
    p.add_argument("--foundation", type=Path, default=EDITOR.parents[2]/"foundation")
    p.add_argument("--cross", default="riscv32-esp-elf-")
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--heap-bytes", type=int,
                   help="private heap reservation recorded in the package manifest")
    args = p.parse_args()
    if args.heap_bytes is not None and not 4096 <= args.heap_bytes <= 0x7fffffff:
        p.error("--heap-bytes must fit the board allocator (4096..2147483647)")
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        sdk = work/"sdk"
        with ZipFile(args.sdk) as archive:
            archive.extractall(sdk)
        sys.path.insert(0, str(sdk))
        from app_sdk import S31, board_target
        sources = work/"editor"
        sources.mkdir()
        for directory in (EDITOR, args.foundation/"packages/apps/apps/editor"):
            for path in sorted(directory.iterdir()):
                if path.suffix not in (".c", ".h") or path.name == "tiku_editor_main.c":
                    continue
                dest = sources/path.name
                if dest.exists():
                    raise ValueError(f"Editor source collision: {dest.name}")
                shutil.copy2(path, dest)
        lines = (EDITOR/"editor.manifest").read_text().splitlines()
        heap = args.heap_bytes
        if heap is None:
            heap = 1344 * 1024 if board_target(sdk) == S31 else 2 * 1024 * 1024
        lines.append(f"heap_bytes={heap}")
        manifest = work/"app.manifest"
        manifest.write_text("\n".join(lines)+"\n")
        module = work/"editor.so"
        cli = [sys.executable, sdk/"app_sdk.py"]
        resize = ["-D", "TIKU_EDITOR_SURFACE_RESIZE=1"] if (
            "function tiku_surface_resize" in (sdk/"imports.txt").read_text().splitlines()
        ) else []
        subprocess.run([*cli, "build", "--cross", args.cross, "-D", "TIKU_EDITOR_NATIVE_RUNNER=1",
                        "-D", "SURFACE_APP_JOBS=1", *resize, "-I", sources, "-o", module,
                        *sorted(sources.glob("*.c"))], check=True)
        subprocess.run([*cli, "package", module, manifest, "-o", args.output.resolve()], check=True)


if __name__ == "__main__":
    main()
