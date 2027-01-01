# KHARMA FPV 가이드

[English](GUIDE.md) | **한국어** | [README](../../README.ko.md)

## 목차

| 하고 싶은 일 | 문서 |
|---|---|
| **처음 설치, 업데이트, EdgeTX로 되돌리기** | [설치와 업데이트](INSTALL.ko.md) |
| 브라우저에서 펌웨어와 SD카드 넣기 | [조종기 업데이트 페이지](RADIO-UPDATE.ko.md) |
| 화면 넘기기, Glance, 테마, 경고 화면, 내 로고 | [화면과 테마](SCREENS.ko.md) |
| 배터리 종류, 색 기준, 음성 경고 | [배터리와 신호](BATTERY.ko.md) |
| 음성 고르기, 내 음성 추가 | [음성](VOICES.ko.md) |
| ELRS 설정, 기체 찾기 | [앱](APPS.ko.md) |
| PID, 레이트, 필터, VTX 바꾸기 | [Betaflight 설정](BETAFLIGHT.ko.md) |
| 버전마다 바뀐 점 | [변경 이력](CHANGELOG.ko.md) |

이 페이지: [사용하기 전에](#사용하기-전에) · [버전](#버전) · [EdgeTX와 다른 점](#edgetx와-다른-점) · [SD카드 내용](#sd카드-내용) · [라이선스](#라이선스)

## 사용하기 전에

> [!WARNING]
> **표에서 자기 조종기의 파일만 쓰세요.** 하드웨어가 달라, 다른 조종기의 파일을 넣으면 켜지지 않을 수 있습니다.

| 조종기 | 화면 | 파일 |
|---|---|---|
| RadioMaster TX16S MK3 | 800x480 | `kharma-tx16smk3-<버전>.uf2` |
| RadioMaster TX16S MK2 | 480x272 | `kharma-tx16s-<버전>.bin` |
| RadioMaster TX16S MK1(처음 나온 TX16S) | 480x272 | `kharma-tx16s-<버전>.bin`(MK2와 같은 파일) |
| RadioMaster GX15 Max | 480x320 | `kharma-gx15-<버전>.uf2`(GX15와 같은 파일) |
| RadioMaster GX15 | 480x320 | `kharma-gx15-<버전>.uf2` |

표에 없는 조종기에는 쓰지 마세요.

- **EdgeTX 2.12.6을 기반으로 합니다.**
- **먼저 백업하세요.** 설치하거나 되돌리기 전에 `MODELS`와 `RADIO`를 포함한 SD카드 전체를 복사해 두세요.
- **펌웨어를 쓰기 전에 조종기 배터리를 충분히 충전하세요.** 쓰는 도중 전원이 꺼지면 조종기가 켜지지 않을 수 있습니다.
- **프로펠러를 빼고 확인하세요.** 스위치, 시동(arming), 페일세이프, 텔레메트리, 음성 경고를 확인하세요.
- 수정한 펌웨어에는 공식 배포판에 없는 문제가 생길 수 있습니다. 사용에 따른 책임은 사용자에게 있습니다.
- 되돌리려면 공식 [EdgeTX 2.12.6](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6)를 설치하고 백업을 복원하세요.

## 버전

| | |
|---|---|
| 원본 | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| KHARMA FPV 버전 | **0.7.1**. 부품마다의 버전은 **Radio Settings**의 마지막 탭에 있음 |
| 기반 버전 | **EdgeTX 2.12.6** (태그 [`v2.12.6`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6), 커밋 `d218bfefc`) |
| 지원 조종기 | RadioMaster TX16S MK3, TX16S MK2, TX16S MK1, GX15 Max, GX15 |

### 지원하는 버전

| 항목 | 지원 |
|---|---|
| EdgeTX | 2.12.6 |
| ExpressLRS 설정 화면(`elrsV3.lua`) | Lua r18: ExpressLRS 3.0.0~4.1.0 지원([버전별 표](APPS.ko.md#expresslrs-설정)) |
| Model Locator by RSSI | 1.12 |

배포마다 바뀐 점은 [변경 이력](CHANGELOG.ko.md)에 있습니다.

## EdgeTX와 다른 점

![모델 설정과 모델 목록](settings.png)

![켤 때, 끌 때, USB 연결, 부트로더, 채널 모니터, 통계](system.png)

메뉴, 페이지 순서, 버튼, 터치 조작은 EdgeTX 2.12.6와 같습니다. 다른 점은 아래와 같습니다.

| | EdgeTX 2.12.6 | 이 펌웨어 |
|---|---|---|
| 테마 | SD카드의 테마 파일 | **Dark**와 **White** 내장. SD카드의 테마 파일은 쓰지 않음 |
| 새 모델의 화면 | 빈 화면 하나 | [만들어 둔 화면 4개](SCREENS.ko.md#기본-화면) |
| 화면 넘기기 | 밀어서 넘기면 끝에서 멈춤 | [끝없이 이어지고](SCREENS.ko.md#화면-넘기기) 몇 번째 화면인지 표시 |
| 배터리와 신호 | 한 가지 색 | [초록, 노랑, 빨강](BATTERY.ko.md). 배터리 종류를 모델마다 고름 |
| 비행 정보 | 위젯을 직접 추가 | 내장 **Glance** 위젯 |
| 상단 표시줄 | 원하는 위젯 | 같음. 기본값은 시계 옆에 전압, 음량, GPS, 신호, 배터리를 한 줄로 표시 |
| 항목 메뉴 | 화면 가운데 창 | 화면 아래에서 올라오는 창 |
| 시작 경고(스로틀, 스위치) | 테마 색의 안내 | 화면 전체를 채우는 빨간 경고, 두 가지 모양 |
| 켤 때 | 로고 | 로고와, 로고 표시 시간에 맞춰 차오르는 막대 |
| 채널 모니터 | 출력과 믹서를 두 가지 색 막대로 표시 | 채널마다 카드 하나. 흰 막대는 출력, 회색 막대는 믹서 |
| 통계 | 표와 스로틀 그래프 | 시간, 타이머 3개, 스로틀 그래프를 카드로 표시 |
| 모델 목록 | 쓰는 모델에 테두리 | 쓰는 모델에 체크 표시, 고른 모델에 테두리 |
| 음성 | 언어 목록 | 음성 10가지를 폴더 이름으로 선택([음성](VOICES.ko.md) 참고) |
| 로고 버튼 | EdgeTX 로고 | KHARMA FPV 로고([내 로고](SCREENS.ko.md#내-로고로-바꾸기)로 바꿀 수 있음). 누르면 똑같이 빠른 메뉴가 열림 |

## SD카드 내용

이 저장소의 [`sdcard`](../../sdcard) 폴더와 배포 페이지의 `kharma-sdcard-<버전>.zip`은 내용이 같습니다.

- `SOUNDS`: 음성
- `IMAGES`: 모델 이미지. [내 로고](SCREENS.ko.md#내-로고로-바꾸기)도 여기에 들어감
- `SCRIPTS`: ExpressLRS 설정 화면과 Model Locator
- `kharma-versions.txt`: 위 부품들의 버전. 버전 화면에 나옵니다

조종기 USB로 작은 파일을 많이 복사하면 느려질 수 있습니다. 쓰지 않을 음성은 빼고 넣어도 됩니다.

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
