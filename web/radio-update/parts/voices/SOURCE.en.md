# Official EdgeTX voices

- Source: https://github.com/EdgeTX/edgetx-sdcard-sounds/releases/tag/v2.12.3 (released 2026-08-31, downloaded 2026-12-30)
- License: the whole repository is GPL-2.0 (LICENSE.txt in this folder)
- The sound files are unchanged. Only the folders were renamed (2026-12-30): all eight English packs use the folder `en`, so they
  cannot be installed together, and the KHARMA firmware lists folders named `language-name`.
- Because of the new folder names, these copies work only with the KHARMA firmware. Other EdgeTX firmware cannot select them.
- The voices were made with speech services such as Microsoft Azure, ElevenLabs and Google Cloud, which may have their own terms.

## Source of each voice (checked on 2026-12-30)

### english-joshua-bardwell
- Voice: recorded by Joshua Bardwell himself, not synthetic. The repository below says that the original recording was released on the
  FPV Know-It-All Patreon Discord.
- Edited by Scincidae (TheBlueGreen), files named by IDV: https://github.com/TheBlueGreen/Joshua-Bardwell-OpenTX-EdgeTX-Voicepack (1.0.0, 2021-11-17)
- Added to EdgeTX: https://github.com/EdgeTX/edgetx-sdcard-sounds/pull/148 . The GitHub account `joshuabardwell` asked for this on
  2022-12-31: https://github.com/TheBlueGreen/Joshua-Bardwell-OpenTX-EdgeTX-Voicepack/issues/8
- Terms: GPL-2.0 in the EdgeTX repository. The voicepack repository has no license. Terms set by Joshua Bardwell: **not confirmed**

### english-glados
- Voice: synthetic voice that imitates GLaDOS from the Valve game Portal. These are not sound files from the game.
- Made with https://glados.c-net.org/ (based on https://github.com/EtiennePerot/gladosvoicegen by Etienne Perot)
- Added to EdgeTX: https://github.com/EdgeTX/edgetx-sdcard-sounds/pull/126 (ruffleFPV, 2024-10-30)
- Terms 1, WTFPL: the site says "The generated voice samples are licensed under the WTFPL." (checked on 2026-12-30). It has no conditions
  for use, changes or distribution. Full text: `WTFPL.txt` in this folder (version 2, from https://www.wtfpl.net/txt/copying/). The license
  link of the site returns 404 and no archived copy could be opened, so it is **not confirmed** that the site means the same version.
- Terms 2, GPL-2.0: the license of the EdgeTX repository, full text in `LICENSE.txt`. Change: folder renamed from `en` to `english-glados`
  on 2026-12-30. Scripts and prompt texts: https://github.com/EdgeTX/edgetx-sdcard-sounds/tree/v2.12.3 (`voice-gen-glados.py`, `voices/en-GB.csv`)
- Not an official Valve voice and not affiliated with Valve. Permission from Valve: **not confirmed**
- EdgeTX changed to Fish Audio on 2026-09-04. These v2.12.3 files are from before that.

### korean-edgetx
- Google Cloud Text-to-Speech (Wavenet-B), contributed by [@siyeongjang](https://github.com/siyeongjang)

## Downloaded files

| File | Original folder | New folder | SHA-256 |
|---|---|---|---|
| edgetx-sdcard-sounds-en_us-joshua-bardwell-2.12.3.zip | en | english-joshua-bardwell | 9831e862703693486b390a00afcdc9ec0469f4e0997ce11527f633f4deee3629 |
| edgetx-sdcard-sounds-en_gb-glados-2.12.3.zip | en | english-glados | 7264f498b9b189fcf008779c2f66e59e883dc156e4c10587d9764cd71cc67298 |
| edgetx-sdcard-sounds-ko-2.12.3.zip | ko | korean-edgetx | aabeeaf1c76f9d82285dfa73e1937c36e6718982b4f25a1e2b22aa773f50412d |
