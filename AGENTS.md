# bloodpressure (`bp`)

Port of the Rust CLI [backpressure](https://github.com/joshuadavidthomas/backpressure) 0.3.0 to Blood. Parity is the goal: for the same input, `bp` prints byte for byte what backpressure 0.3.0 prints. README.md's "Differences from backpressure" lists every exception; a change that adds or removes one updates that list.

## Commands

- `blood check --all-errors`, `blood test`
- `rm -f bp; blood build bp.main -o ./bp`: a failed build leaves the old `bp` in place, so remove it first. A fresh clone needs `blood pkg fetch` before anything else.
- `python3 tools/golden.py` after building. `--bless` rewrites the golden files with the port's own output, so use it only for an exception listed in README.md; `--bp PATH` runs another build, such as backpressure's.
- `just check` builds and runs all of the above. `just cog` regenerates the README's samples and tables, and `just cog --check` verifies them. `just bench` measures the README's speed table against backpressure's release.
- `blood guide list` names the language guides. Blood is pre-alpha: look syntax and std names up there or with `blood show` and `blood map`.

Done means `just check` and `just cog --check` pass. For a change to scanning, scoring, duplicates, or diffs, also compare `--json` output with backpressure's on a few real repositories, since the golden samples are small.

## Conventions

- `langs/`, `skills/`, and the text in `src/help.blood` are copies from backpressure. Change them there first, then copy them here.
- `src/embedded.blood` is generated from `skills/` and `langs/*/pack.toml`: run `python3 tools/embed.py` after either changes.
- `native/tree-sitter` and `native/mimalloc` are vendored unmodified. Our C is `native/bp_ts.c`, `flat.h`, and `verify.h`.
- `native/flat.h` reads Tree-sitter's private structs. After editing it or updating Tree-sitter, build with `"-DBP_VERIFY"` added to `c_flags` in `package.blood` and run `./bp report` on repositories in several languages. That build parses everything both ways and exits 1 if any tree differs. Remove the flag afterwards.
- C code has to compile on macOS and Linux.
- BACKPORT.md collects what backpressure could take from the port. Update it in the same change when you make the port faster or leaner in a way Rust could copy, or find a bug backpressure also has.
- README.md, BACKPORT.md, and `examples/` play body horror straight: a calm clinic, describing code as a body that keeps growing. The joke goes in intros, examples, and sample data, and every sentence stays true and clear to a reader who misses it. Warnings, install steps, instructions, error messages, and everything `bp` prints stay plain.
- Never type a sample, table, or measurement into README.md. cog generates them: run `just cog` after changing `examples/ward`, `langs/`, or what `bp` prints. For a change in speed, run `just bench` on an idle machine first; it writes `benches/speed.json`.
- `examples/ward` is the README's sample input, one or two files in each of five languages. Keep every file valid in its language.
