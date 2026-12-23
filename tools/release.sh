#!/usr/bin/env bash
# tools/release.sh COMMAND TAG: the parts of a release that release.yml runs before publishing.
#
#   check TAG    TAG is a release's name (vX.Y.Z-blood or vX.Y.Z-blood.N) and src/cli.blood's
#                version, CHANGELOG.md has its notes, and GITHUB_SHA is on main. Without
#                GITHUB_SHA, skip that last check, which also needs GH_REPO and GH_TOKEN.
#   notes TAG    Print TAG's release notes: CHANGELOG.md's `## [X.Y.Z-blood]` section.
#
# Run from the repository root.
set -euo pipefail

[[ $# -eq 2 ]] || {
	echo "usage: tools/release.sh check|notes TAG" >&2
	exit 2
}
cmd=$1 tag=$2
version=${tag#v}

die() {
	echo "$tag: $*" >&2
	exit 1
}

# The body of CHANGELOG.md's `## [NAME]` section, without the blank lines around it. Stops at the
# next `## ` heading or at the link definitions that close the file.
section() {
	awk -v name="$1" '
		BEGIN { heading = "## [" name "]" }
		found && (/^## / || /^\[[^]]+\]: /) { exit }
		found { lines[++n] = $0 }
		!found && $0 == heading { found = 1 }
		END {
			if (!found) exit 1
			first = 1; last = n
			while (first <= last && lines[first] ~ /^[[:space:]]*$/) first++
			while (last >= first && lines[last] ~ /^[[:space:]]*$/) last--
			for (i = first; i <= last; i++) print lines[i]
		}
	' CHANGELOG.md
}

case $cmd in
check)
	number='(0|[1-9][0-9]*)'
	[[ $tag =~ ^v$number\.$number\.$number-blood(\.[1-9][0-9]*)?$ ]] ||
		die "is not a release's name (vX.Y.Z-blood or vX.Y.Z-blood.N)"

	actual=$(sed -n 's/^pub const VERSION: str = "\(.*\)"$/\1/p' src/cli.blood)
	[[ $actual == "$version" ]] || die "src/cli.blood's version is \`$actual\`"

	unreleased=$(section Unreleased) || die "CHANGELOG.md has no \`## [Unreleased]\` section"
	[[ -z $unreleased ]] || die "CHANGELOG.md's [Unreleased] section still has entries; move them under \`## [$version]\`"
	notes=$(section "$version") || die "CHANGELOG.md has no \`## [$version]\` section"
	[[ -n $notes ]] || die "CHANGELOG.md's [$version] section is empty"

	if [[ -n ${GITHUB_SHA:-} ]]; then
		# behind or identical: the commit is main's, or one of its ancestors.
		status=$(gh api "repos/$GH_REPO/compare/main...$GITHUB_SHA" --jq .status)
		[[ $status == behind || $status == identical ]] || die "$GITHUB_SHA is not on main (main...$GITHUB_SHA: $status)"
	fi
	echo "$tag: ready to release"
	;;
notes)
	section "$version" || die "CHANGELOG.md has no \`## [$version]\` section"
	;;
*)
	die "unknown command \`$cmd\`"
	;;
esac
