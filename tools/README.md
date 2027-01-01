# Tools

Repository verification scripts, conformance harnesses, fuzzers, release helpers, and ratchet baselines. Many legacy POSIX `sh` checks are progressively moving into [`apps/bdev/`](../apps/bdev/).

## Standalone harnesses & utilities

| Directory | Purpose |
| --- | --- |
| [`diff-fuzz/`](diff-fuzz/) | Deterministic cross-backend and incremental-vs-fresh differential fuzzer |
| [`install/`](install/) | POSIX and Windows installer, uninstaller, and Windows packaging scripts |
| [`prof/`](prof/) | Lightweight Linux `LD_PRELOAD` profiling helpers |
| [`verify/windows-abi/`](verify/windows-abi/) | Native Windows x64 zero-shim EXE and CDylib ABI verification harness |

## CI, hygiene & ratchet baselines

- Repo hygiene, folder-shape, silent-clone, symbol, and zero-compatibility gates live in [`apps/bdev/`](../apps/bdev/) (`blood-dev kaizen`).
- `ci-host-test-inputs.tsv` - host-level and mandatory deep/cross-platform test roots read by `blood-dev ci select-tests` and CI `scope`
- `dual-accept-ratchet.tsv`, `folder-shape-ratchet.tsv`, `std-silent-clone-ratchet.tsv`, `symbol-ratchet.tsv` — pinned monotonic baseline tables
- `bootstrap-members.txt` — expected compiler bootstrap package closure

## Bootstrap, release & verification scripts

- `k2-stage2.sh`, `stage-bootstrap-ws.sh` — stage-2 self-hosting verification and bootstrap staging
- `build-linux-compiler-release.sh`, `build-linux-tarballs.sh`, `build-macos-tarball.sh`, `prepare-almalinux8-sysroot.sh`, `linux-glibc228-compat.c` — compiler and tool release builds
- `release-tarball-lib.sh`, `release-readme.sh` - tarball packaging and generated READMEs (tests live in `apps/bdev/release_readme_tests.blood`; archive verification lives in `blood-dev release-check`)
- `win-release-readme.md`, `win-release-smoke.sh`, `win-release-targets.tsv` — Windows release packaging and smoke tests
- `stage-compiler-share-test.sh` — offline checks for release metadata parity, `build-linux-compiler-release.sh` PGO controls, and workflow snippets (`share/` staging lives in `blood-dev stage-compiler-share`)
- `check-packaged-std.sh`, `smoke-linux-compiler-release.sh` - release smoke checks (the real-package gate lives in `blood-dev ci smoke-real-pkg`)
- `dev-x64-oracle.sh`, `query-arm64-test.sh` - development backend and incremental query oracles
