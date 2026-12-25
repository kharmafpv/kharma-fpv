# Versions and branches

## Branches

| Branch | Use |
|---|---|
| `main` | Latest release, tested on a radio |
| `develop` | Daily work for the next release |
| `release/<version>` | Final checks before a release, then merged into `main` and `develop` |
| `support/<EdgeTX version>` | Fixes for an older EdgeTX version, created when `develop` moves to a newer one |

## Release names

`v<EdgeTX version>-kharma.<number>`, for example `v2.12.5-kharma.1`. The number starts again at 1 for each
EdgeTX version. Every release lists its EdgeTX version, the supported ExpressLRS script versions, and what was
tested on a radio.

## Add an EdgeTX version

1. Create `support/<current version>` from `main`.
2. In `develop`, merge the official EdgeTX release tag, never the EdgeTX `main` branch.
3. Build the simulator and run the EdgeTX tests. Seven `Lcd_colorlcd` tests compare the original EdgeTX colors
   and fail because of the new palette; everything else must pass.
4. Check all screens in both themes, then test on the radio with the propellers removed.
5. Add the version to the table in the main [README](../../README.md).

## Add an ExpressLRS script version

See [tools/elrs-theme](../../tools/elrs-theme/README.md). ExpressLRS versions do not depend on the EdgeTX
version, so one firmware release can support several.
