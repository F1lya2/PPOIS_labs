"""Exercise the installed entry point using the same stdin as a terminal."""

import subprocess
import sys


def run(commands):
    return subprocess.run(
        [sys.argv[1]], input=commands, text=True, encoding="utf-8",
        capture_output=True, timeout=5, check=True,
    ).stdout


output = run(
    "sort 12 -4 1\nvertex SEA\nvertex HBR\narc SEA HBR\n"
    "inspect SEA\nshow\nquit\nvertex NEVER\nshow\n"
)
for expected in (
    "Quicksort: -4 1 12",
    "Sorting network: -4 1 12",
    "SEA in=0 out=1 total=1",
    "Neighbors in reverse: HBR",
    "Arcs: SEA->HBR",
):
    if expected not in output:
        raise SystemExit(f"Expected {expected!r} in output:\n{output}")
if "NEVER" in output or "variant 14" not in run(""):
    raise SystemExit("Quit or EOF handling failed")
