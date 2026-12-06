#!/usr/bin/env python3
"""Copy the CAN message library to a Flipper Zero over USB.

Two copies go on the Flipper's SD card:
  /ext/apps_data/can_tools/  the files in Flipper/, where the CAN Tools app looks
  /ext/CAN-Messages/         the whole library except Tools/, so it's stored on
                             the Flipper as well as in the repo

A file already on the Flipper with the same contents is skipped. Every file
written is checked afterwards against its MD5 hash. Nothing on the Flipper is
deleted except the old copy of a file that's being replaced.

Close qFlipper first: only one program can use the Flipper's USB port.
Run:   python Library/CAN-Messages/Tools/upload_to_flipper.py [--port COM8] [--dry-run]
Needs: pip install pyserial
"""

from __future__ import annotations

import argparse
import hashlib
import re
import sys
import time
from pathlib import Path

import serial
from serial.tools import list_ports

ROOT = Path(__file__).resolve().parents[1]  # Library/CAN-Messages
APP_DIR = "/ext/apps_data/can_tools"
MIRROR_DIR = "/ext/CAN-Messages"
FLIPPER_USB = (0x0483, 0x5740)  # the Flipper's USB vendor and product IDs
PROMPT = b">: "
CHUNK = 4096


class FlipperCLI:
    """The Flipper's text command line, over its USB serial port."""

    def __init__(self, port_name: str):
        self.port = serial.Serial(port_name, 230400, timeout=0.1)
        time.sleep(0.3)
        self.port.reset_input_buffer()
        self.port.write(b"\r")
        self._read_until([PROMPT], 8)

    def close(self):
        self.port.close()

    def _read_until(self, tokens: list[bytes], timeout: float) -> bytes:
        buf = b""
        end = time.time() + timeout
        while time.time() < end:
            chunk = self.port.read(self.port.in_waiting or 1)
            if chunk:
                buf += chunk
                if any(buf.endswith(t) for t in tokens):
                    return buf
        raise TimeoutError(f"no answer from the Flipper; last output: {buf[-200:]!r}")

    def run(self, command: str, timeout: float = 10) -> str:
        self.port.reset_input_buffer()
        self.port.write(command.encode() + b"\r")
        out = self._read_until([PROMPT], timeout).decode(errors="replace")
        lines = out.replace("\r", "").split("\n")[1:]  # the first line echoes the command
        return "\n".join(l for l in lines if l.strip() not in ("", ">:")).strip()

    def md5(self, path: str) -> str | None:
        m = re.search(r"\b[0-9a-f]{32}\b", self.run(f"storage md5 {path}"))
        return m.group(0) if m else None

    def mkdir(self, path: str):
        self.run(f"storage mkdir {path}")  # says "already exists" when it does; that's fine
        if "Directory" not in self.run(f"storage stat {path}"):
            raise RuntimeError(f"could not make the folder {path}")

    def write_file(self, path: str, data: bytes):
        self.run(f"storage remove {path}")  # write_chunk appends, so start empty
        for i in range(0, len(data), CHUNK):
            part = data[i:i + CHUNK]
            self.port.reset_input_buffer()
            self.port.write(f"storage write_chunk {path} {len(part)}\r".encode())
            answer = self._read_until([b"Ready\r\n", PROMPT], 10)
            if not answer.endswith(b"Ready\r\n"):
                raise RuntimeError(f"{path}: {answer.decode(errors='replace').strip()}")
            self.port.write(part)
            answer = self._read_until([PROMPT], 30)
            if b"error" in answer.lower():
                raise RuntimeError(f"{path}: {answer.decode(errors='replace').strip()}")


def find_port() -> str | None:
    for p in list_ports.comports():
        if (p.vid, p.pid) == FLIPPER_USB:
            return p.device
    return None


def plan() -> list[tuple[Path, str]]:
    """(local file, Flipper path) for every file to copy."""
    files = [(f, f"{APP_DIR}/{f.name}") for f in sorted((ROOT / "Flipper").glob("*.dbc"))]
    for f in sorted(ROOT.rglob("*")):
        rel = f.relative_to(ROOT)
        if f.is_file() and rel.parts[0] != "Tools" and "__pycache__" not in rel.parts:
            files.append((f, f"{MIRROR_DIR}/{rel.as_posix()}"))
    for _, remote in files:
        if " " in remote:
            raise ValueError(f"no spaces allowed in Flipper paths: {remote}")
    return files


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--port", help="serial port, such as COM8 (found automatically if left out)")
    parser.add_argument("--dry-run", action="store_true", help="list what would be copied")
    args = parser.parse_args()

    files = plan()
    if args.dry_run:
        for local, remote in files:
            print(f"{local.relative_to(ROOT)}  ->  {remote}")
        print(f"{len(files)} files")
        return 0

    port = args.port or find_port()
    if not port:
        print("No Flipper found on USB. Plug it in, unlock it, and close qFlipper.")
        return 1
    cli = FlipperCLI(port)
    try:
        folders = set()
        for _, remote in files:
            parts = remote.split("/")[:-1]  # ['', 'ext', 'a', 'b']
            folders.update("/".join(parts[:n]) for n in range(3, len(parts) + 1))
        for folder in sorted(folders, key=lambda f: f.count("/")):
            cli.mkdir(folder)
        written = skipped = 0
        for local, remote in files:
            data = local.read_bytes()
            want = hashlib.md5(data).hexdigest()
            if cli.md5(remote) == want:
                skipped += 1
                continue
            cli.write_file(remote, data)
            if cli.md5(remote) != want:
                raise RuntimeError(f"{remote}: MD5 doesn't match after writing")
            written += 1
            print(f"wrote {remote} ({len(data)} bytes)")
        print(f"Done on {port}: {written} written, {skipped} already up to date, all checked by MD5.")
    finally:
        cli.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
