# 음성

[English](VOICES.md) | **한국어** | [가이드 목차](GUIDE.ko.md)

음성 10가지가 들어 있습니다. 모두 보통 말하기보다 1.2배 빠릅니다.

| 폴더 | 언어 | 목소리 | 효과 |
|---|---|---|---|
| `english-nana` (기본) | 영어 | 하루카 나나 | 없음 |
| `english-nana-computer` | 영어 | 하루카 나나 | 우주선 컴퓨터 |
| `english-nana-radio` | 영어 | 하루카 나나 | 무전기 |
| `english-mitama` | 영어 | 아카츠키 미타마 | 없음 |
| `english-mitama-computer` | 영어 | 아카츠키 미타마 | 우주선 컴퓨터 |
| `english-mitama-radio` | 영어 | 아카츠키 미타마 | 무전기 |
| `english-bella` | 영어 | Bella | 없음 |
| `english-bella-computer` | 영어 | Bella | 우주선 컴퓨터 |
| `english-bella-radio` | 영어 | Bella | 무전기 |
| `korean-female` | 한국어 | 여성 | 없음 |

켤 때 영어 음성은 "Welcome to KHARMA FPV"라고 말하고, 한국어 음성은 EdgeTX의 인사말 그대로입니다.
나나와 미타마는 일본어 억양의 영어로 말합니다. 음성을 고르기 전에는 `english-nana`와 내용이 같은 `en` 폴더를 씁니다.

제작: VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ(비상업 용도만), Kokoro-82M(Bella), EdgeTX 음성팩(한국어). 이용 조건은
[sdcard/SOUNDS/CREDITS.md](../../sdcard/SOUNDS/CREDITS.md)(영문)에 있습니다.

## 음성 고르기

**SYS** 버튼을 누르고 **Radio Settings**에서 아래로 내려 **Voice**를 누릅니다. *Country code*와 *Text language* 사이에 있습니다.
목록에는 `/SOUNDS`의 폴더 이름이 나오고, 고르면 바로 그 목소리로 인사합니다.

![음성 목록과 고른 음성](voice.png)

## 내 음성 추가하기

`/SOUNDS`에 `언어-목소리` 또는 `언어-목소리-효과` 이름으로 폴더를 만듭니다. 예: `korean-minsu`

- 영어 소문자로 쓴 언어 이름(`english`, `korean`, `german` 등)으로 시작합니다. 숫자를 읽는 방식이 이 이름으로 정해집니다.
- 이름은 24자까지 쓸 수 있습니다.
- 파일 이름은 EdgeTX 음성팩과 같아야 합니다.

`en` 같은 두 글자 폴더도 그대로 쓸 수 있습니다. 다만 같은 언어의 새 이름 폴더가 있으면 목록에서 숨깁니다. 고른 폴더가
없어지면 조종기에 설정된 음성 언어의 두 글자 폴더를 씁니다.
