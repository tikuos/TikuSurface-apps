#!/usr/bin/env python3
# Authors: Ambuj Varshney <ambuj@tiku-os.org>
# SPDX-License-Identifier: Apache-2.0
"""Build TikuMarkup with the Reader-enabled ESP32-P4X SDK."""
import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile
from zipfile import ZipFile

READER = Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, required=True)
    parser.add_argument("--cross", default="riscv32-esp-elf-")
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as stage:
        work = Path(stage)
        sdk = work / "sdk"
        with ZipFile(args.sdk) as archive:
            if "include/tiku_html_document.h" not in archive.namelist():
                parser.error("TikuMarkup requires a Reader-enabled P4X SDK with the HTML kit")
            archive.extractall(sdk)
        manifest = READER / "reader.manifest"
        fields = dict(line.split("=", 1) for line in manifest.read_text().splitlines())
        (work / "tiku_reader_package_name.h").write_text(
            "#define TIKU_READER_PACKAGE_NAME " + json.dumps(fields["name"]) + "\n")
        cli = [sys.executable, sdk / "app_sdk.py"]
        module = work / fields["module"]
        subprocess.run([*cli, "build", "--cross", args.cross, "-D", "TIKU_READER_BOARD=1",
                        "-I", work, "-o", module, *sorted(READER.glob("*.c"))], check=True)
        subprocess.run([*cli, "package", module, manifest, "-o", args.output.resolve()], check=True)


if __name__ == "__main__":
    main()
