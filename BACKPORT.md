# Fit for transplant

backpressure gave its body for this port. These are the parts worth sewing back into it: ways to make `bp` faster, then the bugs we found while it was open. All of them apply to the Rust version, at 0.3.0 (`2ff7c1f`). The timings are for `bp report --json` on an Apple silicon Mac, and most come from [expo/exact](https://github.com/expo/exact), which has 11,464 source files.

## Performance

The largest gain is first. None of these depends on Blood, so none should be rejected, and none changes what `bp` prints.

### 1. Match queries over flat arrays

This took 26-32% off the port's total CPU time (from 22.7 s to 15.3 s on exact), more than everything else here.

Tree-sitter's query cursor does work at every node, and its tree cursor goes back over siblings and ancestors to answer each question about one. The port walks the tree once, writing each node's facts into arrays, then runs the same compiled query over those. It skips every node that can't start or continue a match. This is plain C, in `native/flat.h`, called from `native/bp_ts.c`.

backpressure's `src/query.rs` keeps its results in hash maps keyed by `node.id()`, and `metrics.rs` and `dupes.rs` walk `Node`s. There are two ways to bring the C code in:

- Take only the matches from it, with node ids in place of array indexes, and keep the existing walkers. That makes matching faster but leaves the walkers as they are.
- Move the walkers to the arrays as well, as `src/ts.blood` and `src/flow.blood` do. That also removes the hash maps.

The code reads Tree-sitter's private structs, so it has to be compiled together with Tree-sitter's own `lib.c`. The `tree-sitter` crate builds its own copy and publishes only the public headers, so backpressure would have to vendor the C library or patch the crate. After every Tree-sitter update, a build with `native/verify.h` should check that both ways of matching agree.

### 2. Find repeats by grouping windows

With items 3 and 4, this took exact from 2.6 s to 2.0 s in the port. It also saved the port memory, but backpressure already used less, so expect a smaller saving there.

Any two repeats of at least `min_tokens` tokens start with the same window of that many tokens, so they share its hash. Grouping windows by hash splits the work across cores and never sorts code that doesn't repeat. For very repetitive code a suffix array is cheaper, and the port falls back to one.

See `find_repeats` in `src/repeats.blood`. In `src/dupes.rs` it would replace `build_suffix_array_sais` and the LCP step. It produces the same candidates, so the code after them can stay.

### 3. Fill the duplicate filter on many cores

backpressure looks for repeated windows in two passes. It already splits the second across cores for large groups, but the first runs on one. Each word of the filter depends only on the windows that hash to it, so cores can fill separate parts of the filter at once.

See `repeated_runs_split` in `src/repeats.blood`. In Rust, it's the `seen`/`dup` loop in `collect_candidate_segments`.

### 4. Track covered tokens in a bitmap

backpressure spends a byte per token to record which ones a duplicate already covers. The port spends a bit, and marks 64 tokens at a time. Its Fenwick tree counts 64-bit words instead of tokens, which makes the tree 64 times smaller.

See `Coverage` in `src/dupes.blood`. In Rust, it's `AcceptanceState` and `FenwickTree` in `src/dupes.rs`.

### 5. Keep working while a grammar loads

Loading grammars in parallel, and measuring files while still listing them, took the port from 47 ms to 30 ms on backpressure's own repository. backpressure already does some of this, so expect less.

In backpressure, the first worker to need a grammar loads it in a `OnceLock`, and any other worker that needs it waits. The port queues each grammar as soon as it finds a file in that language. A worker that picks up a file whose grammar isn't ready reads the file, sets it aside, and moves on.

Limit how much gets set aside. Without a limit, one slow grammar had the port holding every file of its language in memory. It now stops at 16 MiB, and workers wait after that.

See `Feed` in `src/scan.blood`. In Rust, it's the lazy loading in `src/lang.rs` and the walk in `src/walk.rs`.

### 6. Tune the C code with a profile

Compiling the C code with a profile of real runs saves the port another 5-10% of CPU time, on repositories the profile didn't include. `tools/pgo.py` does this. It hasn't been tried on backpressure.

### 7. Store a token's last line only when it differs

Nearly every token starts and ends on the same line. Listing the few exceptions separately saves 4 bytes per token.

See `TokenStream.end_line` in `src/tokens.blood`. In Rust, `SourceToken` holds a hash and two line numbers in 16 bytes. Dropping one line number saves nothing by itself, because padding fills the gap, so the fields would have to move into separate arrays.

## Bugs

The port was cured of these:

- `bp diff` misses duplicates introduced in changed files that have a space, a tab, a `"`, or a `\` in their name. Git adds a tab after a path with spaces, and quotes a path with the others even when `core.quotePath` is off. See `new_path` in `src/diff.blood`.
- When a grammar library won't load, the error says only `dlopen failed` and drops the system's reason, such as a wrong architecture.
- `bp lang init a/.` fails with `No such file or directory` when `a` doesn't exist.

These run in the family. The port has them too:

- Code nested thousands of levels deep overflows the stack and crashes `bp`. With default threads, backpressure crashes at 1,500 nested `if`s, or at 8,000 operands joined by `and`. A depth limit that fails only the one file would fix it.
- `bp lang cache clean` can delete a repository that another `bp` is installing from. Cleaning locks the cache as a whole, but installing locks only the repository it uses.
- `bp` hangs on a language pack whose query repeats a pattern that ends in an optional child, such as `(_ (identifier)* @c)+`. The loop is in Tree-sitter's `ts_query_new`, so it should be reported there. No official pack has such a query.

backpressure's README also has three mistakes, fixed in this one:

- The configuration example sets `min_occurrences`, which nothing reads.
- It says `bp` with no arguments prints the manual. That prints a short summary, and `bp --help` prints the manual.
- It leaves `zig cc` out of the C compilers that `bp lang add` tries.

## Tried, with nothing to gain

- Link-time optimization and a single codegen unit for the Rust code made no difference on three repositories, because the time goes to C.
- `-O3` and CPU-specific flags for the C code made no difference.
- Reading files with `openat` or `mmap` made no difference. Opening the file is what costs.
- Tuning the grammars with a profile gained under 2%.
- Blood's own Tree-sitter parser is 1.2 to 2.35 times faster than the C one, but builds different trees for code with syntax errors.
