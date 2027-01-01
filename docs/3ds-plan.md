# Plasma: Blood for the Nintendo 3DS

Status: in progress. Programs built by `blood build` run in Azahar, and CI builds a `.3dsx`; none has run on a 3DS. Survey date: 2026-12-28. Findings come from reading code
and upstream sources; nothing has been built or run.

## Goal

A developer on macOS or Linux writes Blood, gets a fast verdict on the host, and gets a
`.3dsx` that runs on a 3DS. The SDK libraries and tools are written in Blood.

Kept from upstream: self-hosting, "through Blood only", seconds from edit to verdict,
zero `unsafe` in `.blood`, one canonical owner per concept.

Out of scope: running the compiler on the 3DS, any Nintendo SDK or leaked material,
shipped keys or firmware.

## Starting facts

- No 3DS or 32-bit ARM target exists. `TargetArch` is `Aarch64 | X86_64 | Wasm32`
  (`compiler/codegen/target_profile.blood`).
- 32-bit code generation already works for `wasm32`, but much code treats "32-bit",
  "freestanding" and "single-threaded" as meaning "wasm".
- There is no ARM32 C ABI, no 3DS link path, no inline asm, no mutable globals and no
  3DS platform layer in `std`.
- libctru is C, not C++ (about 39k lines of source and 22k of headers).
- A seed compiler exists for macOS arm64, pinned in `.github/release/seed.json`.
- CI jobs run only on `anomalyco/blood`, so this fork currently has no CI.

Order of work: phase 0, then 2 and 3 (hello world), then phase 1, then the rest.

## Phase 0: baseline

1. Fetch the seed, self-build, and run `blood check`, `lint` and the tests. Record
   failures and timings, so later breakage is attributable.
2. Copy the seed assets into this fork's releases, so the build does not depend on
   upstream.
3. Re-gate CI to this repository, keeping macOS arm64 and Linux only.
4. Install devkitPro `3ds-dev` (needs `sudo`) and Azahar.

Done when: a self-built compiler passes the gates locally and in CI.

## Phase 1: prune and rebrand

Remove in separate commits, each passing the gates.

| Batch | Remove |
|---|---|
| A | `site/`, `examples/`, `README.zh.md`, `README.zht.md` |
| B | `bench/` (decide on `bench/wasm/resolver-probe`) and its workspace members |
| C | every `apps/` entry except `apps/bdev` (this is `blood-dev`) |
| D | server and desktop packages (list below) |
| E | security tooling under `tools/` for removed packages, release and site workflows |

Batch D removes: `pg`, `redis`, `bsqlite`, `sql`, `http`, `tls`, `quic`, `grpc`, `otel`,
`metrics`, `ui`, `tui`, `objc`, `jni`, `gpu`, `shader`, `pdf`, `parquet`, `arrow`, `blas`,
`gguf`, `git`, `mcp`. Libraries useful to 3DS software stay (math, audio, image, data
formats, compression, lua and similar). Check anything in neither group one at a time,
and check dependencies between packages first.

Keep: `compiler/`, `std/`, `apps/bdev`, `pkg/{core,verify,diff,binfmt,tar,abi,toml}`,
`editors/`, `docs/`, `skills/`, `LICENSE`, `UNICODE-LICENSE.txt`,
`releases/migrations`, `.github/release/{seed.sh,seed.json,lib.sh}`.

Known hazards:

- `compiler/drive/skill_drift_tests.blood` requires at least 60 public packages
  (`SKILL_MIN_PUBLIC_PKGS`) and parity with `skills/blood/`. Change both with batch D.
- The docs gate fails on broken paths in `AGENTS.md`, `docs/` and `pkg/README.md`.
- `compiler/syntax/editor_drift_tests.blood` reads `editors/`. It tolerates a missing
  `site/` only if the whole directory is gone.
- `apps/bdev` and `tools/ci-host-test-inputs.tsv` carry hard-coded allowlist paths.

README: state that this is a 3DS-focused fork of Blood, credit upstream, show the
current status honestly, and say it is not affiliated with Nintendo. Keep `LICENSE`.

Done when: gates pass and the README describes only what exists or is marked planned.

## Phase 2: compile for ARM11

