# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/). A version is the backpressure release that `bp` matches, followed by `-blood`. A later release that matches the same one adds a number: `0.3.0-blood.1`, `0.3.0-blood.2`.

## [Unreleased]

## [0.3.0-blood.1]

### Fixed

- `bp self check` and `bp self update` look for bloodpressure's releases instead of backpressure's, and can compare their versions. `0.3.0-blood` can't update itself, so install this release by hand.

## [0.3.0-blood]

### Added

- Ported [backpressure 0.3.0](https://github.com/joshuadavidthomas/backpressure/releases/tag/v0.3.0) from Rust to [Blood](https://blood-lang.org), with every command and all 43 language packs. For the same input it prints what backpressure prints, apart from the [differences listed in the README](https://github.com/joshuadavidthomas/bloodpressure/blob/v0.3.0-blood/README.md#differences-from-backpressure).
- Added builds for Linux on x86_64 and arm64 (glibc 2.34 or newer) and for Apple silicon Macs (macOS 15 or newer).

[unreleased]: https://github.com/joshuadavidthomas/bloodpressure/compare/v0.3.0-blood.1...HEAD
[0.3.0-blood]: https://github.com/joshuadavidthomas/bloodpressure/releases/tag/v0.3.0-blood
[0.3.0-blood.1]: https://github.com/joshuadavidthomas/bloodpressure/releases/tag/v0.3.0-blood.1
