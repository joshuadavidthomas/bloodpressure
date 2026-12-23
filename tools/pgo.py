#!/usr/bin/env python3
"""Builds ./bp with its C code tuned by a profile of real runs. Needs clang and llvm-profdata.

    python3 tools/pgo.py                 train on tests/samples
    python3 tools/pgo.py DIR...          train on these directories too; the more real code, the better
    python3 tools/pgo.py -o PATH         write the program somewhere else

Most of bp's time goes to Tree-sitter's C code, and a plain `blood build` compiles that without
knowing which branches are common. This builds a bp that counts them, runs it, and builds again
with the counts. The training runs need language packs: the installed ones, or BP_LANGS_DIR.

A Blood package may not set profile flags itself, so they are added by a wrapper around clang.
"""

import argparse
import json
import os
import pathlib
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent

# Adds flags when clang compiles this package's own C files, and when it links.
WRAPPER = """#!/bin/bash
case " $* " in
    *" -c "*{native}/*)
        args=()
        for arg in "$@"; do
            [ "$arg" = "--" ] && args+=({compile}) && added=1
            args+=("$arg")
        done
        [ "$added" ] || args+=({compile})
        exec {clang} "${{args[@]}}" ;;
    *" -c "*|*" -E "*|*" --version "*|*" -dumpmachine "*) exec {clang} "$@" ;;
    *) exec {clang} "$@" {link} ;;
esac
"""


def find_tools():
    """clang and llvm-profdata, which have to be the same version. Some systems name them clang-18."""
    clang = os.environ.get("BLOOD_CC") or shutil.which("clang")
    suffixes = [f"-{n}" for n in range(30, 15, -1)]
    if not clang:
        clang = next(filter(None, (shutil.which(f"clang{s}") for s in suffixes)), None)
    if not clang or not (clang := shutil.which(clang)):
        sys.exit("clang is not installed")
    beside = pathlib.Path(clang).resolve().parent / "llvm-profdata"
    suffix = next((s for s in suffixes if clang.endswith(s)), "")
    profdata = str(beside) if beside.exists() else shutil.which(f"llvm-profdata{suffix}")
    if not profdata and sys.platform == "darwin":
        profdata = subprocess.run(["xcrun", "-f", "llvm-profdata"], capture_output=True, text=True).stdout.strip()
    if not profdata:
        sys.exit(f"llvm-profdata{suffix} is not installed; it comes with LLVM")
    return clang, profdata


def build(temp, clang, name, compile_flags, link_flags):
    wrapper = temp / name / "clang"
    wrapper.parent.mkdir()
    wrapper.write_text(
        WRAPPER.format(
            native=shlex.quote(str(ROOT / "native")),
            clang=shlex.quote(clang),
            compile=shlex.join(compile_flags),
            link=shlex.join(link_flags),
        )
    )
    wrapper.chmod(0o755)
    out = temp / name / "bp"
    env = {**os.environ, "BLOOD_CC": str(wrapper), "BLOOD_OBJ_CACHE": "0"}
    command = ["blood", "--db", temp / name / "store", "build", "bp.main", "-o", out]
    subprocess.run(command, cwd=ROOT, env=env, check=True, stdout=subprocess.DEVNULL)
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("dirs", nargs="*", type=pathlib.Path)
    parser.add_argument("-o", dest="out", type=pathlib.Path, default=ROOT / "bp")
    args = parser.parse_args()
    clang, profdata = find_tools()
    out = args.out.absolute()
    with tempfile.TemporaryDirectory(prefix="bp-pgo-") as temp:
        temp = pathlib.Path(temp)
        print("building a bp that counts", flush=True)
        counting = build(temp, clang, "counting", ["-fprofile-generate"], ["-fprofile-generate"])
        env = {**os.environ, "LLVM_PROFILE_FILE": str(temp / "%p.profraw")}
        if "BP_LANGS_DIR" in env:
            env["BP_LANGS_DIR"] = str(pathlib.Path(env["BP_LANGS_DIR"]).resolve())  # training runs elsewhere
        for d in [ROOT / "tests/samples", *(d.resolve() for d in args.dirs)]:
            print(f"training on {d}", flush=True)
            run = subprocess.run([counting, "report", "--json", d], cwd=temp, env=env, check=True, stdout=subprocess.PIPE)
            if not json.loads(run.stdout)["overview"]["files"]:
                sys.exit(f"bp measured no files in {d}: install language packs, or set BP_LANGS_DIR")
        counts = sorted(temp.glob("*.profraw"))
        if not counts:
            sys.exit("the training runs wrote no counts: the wrapper's flags did not reach clang")
        profile = temp / "bp.profdata"
        subprocess.run([profdata, "merge", "-o", profile, *counts], check=True)
        print("building with the counts", flush=True)
        tuned = build(temp, clang, "tuned", [f"-fprofile-use={profile}", "-Wno-profile-instr-unprofiled"], [])
        shutil.move(tuned, out)
    print(f"wrote {out}")


main()
