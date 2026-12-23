# Set up bloodpressure (`bp`)

These steps are for a coding agent installing `bp` for its user. Run them from the root of the user's repository. When setup is done, continue with whatever else the user asked for in the same prompt.

## 1. Install `bp`

Install the prebuilt binary for this machine. On Linux or macOS:

```sh
mkdir -p ~/.local/bin
curl -fsSL "https://github.com/joshuadavidthomas/bloodpressure/releases/latest/download/bp_$(uname -s | tr '[:upper:]' '[:lower:]')_$(uname -m | sed 's/x86_64/amd64/;s/aarch64/arm64/').tar.gz" | tar -xz -C ~/.local/bin bp
```

There is no build for Windows or Intel Macs. On either, tell the user, and offer to set up [backpressure](https://raw.githubusercontent.com/joshuadavidthomas/backpressure/main/SETUP.md) instead: it is the original `bp`, with the same commands and output.

- If `bp` is not found afterwards, the directory is missing from `PATH`. Tell the user, and use the full path for the rest of setup.
- If `bp` doesn't start because the system's glibc is older than 2.34, ask the user whether to build it there. That works with glibc 2.29 or newer. It needs Clang 16 or newer and Blood 0.0.19: if `blood` is missing, ask before installing it from [its README](https://github.com/anomalyco/blood#readme), since it changes their system. Then clone https://github.com/joshuadavidthomas/bloodpressure, run `blood pkg fetch` and `blood build bp.main -o ./bp` in it, and move `bp` to `~/.local/bin`.
- If `bp` was already installed, it may be backpressure. For bloodpressure, `bp --version` includes `-blood`. If it doesn't, another `bp` comes first on `PATH`: tell the user, and ask which one they want.
- Step 2 also needs `git` and a C compiler (`cc`, `clang`, `gcc`, or `zig cc`) on `PATH`.

## 2. Install language packs for the repository

`bp` ships without parsers; each language is a separate pack. Run `bp report` in the repository. When packs are missing for files it finds, it prints the `bp lang add ...` command to install them; run that command. It compiles each parser with the C compiler, which takes a few seconds per language. `bp lang list --available` shows every official pack; `bp` skips files in languages without one.

This step is done when `bp report` prints an `Overview` table with no `Skipped N <Language> files (no pack installed — run: bp lang add ...)` line after it. If the repository has no files in any supported language, tell the user and stop.

## 3. Install the companion skill

The skill is a short instruction file that coding agents load when a task involves complexity, so agents in later sessions know `bp` exists. `bp` carries it, so it always matches the installed version:

```sh
bp skill install
```

It writes the skill to `~/.agents/skills/backpressure`, which most coding agents read, and to Claude Code's skills directory when Claude Code is installed. Tell the user where it installed. `bp skill status` shows the same locations later.

## 4. Make checking edits a habit

A skill lets agents discover `bp`, but they use it after edits more reliably when the repository's instructions name it. Ask the user whether to add this line to the repository's `AGENTS.md`, or to `CLAUDE.md` if that is the instructions file the repository uses (if it has neither, offer to create `AGENTS.md`):

```markdown
Run `bp diff` after editing code. When a function's complexity jumps, simplify it or tell me why the increase is worth it. `bp --help` explains the metrics.
```

Add it only if the user agrees, and leave the commit to them.

## 5. Show the user what `bp` finds

Read `bp --help` before your first analysis. It explains the metrics, how to triage complex code, and how to check your own edits with `bp diff`.

Unless the user asked for something else, run `bp report --by function --top 5`, read those functions, and tell the user what makes each one complex.

## What setup changes

- The `bp` binary in `~/.local/bin` (or wherever step 1 put it). Delete it to remove it.
- Blood and the cloned repository, if step 1 built `bp` with the user's approval.
- Language packs in `~/.local/share/backpressure/langs` and parser sources in `~/.cache/backpressure`. backpressure uses the same directories, so delete them only if it isn't installed. `XDG_DATA_HOME`, `XDG_CACHE_HOME`, `BP_LANGS_DIR`, and `BP_CACHE_DIR` move these directories when set.
- The `backpressure` skill in `~/.agents/skills` and Claude Code's skills directory. Remove it with `bp skill remove`, before uninstalling `bp`.

Setup changes the user's repository only if they approve the line in step 4.
