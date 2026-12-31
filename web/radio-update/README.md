# Radio update page

Source of <https://kharmafpv.github.io/kharma-fpv/>. How to use it: [docs/kharma/RADIO-UPDATE.md](../../docs/kharma/RADIO-UPDATE.md).

| Path | Content |
|---|---|
| `public/` | The page. No build step and no packages. `VERSION` is in `i18n.js` |
| `parts/` | Files that no release has: the KHARMA version of the Betaflight scripts, sources and licenses, image groups |
| `downloads.json` | Release files that the build downloads, with their SHA-256. The official voices are only here, not in the repository |
| `build.mjs` | Makes the folder for GitHub Pages: page, `sdcard/`, release files and the list `manifest.json` |

[`radio_update.yml`](../../.github/workflows/radio_update.yml) builds and publishes it when `main` changes, or when it is run by hand. The firmware comes
from the release `kharma-v<version>` of `sdcard/kharma-versions.txt`, so that release must exist first.
If the step *Deploy* fails with `No artifacts named "github-pages"`, GitHub did not list the uploaded page in time: run the workflow again.

`olderFirmware` in `downloads.json` lists the older versions that can be chosen on the page, newest first. The
build uses five versions at most, including the latest. For the official ELRS and Betaflight screens, keep three versions each in `parts`.
