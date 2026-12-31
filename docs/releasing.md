# Releasing

Plasma has no release automation. The upstream release workflows published to upstream Blood's
own services, so they were removed from this fork.

The only release this fork relies on holds the seed compiler archives that
[`seed.sh`](../.github/release/seed.sh) downloads, pinned by tag and SHA-256 in
[`seed.json`](../.github/release/seed.json). `v0.0.26` was copied from upstream Blood. To move the
pin, publish the new archives as a release on this repository and update `seed.json` in the same
change, along with any version a drift test compares.
