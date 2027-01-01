# Blood packages

Blood's packages. `blood pkg add csv` fetches the matching release; `blood map 'csv.*' --docs` lists its API. Most have a README. *Early* ones are less tested; expect more bugs and changes.

> **Crypto and TLS:** No default backend. Provide `crypto.awslc` and `tls.awslc` (`allow_ffi: true`, backed by AWS-LC + Argon2) for real apps, `tls.Disabled` for no TLS, or our in-progress pure-Blood `*.Unaudited` for tests (unaudited, along with `std.crypto`, BLAKE3, `bls`, `kzg`, `merkle`, `secp256k1`).

## Data formats

- `cbor` (early): CBOR encoding and decoding
- `config`: settings from `.env` (dotenv) and TOML, secrets kept out of errors
- `csv`: CSV and TSV reading and writing
- `html` (early): entities and escaping
- `md`: Markdown and GFM to HTML or terminal text
- `mermaid`: Mermaid diagrams, laid out and exported as SVG
- `msgpack` (early): MessagePack encoding and decoding
- `proto`, `proto.gen`: Protobuf encoding, decoding and code generation
- `semver` (early): semantic versions and version requirements
- `toml`: parses, edits and formats TOML, keeping comments
- `xml`: scans XML 1.0 a chunk at a time
- `yaml` (early): parses and writes YAML 1.2.2

## Compression and archives

- `brotli`: Brotli codec
- `lz4` (early): LZ4 blocks and frames
- `snappy` (early): Snappy blocks and frames
- `tar`: tar archives (USTAR, PAX and GNU)
- `xz` (early): XZ and LZMA2
- `zip`: ZIP archives

Gzip, Deflate and Zstandard are in `std.compress`.

## Databases

- `kv`: an embedded key-value store

## Networking

- `jsonrpc` (early): JSON-RPC 2.0 messages, clients and servers
- `jwt` (early): signs and verifies JSON Web Tokens

## Text and search

- `ansi`: finds terminal control sequences in text
- `diff`: diffs, patches and three-way merges
- `fuzzy`: scored fuzzy matching for pickers
- `grammar`: constrains model output to a JSON Schema, regex or EBNF grammar
- `regex`: regular expressions
- `syntax`: a fast lexer for highlighting ten languages
- `text.font` (early): TrueType/OpenType parser
- `tree_sitter`: runs Tree-sitter grammars, with incremental edits

## Collections and numbers

- `bitmap` (early): Roaring bitmaps
- `cache` (early): bounded LRU/TinyLFU caches with TTL/TTI and single-flight loading
- `decimal` (early): exact decimal arithmetic for money
- `graph` (early): graphs, traversals and shortest paths
- `kmeans`: k-means clustering
- `math`: 2D and 3D vectors, matrices and quaternions
- `math.tex`: parses and lays out LaTeX math
- `pool`: bounded pools for connections and other resources
- `ratelimit` (early): token-bucket and GCRA rate limits
- `rational` (early): exact fractions
- `schedule`: retry/repeat schedules: backoff, jitter and 5-field cron
- `sketch` (early): Bloom and cuckoo filters, HyperLogLog, Count-Min and KLL
- `trie` (early): radix tries and IP routing tables
- `uint` (early): 128, 256 and 512-bit unsigned integers

## Cryptography

- `bls` (early): BLS12-381 signatures, through the native `blst` library
- `crypto` (early): swappable `Crypto` service
- `crypto.awslc` (early): AWS-LC and Argon2 `crypto.Crypto`
- `kzg` (early): KZG polynomial commitments, through `blst`
- `merkle` (early): Merkle trees and inclusion proofs
- `secp256k1` (early): ECDSA verification and key recovery, through `libsecp256k1`

## Interfaces

- `pty`: starts programs in a pseudo-terminal

## Graphics, audio and time

- `audio`, `audio.sfx`: sound synthesis, scores and ready-made effects
- `color`: color spaces, corrections and `.cube` LUTs
- `ctru`, `ctru.paint` (early): Nintendo 3DS input and drawing
- `ffv1` (early): reads and writes FFV1 lossless video frames
- `flac` (early): reads and writes FLAC audio
- `image`, `image.cabi`: decodes, resizes and encodes images, also from C and WebAssembly
- `materials`: twenty OpenPBR materials and procedural surfaces
- `motion`: springs, easing curves and sequences
- `noise`: seeded procedural noise
- `svg`: parses SVG and draws it on the CPU
- `time`: time zones
- `timeline`: frame and shutter timing for video

## Systems and testing

- `abi`: C, Metal, WGSL and HLSL headers from Blood structs
- `binfmt`: ELF, Mach-O, PE, archives and DWARF line tables
- `blood_core`: shared types for assets, snapshots and caches
- `git.config` (early): lexes Git config bytes
- `log`: where `std.Log` output goes: stderr, files or memory
- `lua` (early): sandboxed Lua 5.1 interpreter
- `verify`: property tests, model checking and simulation
- `walk`: walks directories, following `.gitignore`
- `watch`, `watch.cabi`: watches a directory tree for changes, also from C
