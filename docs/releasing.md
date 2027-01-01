# Releasing

The only release this fork relies on holds the seed compiler archives that
[`seed.sh`](../.github/release/seed.sh) downloads, pinned by tag and SHA-256 in
[`seed.json`](../.github/release/seed.json). A seed this fork builds is tagged
`vX.Y.Z-plasma.N`, after the Blood release it started from, so upstream's tags never collide with it.

A new seed is needed only when `std` or the compiler must use something the pinned seed rejects.
To move the pin:

1. Merge the change that teaches the compiler the new thing, without using it yet.
2. Run the [`seed`](../.github/workflows/seed.yml) workflow on `dev`. It builds both platforms,
   checks the compiler with the packed result, and keeps the archives as artifacts.
3. Publish the archives as a release on this repository, named the way `seed.sh` expects:
   `blood-X.Y.Z-plasma.N-<platform>.tar.gz`.
4. Update `seed.json` in the change that first uses the new thing, along with any version a drift
   test compares, and delete whatever step 1 kept for the old seed.

Nothing is published automatically.
