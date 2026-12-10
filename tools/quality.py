#!/usr/bin/env python3
"""Cross-platform formatting and static-analysis commands."""

import argparse
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parent.parent
SOURCE_SUFFIXES = {".c", ".cc", ".cpp", ".cxx"}
FORMATTED_SUFFIXES = SOURCE_SUFFIXES | {".h", ".hh", ".hpp", ".hxx"}


def project_files(roots, suffixes):
    return [
        str(path.relative_to(ROOT))
        for root in roots
        for path in sorted((ROOT / root).rglob("*"))
        if path.is_file() and path.suffix in suffixes
    ]


def run_tool(name, arguments):
    executable = shutil.which(name)
    if executable is None:
        raise SystemExit(f"{name} was not found on PATH")
    subprocess.run([executable, *arguments], cwd=ROOT, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("command", choices=("format", "format-check", "tidy"))
    args = parser.parse_args()

    if args.command == "tidy":
        files = [
            file
            for file in project_files(("src",), SOURCE_SUFFIXES)
            if Path(file) != Path("src/main.cpp")
        ]
        arguments = [
            "--quiet",
            "--warnings-as-errors=*",
            *files,
            "--",
            "-Iinclude",
            "-Isrc",
        ]
    else:
        files = project_files(("include", "src", "test"), FORMATTED_SUFFIXES)
        arguments = (
            ["--dry-run", "--Werror"] if args.command == "format-check" else ["-i"]
        ) + files

    if not files:
        raise SystemExit("No matching source files found")

    try:
        run_tool("clang-tidy" if args.command == "tidy" else "clang-format", arguments)
    except subprocess.CalledProcessError as error:
        return error.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
