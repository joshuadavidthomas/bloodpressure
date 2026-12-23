# List all available commands
[private]
default:
    @just --list

# Build ./bp. A failed build would leave the old one in place, so remove it first
build:
    rm -f bp
    blood pkg fetch
    blood build bp.main -o ./bp

# Run the type check, the tests, and the comparison with backpressure's output
check: build
    blood check --all-errors
    blood test
    python3 tools/golden.py

# Regenerate the README's samples and tables with cog (`just cog --check` verifies them)
cog *ARGS: build
    BP_LANGS_DIR="${BP_LANGS_DIR:-target/test-langs}" ./bp lang add --path langs/go --path langs/python --path langs/rust --path langs/swift --path langs/typescript > /dev/null
    uvx --from cogapp==3.6.1 cog {{ if ARGS == "" { "-r" } else { ARGS } }} README.md

# Measure bp against backpressure's release for the README's speed table, then run `just cog`
bench *ARGS: build
    python3 benches/speed.py {{ ARGS }}
