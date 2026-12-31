# KHARMA FPV 안내

[English](GUIDE.md) | **한국어** | [다운로드와 설치](../../README.ko.md)

## 사용하기 전에

> [!WARNING]
> **표에서 자기 조종기의 파일만 쓰세요.** 하드웨어가 달라, 다른 조종기의 파일을 넣으면 켜지지 않을 수 있습니다.

| 조종기 | 화면 | 파일 | 상태 |
|---|---|---|---|
| RadioMaster TX16S MK3 | 800x480 | `kharma-tx16smk3-<버전>.uf2` | 조종기에서 사용 중 |
| RadioMaster GX15 | 480x320 | `kharma-gx15-<버전>.uf2` | **시험하지 않은 버전.** 시뮬레이터로만 확인 |
| RadioMaster GX15 Max | 480x320 | `kharma-gx15-<버전>.uf2` | **시험하지 않은 버전.** 예상 지원: GX15와 같은 파일을 쓰며 짐벌, 외장만 다름 |
| RadioMaster TX16S MK2 | 480x272 | `kharma-tx16s-<버전>.bin` | **시험하지 않은 버전.** 시뮬레이터로만 확인 |
| RadioMaster TX16S MK1(처음 나온 TX16S) | 480x272 | `kharma-tx16s-<버전>.bin` | **시험하지 않은 버전.** 예상 지원: EdgeTX가 MK1과 MK2에 같은 펌웨어를 씀 |

표에 없는 조종기에는 쓰지 마세요.

- **EdgeTX 2.12.5를 기반으로 합니다.** 더 새로운 EdgeTX의 수정과 기능은 들어 있지 않습니다.
- **먼저 백업하세요.** 설치하거나 되돌리기 전에 `MODELS`와 `RADIO`를 포함한 SD카드 전체를 복사해 두세요.
- **펌웨어를 쓰기 전에 조종기 배터리를 충분히 충전하세요.** 쓰는 도중 전원이 꺼지면 조종기가 켜지지 않을 수 있습니다.
- **프로펠러를 빼고 시험하세요.** 스위치, 시동(arming), 페일세이프, 텔레메트리, 음성 경고를 확인하세요.
- 수정한 펌웨어에는 공식 배포판에 없는 문제가 생길 수 있습니다. 사용에 따른 책임은 사용자에게 있습니다.
- 되돌리려면 공식 [EdgeTX 2.12.5](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5)를 설치하고 백업을 복원하세요.

## 버전

| | |
|---|---|
| 원본 | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| KHARMA FPV 버전 | **0.4.0**. 부품마다의 버전은 **Radio Settings**의 마지막 탭에 있음 |
| 기반 버전 | **EdgeTX 2.12.5** (태그 [`v2.12.5`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5), 커밋 `0ebe2e98b`) |
| 브랜치 | 배포 `main`, 개발 `develop` |
| 지원 조종기 | RadioMaster TX16S MK3. GX15, GX15 Max, TX16S MK2, TX16S MK1은 시험하지 않음 |

### 최신 버전이 아닌 이유

지금은 **2.12.5만** 지원합니다. 더 새로운 2.12.6에서는 제작자의 TX16S MK3를 쓰는 중에 스위치와 화면이 멈췄습니다.
2.12.5로 되돌린 뒤 멈춤이 사라져 이 버전으로 만들고 있습니다. 조종기 한 대에서 겪은 일이고, 원인은 밝혀지지 않았습니다.

### 현재 상태

제작자의 TX16S MK3에서 쓰고 있으며 화면, 음성, ExpressLRS 설정 화면을 확인했습니다. 조종기 한 대에서 짧은 시간
시험한 것이니, 비행하기 전에 직접 확인하세요. GX15(GX15 Max 포함)와 TX16S(MK1, MK2)용 파일은 조종기에 설치해 본 적이 없습니다.
*No SD card*와 *Emergency mode* 화면은 컴퓨터에서만 확인했습니다.

### 지원하는 버전

