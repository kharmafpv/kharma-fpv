<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/kharma/images/logo-dark.svg">
    <img src="docs/kharma/images/logo-light.svg" width="180" alt="KHARMA FPV">
  </picture>
</p>

# RadioMaster 조종기용 KHARMA FPV 펌웨어

[English](README.md) | **한국어**

[EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.6의 화면을 새로 디자인한 비공식 포크입니다.

> [!TIP]
> **브라우저로 설치: <https://kharmafpv.github.io/kharma-fpv/>** (조종기 업데이트 페이지 0.3.1)
> 컴퓨터의 Chrome이나 Edge에서 펌웨어와 SD카드를 넣습니다. 음성과 부품을 골라 필요한 것만 넣습니다. 쓰는 법: [조종기 업데이트 안내](docs/kharma/RADIO-UPDATE.ko.md). 아래 파일로 직접 설치해도 됩니다.

## 가이드

| | |
|---|---|
| **[설치와 업데이트](docs/kharma/INSTALL.ko.md)** | 처음 설치, 조종기 업데이트, EdgeTX로 되돌리기, 문제 해결 |
| [조종기 업데이트 페이지](docs/kharma/RADIO-UPDATE.ko.md) | 브라우저에서 펌웨어와 SD카드 넣기 |
| [화면과 테마](docs/kharma/SCREENS.ko.md) | 화면 넘기기, Glance, 전체 화면, 테마, 내 로고 |
| [배터리와 신호](docs/kharma/BATTERY.ko.md) | 배터리 종류, 초록·노랑·빨강 기준, 음성 경고 |
| [음성](docs/kharma/VOICES.ko.md) | 음성 10가지, 내 음성 추가 |
| [앱](docs/kharma/APPS.ko.md) | ELRS 설정, Model Locator |
| [Betaflight 설정](docs/kharma/BETAFLIGHT.ko.md) | 조종기에서 PID, 레이트, 필터, VTX 바꾸기 |
| [전체 목차](docs/kharma/GUIDE.ko.md) | EdgeTX와 다른 점, 버전, 라이선스 |

## 다운로드

최신 버전: **0.7.1**

| 조종기 | 받을 파일 |
|---|---|
| RadioMaster TX16S MK3 | [**kharma-tx16smk3-0.7.1.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-tx16smk3-0.7.1.uf2) |
| RadioMaster TX16S MK2 | [**kharma-tx16s-0.7.1.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-tx16s-0.7.1.bin) |
| RadioMaster TX16S MK1(처음 나온 TX16S) | [**kharma-tx16s-0.7.1.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-tx16s-0.7.1.bin)(MK2와 같은 파일) |
| RadioMaster GX15 Max | [**kharma-gx15-0.7.1.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-gx15-0.7.1.uf2)(GX15와 같은 파일) |
| RadioMaster GX15 | [**kharma-gx15-0.7.1.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-gx15-0.7.1.uf2) |
| 모든 조종기: SD카드 내용(음성, 이미지, **ELRS 설정 화면**) | [**kharma-sdcard-0.7.1.zip**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.1/kharma-sdcard-0.7.1.zip) (381 MB) |

**조종기 파일 하나와 SD카드 묶음**을 받습니다. 자기 조종기의 파일만 쓰세요. 다른 파일을 넣으면 켜지지 않을 수 있습니다.
이전 버전과 체크섬은 [배포 페이지](https://github.com/kharmafpv/kharma-fpv/releases)에 있습니다.

### 0.7.1에 들어 있는 버전

| 부품 | 버전 |
|---|---|
| EdgeTX | **2.12.6** |
| ELRS 설정 화면 | **Lua r18**: [되는 ELRS 버전](#expresslrs-elrs) |
| Model Locator by RSSI | 1.12 |
| ELRS 모듈·수신기 펌웨어 | 들어 있지 않음 |

## 설치

> [!WARNING]
> 먼저 SD카드를 백업하고, 조종기 배터리를 충분히 충전하고, 프로펠러를 빼고 하세요. 쓰는 도중 전원이 꺼지면 조종기가 켜지지 않을 수 있습니다.
> 책임과 지원 조종기는 [사용하기 전에](docs/kharma/GUIDE.ko.md#사용하기-전에)에 있습니다.

### 처음 설치

- **브라우저로(권장):** <https://kharmafpv.github.io/kharma-fpv/> 를 Chrome이나 Edge로 열고 1단계 펌웨어, 2단계 SD카드를 넣습니다.
- **파일로 직접:** [파일로 직접 설치](docs/kharma/INSTALL.ko.md#파일로-직접-설치)를 따라 합니다. TX16S MK2와 MK1의 펌웨어는 [조종기에서](docs/kharma/INSTALL.ko.md#tx16s-mk2-mk1) 넣습니다.

### 이전 버전에서 올릴 때

브라우저로는 처음 설치와 순서가 같습니다. 파일로 올릴 때는 쓰고 있는 버전에 따라 할 일이 다릅니다: [이전 버전에서 올릴 때](docs/kharma/INSTALL.ko.md#이전-버전에서-올릴-때).

EdgeTX로 돌아가는 방법: [EdgeTX로 되돌리기](docs/kharma/INSTALL.ko.md#edgetx로-되돌리기)

## ExpressLRS (ELRS)

ELRS 설정 화면도 같은 디자인이고, SD카드 묶음에 들어 있습니다. 모듈의 ExpressLRS **3.0.0~4.1.0**을 지원합니다(2.x 이하는 지원하지 않음).
쓰는 법과 문제 해결은 [앱 안내](docs/kharma/APPS.ko.md#expresslrs-설정)에 있습니다.

![ELRS 설정 화면과 Model Locator](docs/kharma/apps.png)

## Betaflight 설정

조종기에서 Betaflight 기체의 PID, 레이트, 필터, VTX를 바꿉니다. TX16S MK3 화면에서도 열립니다.
조종기 업데이트 페이지에서 고르는 옵션이고 SD카드 zip에는 없습니다: [Betaflight 안내](docs/kharma/BETAFLIGHT.ko.md).

<img src="docs/kharma/images/betaflight/pids-800x480.png" width="400" alt="Betaflight 설정 화면, PID 페이지(시뮬레이터)">

## 화면

![기본 화면, Dark 테마](docs/kharma/screens.png)

![White 테마](docs/kharma/white.png)

GX15(위)와 TX16S MK2(아래):

![GX15와 TX16S MK2의 기본 화면](docs/kharma/small-screens.png)

*시뮬레이터 화면입니다.*

배터리와 신호는 초록, 노랑, 빨강으로 바뀝니다([설정](docs/kharma/BATTERY.ko.md)):

![정상, 주의, 경고](docs/kharma/images/battery/levels.png)

## 자주 쓰는 설정

- **테마(Dark / White), 경고 화면, 화면 번호 표시:** 왼쪽 위 로고 › **Radio Settings** › **Themes** 탭(팔레트 아이콘)
- **음성 10가지:** **SYS** 버튼 › **Radio Settings** › **Voice**
- **배터리 종류와 경고:** **MDL** 버튼 › **Telemetry** 탭(안테나 아이콘) › **Battery and signal**
- **전체 화면에서 나가기:** **RTN** 버튼을 1초쯤 길게 누름

메뉴와 조작 방법은 EdgeTX 2.12.6와 같습니다.

Special thanks to my **FPV crew**: **HanFPV** ([Instagram](https://www.instagram.com/hanfpv_/) · [YouTube](https://www.youtube.com/@hanfpv)),
**경희궁카이** ([Instagram](https://www.instagram.com/gungkai_fpv/) · [YouTube](https://www.youtube.com/@fpv_pilot)),
**뚠뚠** ([Instagram](https://www.instagram.com/slicefpv_/) · [YouTube](https://www.youtube.com/@sliceofflying)),
**빈티지** ([Instagram](https://www.instagram.com/jaekoo.kang/)),
**융군** ([Instagram](https://www.instagram.com/yoongoon_fpv/) · [YouTube](https://www.youtube.com/@YOONGOON_FPV))

## 라이선스

비공식 포크이며 EdgeTX 팀과 RadioMaster는 지원하지 않습니다. 문제를 EdgeTX에 신고하지 마세요.

펌웨어는 EdgeTX와 같은 [GPL-2.0](LICENSE)이고, 어떤 보증도 하지 않습니다. 음성과 모델 로고는 GPL이 아니며, 미타마 음성은
비상업 용도만 가능합니다: [자세한 조건](docs/kharma/GUIDE.ko.md#라이선스).

음성: VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ, Kokoro-82M, EdgeTX 음성팩. 일부 아이콘은 [ICONS8](https://icons8.com)에서
제공했습니다. [EdgeTX](https://edgetx.org) 팀과 커뮤니티에 감사드립니다.
