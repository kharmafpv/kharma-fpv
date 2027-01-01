# Voices

**English** | [한국어](VOICES.ko.md) | [Guide contents](GUIDE.md)

Ten voices are included. All of them are 1.2 times faster than normal speech.

| Folder | Language | Voice | Effect |
|---|---|---|---|
| `english-nana` (default) | English | Haruka Nana | None |
| `english-nana-computer` | English | Haruka Nana | Ship computer |
| `english-nana-radio` | English | Haruka Nana | Radio |
| `english-mitama` | English | Akatsuki Mitama | None |
| `english-mitama-computer` | English | Akatsuki Mitama | Ship computer |
| `english-mitama-radio` | English | Akatsuki Mitama | Radio |
| `english-bella` | English | Bella | None |
| `english-bella-computer` | English | Bella | Ship computer |
| `english-bella-radio` | English | Bella | Radio |
| `korean-female` | Korean | Female voice | None |

The English voices say "Welcome to KHARMA FPV" when the radio starts. The Korean voice keeps the greeting of EdgeTX.
Nana and Mitama speak English with a Japanese accent. Until you select a voice, the radio uses the folder `en`, which
holds the same files as `english-nana`.

Made with VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ (non-commercial use only), Kokoro-82M (Bella) and the EdgeTX sound pack
(Korean). Terms: [sdcard/SOUNDS/CREDITS.md](../../sdcard/SOUNDS/CREDITS.md).

## Select a voice

Press **SYS**, open **Radio Settings** and scroll down to **Voice**, between *Country code* and *Text language*. The list
shows the folders in `/SOUNDS`. The new voice says hello as soon as you select it.

![Voice list, and the selected voice](voice.png)

## Add your own voice

Make a folder in `/SOUNDS` named `language-voice` or `language-voice-effect`, for example `german-anna`:

- Start with the English name of the language in lower case (`english`, `korean`, `german`). It decides how
  numbers are read.
- Use 24 characters or fewer.
- Use the same file names as the EdgeTX sound packs.

Two-letter folders such as `en` still work. They are hidden while a named voice of the same language exists. If
the selected folder is missing, the radio uses the two-letter folder of its voice language.
