#!/usr/bin/env bash
# tools/selfupdate.sh: builds this source as release 0.0.0-blood, and checks that its
# `bp self update` installs the latest release from GitHub and updates a language pack.
#
# Set GITHUB_TOKEN if GitHub limits your requests. Run from the repository root.
set -euo pipefail

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp -R src native langs package.blood package.lock "$work"

perl -pi -e 's/^(pub const VERSION: str = ).*/$1"0.0.0-blood"/; s/^(pub const RELEASED: bool = ).*/$1true/' "$work/src/cli.blood"
(cd "$work" && blood pkg fetch && blood build bp.main -o ./bp)

export BP_LANGS_DIR=$work/packs BP_CACHE_DIR=$work/cache
bp=$work/bp
"$bp" lang add rust

code=0
"$bp" self check || code=$?
[[ $code == 1 ]] || {
	echo "\`bp self check\` exited $code, expected 1 (update available)" >&2
	exit 1
}

updated=$("$bp" self update)
echo "$updated"
version=$(sed -n 's/^Updated bp 0\.0\.0-blood -> \([^ ]*\) at .*/\1/p' <<<"$updated")
actual=$("$bp" --version)
[[ -n $version && $actual == "bp $version "* ]] || {
	echo "after the update, \`bp --version\` printed \`$actual\`" >&2
	exit 1
}
"$bp" report examples/ward/growth.rs >/dev/null
echo "ok: updated to $version"
