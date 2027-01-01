# Plasma

A fork of the [Blood](https://github.com/anomalyco/blood) programming language and compiler,
focused on Nintendo 3DS homebrew. You write Blood, check and test it on your computer, and
build a `.3dsx` for the console. The language, the `blood` command and `.blood` files keep
their names.

Plasma is not affiliated with or endorsed by Nintendo, and uses no Nintendo SDK.

> [!WARNING]
> Early and experimental. Blood itself is pre-alpha, and 3DS support is newer still.

## 3DS status

| Area | State |
| --- | --- |
| `blood build --target 3ds` | Produces a `.3dsx` |
| Running it | Programs run in the Azahar emulator; untested on a 3DS |
| Calling C (libctru) | Numbers, pointers and C structs by value (tested in the emulator) |
| Buttons, touch and drawing | [`ctru`](pkg/ctru/README.md) package (tested in the emulator) |
| `std` files, clocks and text console | Work (tested in the emulator) |
| `std` threads and network | Not supported yet |
| libctru and SDK tools written in Blood | Planned |

The [plan](docs/3ds-plan.md) lists the phases in order.

## Build the compiler

You need macOS on Apple Silicon or Linux, Clang 16+, `jq` and `curl`.

```sh
bash .github/release/seed.sh macos-arm64   # or linux-x86_64
export PATH="..."                          # the line the script prints
blood load --stage-only .
blood build blood.drive.main -o blood-plasma
./blood-plasma build --std-store std-store
export BLOOD_STD_STORE="$PWD/std-store"
```

## Build a 3DS program

Install [devkitPro](https://devkitpro.org/wiki/Getting_Started) and its `3ds-dev` group, then:

```sh
./blood-plasma new hello && cd hello
../blood-plasma build --target 3ds -o hello.3dsx
```

A 3DS program shows its text only after it opens a console, and closes as soon as `main` returns.
Put the program's output between these two calls, which do nothing on other systems:

```blood
std.sys.Stdio.open_console()
std.sys.Stdio.write_out("Hello, 3DS\n")?
std.sys.Stdio.wait_for_start()
```

Open `hello.3dsx` in [Azahar](https://azahar-emu.org), or send it to a console running the
Homebrew Launcher with `3dslink`.

## Learn the language

Read the [guide](docs/guide/README.md) and the [Blood skill](skills/blood/SKILL.md).
Working on the compiler: [AGENTS.md](AGENTS.md) and [docs/](docs/README.md).

## License

[MIT](LICENSE), from upstream Blood. See also [third-party notices](THIRD-PARTY-NOTICES.md)
and the [Unicode license](UNICODE-LICENSE.txt).
