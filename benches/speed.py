#!/usr/bin/env python3
"""Measures ./bp against backpressure's release and writes benches/speed.json.

    python3 benches/speed.py             15 runs of each
    python3 benches/speed.py --runs N

The README's speed table is generated from that file: run `just cog` afterwards. The backpressure
release and the repositories to measure are downloaded into target/bench the first time. Close
other programs before running it.
"""

import argparse
import json
import os
import pathlib
import platform
import statistics
import subprocess
import time

root = pathlib.Path(__file__).resolve().parent.parent
work = root / "target" / "bench"
BASELINE = "0.3.0"
REPOSITORIES = [
    ("backpressure", "https://github.com/joshuadavidthomas/backpressure", "2ff7c1fcd8cb07373876836628b494e6b2454675"),
    ("django-language-server", "https://github.com/joshuadavidthomas/django-language-server", "294da32fcce62c2e515c5c955c9687543ad6c93f"),
    ("uv", "https://github.com/astral-sh/uv", "357985fe7704e882ea1a31a32a441336222b53dc"),
]


def baseline() -> pathlib.Path:
    """backpressure's own release build."""
    path = work / f"backpressure-{BASELINE}" / "bp"
    if not path.exists():
        path.parent.mkdir(parents=True, exist_ok=True)
        arch = {"x86_64": "amd64", "aarch64": "arm64"}.get(platform.machine(), platform.machine())
        archive = path.parent / "bp.tar.gz"
        name = f"bp_{platform.system().lower()}_{arch}.tar.gz"
        url = f"https://github.com/joshuadavidthomas/backpressure/releases/download/v{BASELINE}/{name}"
        subprocess.run(["curl", "-fsSL", "-o", archive, url], check=True)
        subprocess.run(["tar", "-xzf", archive, "-C", path.parent, "bp"], check=True)
    return path


def checkout(name: str, url: str, commit: str) -> pathlib.Path:
    path = work / "repositories" / f"{name}-{commit[:12]}"
    if not (path / ".git" / "FETCH_HEAD").exists():
        subprocess.run(["git", "init", "-q", path], check=True)
        subprocess.run(["git", "-C", path, "fetch", "-q", "--depth", "1", url, commit], check=True)
    subprocess.run(["git", "-C", path, "checkout", "-q", "-f", commit], check=True)
    return path


def run(bp: pathlib.Path, directory: pathlib.Path, env: dict[str, str]) -> tuple[float, float]:
    """Milliseconds and peak megabytes of one report."""
    start = time.perf_counter()
    child = subprocess.Popen([bp, "report", "--json"], cwd=directory, env=env, stdout=subprocess.DEVNULL)
    _, status, usage = os.wait4(child.pid, 0)
    elapsed = time.perf_counter() - start
    child.returncode = os.waitstatus_to_exitcode(status)
    if child.returncode != 0:
        raise SystemExit(f"{bp} failed in {directory}")
    unit = 1 if platform.system() == "Darwin" else 1024  # Linux counts in KiB
    return elapsed * 1e3, usage.ru_maxrss * unit / 1e6


def machine() -> str:
    if platform.system() == "Darwin":
        chip = subprocess.run(["sysctl", "-n", "machdep.cpu.brand_string"], capture_output=True, text=True, check=True).stdout.strip()
    else:
        chip = platform.processor() or platform.machine()
    return f"{os.cpu_count()}-core {chip}"


def main() -> None:
    parser = argparse.ArgumentParser(description="Measure bp against backpressure.")
    parser.add_argument("--runs", type=int, default=15)
    runs = parser.parse_args().runs

    # Nothing of the user's own setup may change the results.
    env = {k: v for k, v in os.environ.items() if not k.startswith("BP_")}
    env["BP_LANGS_DIR"] = os.environ.get("BP_LANGS_DIR") or str(root / "target" / "test-langs")
    env["XDG_CONFIG_HOME"] = str(root / "target" / "no-config")
    programs = {"backpressure": baseline(), "bloodpressure": root / "bp"}
    packs = [arg for pack in sorted((root / "langs").glob("*/pack.toml")) for arg in ("--path", str(pack.parent))]
    subprocess.run([programs["bloodpressure"], "lang", "add", *packs], env=env, check=True, stdout=subprocess.DEVNULL)

    rows = []
    for name, url, commit in REPOSITORIES:
        directory = checkout(name, url, commit)
        reports = [json.loads(subprocess.run([bp, "report", "--json"], cwd=directory, env=env, capture_output=True, check=True).stdout) for bp in programs.values()]
        if reports[0] != reports[1]:
            raise SystemExit(f"the two programs disagree about {name}")
        samples = {program: [] for program in programs}
        for i in range(runs):
            for program in list(programs)[:: 1 if i % 2 else -1]:  # take turns going first
                samples[program].append(run(programs[program], directory, env))
        row = {"repository": name, "url": url, "commit": commit, "files": reports[0]["overview"]["files"]}
        for program, taken in samples.items():
            ms, mb = zip(*taken)
            row[program] = {"ms": round(statistics.median(ms), 1), "mb": round(statistics.median(mb), 1)}
        rows.append(row)
        print(name, row["files"], *(f"{p}: {row[p]['ms']} ms, {row[p]['mb']} MB" for p in programs), sep="  ")
    result = {"machine": machine(), "runs": runs, "backpressure": BASELINE, "rows": rows}
    (root / "benches" / "speed.json").write_text(json.dumps(result, indent=2) + "\n")


if __name__ == "__main__":
    main()
