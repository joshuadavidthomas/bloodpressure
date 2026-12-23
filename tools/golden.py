#!/usr/bin/env python3
"""Measures tests/samples with ./bp and compares the results with tests/golden.

Each directory in tests/samples holds the sources of one of backpressure's own tests, and the
golden files are what backpressure itself printed for them. Build bp first, then:

    python3 tools/golden.py            compare
    python3 tools/golden.py --bless    rewrite the golden files with what ./bp prints
    python3 tools/golden.py --bp PATH  use another bp, such as backpressure's

It first builds every pack in langs/ into BP_LANGS_DIR, or target/test-langs, which takes minutes
the first time.
"""

import argparse
import concurrent.futures
import difflib
import os
import pathlib
import subprocess
import sys

root = pathlib.Path(__file__).resolve().parent.parent
samples = root / "tests" / "samples"
golden = root / "tests" / "golden"


def measure(bp: str, env: dict[str, str], directory: pathlib.Path) -> str:
    """Everything bp has to say about the files in `directory`."""
    files = sorted(str(p.relative_to(directory)) for p in directory.rglob("*") if p.is_file())
    commands = [["explain", f] for f in files]
    commands += [
        ["report", "--json", "--by", "function"],
        ["report", "--json", "--by", "file"],
        ["duplicates", "--json", "--min-tokens", "15", "--min-lines", "3"],
        ["duplicates", "--normalized", "--snippet", "--min-tokens", "15", "--min-lines", "3"],
    ]
    out = []
    for command in commands:
        done = subprocess.run([bp, *command], cwd=directory, env=env, capture_output=True, text=True, timeout=30)
        out.append(f"$ bp {' '.join(command)}\n{done.stdout}{done.stderr}[exit {done.returncode}]\n")
    return "\n".join(out)


def main() -> int:
    parser = argparse.ArgumentParser(description="Compare bp with the golden files.")
    parser.add_argument("--bless", action="store_true", help="rewrite the golden files")
    parser.add_argument("--bp", default=str(root / "bp"), help="the bp to run")
    options = parser.parse_args()

    # Nothing of the user's own setup may change the results.
    env = {k: v for k, v in os.environ.items() if not k.startswith("BP_")}
    env["BP_LANGS_DIR"] = os.environ.get("BP_LANGS_DIR") or str(root / "target" / "test-langs")
    env["XDG_CONFIG_HOME"] = str(root / "target" / "no-config")
    env["NO_COLOR"] = "1"
    packs = [arg for pack in sorted((root / "langs").glob("*/pack.toml")) for arg in ("--path", str(pack.parent))]
    subprocess.run([options.bp, "lang", "add", *packs], env=env, check=True, stdout=subprocess.DEVNULL)

    directories = sorted(p for p in samples.iterdir() if p.is_dir())
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        results = list(pool.map(lambda d: measure(options.bp, env, d), directories))
    failed = 0
    for directory, got in zip(directories, results):
        path = golden / f"{directory.name}.txt"
        if options.bless:
            path.parent.mkdir(exist_ok=True)
            path.write_text(got)
        elif got != (want := path.read_text() if path.exists() else ""):
            failed += 1
            sys.stdout.writelines(difflib.unified_diff(want.splitlines(True), got.splitlines(True), str(path.relative_to(root)), "bp", n=1))
    print(f"wrote {len(results)} golden files" if options.bless else f"{len(results) - failed} of {len(results)} as expected")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