| 항목 | 지원 | 다음 버전 |
|---|---|---|
| EdgeTX | 2.12.5 | 조종기에서 시험한 뒤 추가 |
| ExpressLRS 설정 화면(`elrsV3.lua`) | Lua r18: 예상 지원 3.0.0~4.1.0, 실제 기기 시험은 3.6.4만([버전별 표](../../README.ko.md#expresslrs-elrs)) | 버전마다 파일 하나씩 추가: [tools/elrs-theme](../../tools/elrs-theme/README.md) (영문) |
| Model Locator by RSSI | 1.12 | |

브랜치와 배포 이름, 버전을 추가하는 방법은 [docs/kharma/VERSIONS.md](VERSIONS.md)(영문)에 있습니다.
배포마다 바뀐 점은 [변경 이력](CHANGELOG.ko.md)에 있습니다.

## EdgeTX와 다른 점

![모델 설정과 모델 목록](settings.png)

![켤 때, 끌 때, USB 연결, 부트로더, 채널 모니터, 통계](system.png)

메뉴, 페이지 순서, 버튼, 터치 조작은 EdgeTX 2.12.5와 같습니다. 다른 점은 아래와 같습니다.

| | EdgeTX 2.12.5 | 이 펌웨어 |
|---|---|---|
| 테마 | SD카드의 테마 파일 | **Dark**와 **White** 내장. SD카드의 테마 파일은 쓰지 않음 |
| 새 모델의 화면 | 빈 화면 하나 | 만들어 둔 화면 4개 |
| 비행 정보 | 위젯을 직접 추가 | 내장 **Glance** 위젯 |
| 상단 표시줄 | 원하는 위젯 | 같음. 기본값은 시계 옆에 전압, 음량, GPS, 신호, 배터리를 한 줄로 표시 |
| 항목 메뉴 | 화면 가운데 창 | 화면 아래에서 올라오는 창 |
| 시작 경고(스로틀, 스위치) | 테마 색의 안내 | 화면 전체를 채우는 빨간 경고, 두 가지 모양 |
| 켤 때 | 로고 | 로고와, 로고 표시 시간에 맞춰 차오르는 막대 |
| 채널 모니터 | 출력과 믹서를 두 가지 색 막대로 표시 | 채널마다 카드 하나. 흰 막대는 출력, 회색 막대는 믹서 |
| 통계 | 표와 스로틀 그래프 | 시간, 타이머 3개, 스로틀 그래프를 카드로 표시 |
| 모델 목록 | 쓰는 모델에 테두리 | 쓰는 모델에 체크 표시, 고른 모델에 테두리 |
| 음성 | 언어 목록 | 음성 10가지를 폴더 이름으로 선택([음성](#음성) 참고) |
| 로고 버튼 | EdgeTX 로고 | KHARMA FPV 로고. 누르면 똑같이 빠른 메뉴가 열림 |

### 테마 바꾸기

왼쪽 위 로고를 눌러 빠른 메뉴를 열고 **Radio Settings**의 **Themes** 탭(팔레트 아이콘)으로 갑니다. **Dark**나 **White**를
누르면 바로 바뀌고 저장됩니다.

### 경고 화면 바꾸기

같은 **Themes** 화면의 *Warning screen*에서 **Type A**나 **Type B**를 누릅니다.

![경고 화면 Type A와 Type B](warnings.png)

### 기본 화면

새 모델에는 아래 화면이 들어 있습니다. 좌우로 밀어서 넘깁니다.

1. 모델 이미지가 있는 **Glance**
2. 타이머, 채널, 모델 이미지와 슬라이더, 트림
3. 이미지 없이 배터리와 신호를 크게 보여주는 **Glance**
4. 전체 채널

이미 만들어 둔 모델의 화면은 바뀌지 않습니다. 바꾸려면 빠른 메뉴에서 **UI Setup**을 엽니다.

### Glance

Glance는 전체 화면 레이아웃(`Full screen` 또는 `App mode`)에서 슬라이더와 트림을 끄고 씁니다.

| 설정 | 뜻 | 기본값 |
|---|---|---|
| Cells | 배터리 셀 수. 0이면 전압으로 계산 | 0 |
| Low cell | 셀당 저전압 기준, 0.01V 단위 | 350 (3.50V) |
| Low signal | 신호 품질(LQ) 하한, % | 70 |
| Picture | 모델 이미지 표시 | 켜짐 |

텔레메트리 센서 `RxBt`, `RQly`, `1RSS`, `TPWR`, `Capa`, `Curr`, `Sats`를 읽습니다. ExpressLRS와 Crossfire가 쓰는
이름입니다. 먼저 모델의 Telemetry 화면에서 **Discover new**를 실행하세요. 센서가 없는 값은 `--`로 나옵니다. Glance는
값을 보여주기만 하므로 음성 경고는 평소처럼 따로 설정하세요.

SD카드에 Glance라는 Lua 위젯이 이미 있으면 `WIDGETS/Glance/main.lua`를 지우세요. 그대로 두면 내장 Glance 대신
Lua 위젯이 나옵니다.

## 음성

음성 10가지가 들어 있습니다. 모두 보통 말하기보다 1.2배 빠릅니다. `english-bella`는 0.4.0에서 더했습니다.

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

### 음성 고르기

**SYS** 버튼을 누르고 **Radio Settings**에서 아래로 내려 **Voice**를 누릅니다. *Country code*와 *Text language* 사이에 있습니다.
목록에는 `/SOUNDS`의 폴더 이름이 나오고, 고르면 바로 그 목소리로 인사합니다.

![음성 목록과 고른 음성](voice.png)

### 내 음성 추가하기

`/SOUNDS`에 `언어-목소리` 또는 `언어-목소리-효과` 이름으로 폴더를 만듭니다. 예: `korean-minsu`

- 영어 소문자로 쓴 언어 이름(`english`, `korean`, `german` 등)으로 시작합니다. 숫자를 읽는 방식이 이 이름으로 정해집니다.
- 이름은 24자까지 쓸 수 있습니다.
- 파일 이름은 EdgeTX 음성팩과 같아야 합니다.

`en` 같은 두 글자 폴더도 그대로 쓸 수 있습니다. 다만 같은 언어의 새 이름 폴더가 있으면 목록에서 숨깁니다. 고른 폴더가
없어지면 조종기에 설정된 음성 언어의 두 글자 폴더를 씁니다.

## SD카드 내용

이 저장소의 [`sdcard`](../../sdcard) 폴더와 배포 페이지의 `kharma-sdcard-<버전>.zip`은 내용이 같습니다.

- `SOUNDS`: 음성
- `IMAGES`: 모델 이미지
- `SCRIPTS`: ExpressLRS 설정 화면과 Model Locator
- `kharma-versions.txt`: 위 부품들의 버전. 버전 화면에 나옵니다

조종기 USB로 작은 파일을 많이 복사하면 느려질 수 있습니다. 쓰지 않을 음성은 빼고 넣어도 됩니다.

## 앱

Lua 앱 두 개를 같은 디자인으로 맞췄습니다. Dark와 White 테마를 따라가며, SD카드 내용에 들어 있습니다.

![ExpressLRS와 Model Locator](apps.png)

- **ExpressLRS 설정**(Lua r18): 누른 줄이 바로 동작하고, Bind 같은 명령은 두 번 눌러야 실행됩니다.
  자세한 내용은 [tools/elrs-theme](../../tools/elrs-theme/README.md)(영문)에 있습니다.
- **Model Locator by RSSI** 1.12: 수정한 파일은 [app.lua](../../tools/locator-theme/app.lua)입니다.

다른 Lua 도구의 화면은 바뀌지 않습니다.

## 라이선스

EdgeTX와 같은 **GNU General Public License 버전 2**를 따릅니다. [LICENSE](../../LICENSE)를 참고하세요. 어떤 보증도 하지 않습니다.
EdgeTX와 그 바탕이 된 프로젝트(OpenTX, th9x, er9x, gruvin9x)의 저작권 표시는 소스 파일에 그대로 있습니다. 이 펌웨어의
빌드를 나눌 때는 같은 라이선스로 소스 코드도 제공해야 합니다. 이 포크에서 고친 파일에는 "Modified by KHARMA FPV"와
날짜를 적었고, `radio/src/bitmaps/800x480`과 `radio/src/bitmaps/480x272`의 아이콘도 2026년 12월에 바꿨습니다.

아래 항목에는 별도의 조건이 있습니다. 출처와 전문은 [docs/kharma/licenses](licenses/README.md)(영문)에 있습니다.

| 항목 | 라이선스 |
|---|---|
| [Inter](https://github.com/rsms/inter) 글꼴(화면 글자) | [SIL Open Font License 1.1](../../radio/src/fonts/Inter/OFL.txt) |
| [Antonio](https://fonts.google.com/specimen/Antonio) 글꼴(로고, 경고 화면) | [SIL Open Font License 1.1](../../radio/src/fonts/Antonio/OFL.txt) |
| [Lucide](https://lucide.dev) 아이콘 | [ISC License](licenses/Lucide-ISC.txt) |
| ExpressLRS 설정 화면, Model Locator | GPLv2, 고친 내용은 파일에 표시. ExpressLRS 프로젝트 자체는 GPLv3 |
| 음성 | 음성마다 다름. 나나와 미타마는 **GPL이 아니며**, 미타마는 비상업 용도만 가능. [CREDITS.md](../../sdcard/SOUNDS/CREDITS.md) 참고 |
| 모델 로고와 문양 | **GPL이 아님.** 각 소유자의 자산. [sdcard/IMAGES/README.md](../../sdcard/IMAGES/README.md) 참고 |