1. Add the `armv6k-3ds` target: arch, OS, spec, profile, data layout, CPU flags.
2. Split `target_is_wasm` into the properties each caller means: pointer width, threads,
   unwinding, TLS, freestanding.
3. Target `armv6k-none-eabihf`, `mpcore`, VFPv2, hard float, soft thread pointer,
   short enums.

Done when: a Blood module emits IR that clang compiles to an ARM object, and the
compiler's own fixed point still holds.

## Phase 3: hello world

1. Add the AAPCS32 hard-float ABI, tested differentially against clang. This is the
   likeliest source of silent bugs. Done: `tools/3ds-abi` passes records both ways between
   C and Blood, and passes in Azahar. Half-float and vector records are refused.
2. Link through devkitARM `gcc -specs=3dsx.specs` with newlib and prebuilt `libctru.a`.
3. Use newlib `malloc` and keep the freestanding libc stubs out, to avoid clashes.
4. Single-threaded only. Emit only relocations that the 3dsx format handles.

Done when: a Blood program prints to the console in Azahar and on hardware.

## Phase 4: systems features and test loop

- A typed way to issue SVCs. Proposed: a compiler-owned `svc` declaration, not general
  inline asm.
- A std surface for volatile access, and whatever global state the ports prove necessary.
- Threads, TLS (`__aeabi_read_tp`), atomics, panic screen.
- `blood test --target`, running under Azahar with `svcOutputDebugString` result lines
  and a timeout. Azahar has no headless flag, so CI needs a virtual display.

Done when: a failing test on the target fails the command.

## Phase 5: host tools in Blood

Independent of phases 2 to 4, so it can run alongside them. Each tool is checked
byte for byte against the upstream binary.

| Order | Tool | Upstream | License |
|---|---|---|---|
| 1 | 3dsxtool, smdhtool | C++, about 2k lines | no license file |
| 2 | picasso | C++, 3k | MIT-style |
| 3 | 3dslink | C, 0.7k | GPL-3.0 |
| 4 | tex3ds, mkbcfnt | C++, 10k | GPL-3.0-or-later |
| 5 | bannertool, makerom (only for CIA output) | C/C++, 1.5k and 14k plus dependencies | MIT |

## Phase 6: libraries in Blood

Replace `libctru.a` one module at a time in `pkg/ctru`, so programs keep working
throughout: types and results, SVC layer, allocators, sync, console, input, filesystem,
graphics, threads, GPU, remaining services. Then citro3d (8k) and citro2d (3k).

Each module gets host tests for pure logic and emulator tests for the rest. Ports keep
upstream's copyright notice and are marked as altered.

## Phase 7: optional independence from devkitARM

Blood-written crt0, linker script and builtins, then `ld.lld` instead of devkitARM.
Until then devkitARM is a required dependency.

## How agents are used

- One owner for the compiler core (phases 2 to 4). Target and ABI changes overlap too
  much to split safely.
- One agent per host tool and, after phase 4, per independent library module, each in
  its own worktree.
- Pruning batches are applied one at a time, since they share manifests and tests.
- A separate agent reviews each phase before merge.

## Decisions

1. GPL tools (3dslink, tex3ds, mkbcfnt) are ported late, into a top-level `gpl/` folder
   with the GPL text and upstream copyright notices. Code outside `gpl/` may run these
   tools but never imports from it, and a check enforces that. The game-side texture
   loader is part of citro3d (zlib) and stays outside `gpl/`.
2. Tools with no license file (3dstools, ctrtool) are written from public format
   documentation, not translated.
3. `3dsx_crt0.s` and `3dsx.ld` are MPL-2.0. A port of them stays MPL-2.0.
4. All apps but `bdev`, and `site/`, are removed.
   So are `examples/`, `bench/`, the translated READMEs and the server and desktop packages.
5. A 3DS program asks for a text console through `std`: `std.sys.Stdio.open_console()`.
   Only a failing program gets one unasked, to show its message.
6. The project is Plasma, a Blood fork. The language, the `blood` command and `.blood`
   files keep their names.
7. Agents may push branches, open pull requests into `dev`, copy the seed into this
   fork's releases and enable CI. The owner merges.
