#!/usr/bin/env python3
"""Run PlatformIO from an active installation or the IDE's default environment."""

import importlib.util
import os
from pathlib import Path
import shutil
import subprocess
import sys


def platformio_command():
    if importlib.util.find_spec("platformio") is not None:
        return [sys.executable, "-m", "platformio"]

    executable = "python.exe" if os.name == "nt" else "python"
    directory = "Scripts" if os.name == "nt" else "bin"
    python = Path.home() / ".platformio" / "penv" / directory / executable
    if python.is_file():
        return [str(python), "-m", "platformio"]

    pio = shutil.which("pio")
    if pio is not None:
        return [pio]

    raise SystemExit(
        "PlatformIO was not found; install it with 'python -m pip install platformio'"
    )


def main():
    completed = subprocess.run([*platformio_command(), *sys.argv[1:]], check=False)
    return completed.returncode


if __name__ == "__main__":
    raise SystemExit(main())
