# RadioMaster 조종기용 KHARMA FPV 펌웨어

[English](README.md) | **한국어**

[EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.5의 화면을 새로 디자인한 비공식 포크입니다.

> [!TIP]
> **브라우저로 설치: <https://kharmafpv.github.io/kharma-fpv/>** (조종기 업데이트 페이지, 시험판 0.1.0)
> 컴퓨터의 Chrome이나 Edge에서 펌웨어와 SD카드를 넣습니다. 음성과 부품을 골라 필요한 것만 넣습니다. 쓰는 법: [조종기 업데이트 안내](docs/kharma/RADIO-UPDATE.ko.md). 아래 파일로 직접 설치해도 됩니다.

## 다운로드 (0.4.0)

| 조종기 | 받을 파일 | 실제 기기 시험 |
|---|---|---|
| RadioMaster TX16S MK3 | [**kharma-tx16smk3-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16smk3-0.4.0.uf2) | **0.3.1로 시험함**. 0.4.0은 펌웨어 소스에서 판 번호만 다르고, 이 파일은 조종기에 아직 넣어 보지 않음 |
| RadioMaster GX15 | [**kharma-gx15-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-gx15-0.4.0.uf2) | **시험 안 함**(시뮬레이터로만 확인) |
| RadioMaster GX15 Max | [**kharma-gx15-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-gx15-0.4.0.uf2)(GX15와 같은 파일) | **시험 안 함**. 예상 지원: GX15와 짐벌, 외장만 다름 |
| RadioMaster TX16S MK2 | [**kharma-tx16s-0.4.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16s-0.4.0.bin) | **시험 안 함**(시뮬레이터로만 확인) |
| RadioMaster TX16S MK1(처음 나온 TX16S) | [**kharma-tx16s-0.4.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16s-0.4.0.bin)(MK2와 같은 파일) | **시험 안 함**. 예상 지원: EdgeTX가 MK1과 MK2에 같은 펌웨어를 씀 |
| 모든 조종기: SD카드 내용(음성, 이미지, **ELRS 설정 화면**) | [**kharma-sdcard-0.4.0.zip**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-sdcard-0.4.0.zip) (381 MB) | |

**조종기 파일 하나와 SD카드 묶음**을 받습니다. 자기 조종기의 파일만 쓰세요. 다른 파일을 넣으면 켜지지 않을 수 있습니다.
이전 버전과 체크섬은 [배포 페이지](https://github.com/kharmafpv/kharma-fpv/releases)에 있습니다.

### 0.4.0에 들어 있는 버전

| 부품 | 버전 |
|---|---|
| EdgeTX | **2.12.5** |
| ELRS 설정 화면 | **Lua r18**: [되는 ELRS 버전](#expresslrs-elrs) |
| Model Locator by RSSI | 1.12 |
| ELRS 모듈·수신기 펌웨어 | 들어 있지 않음 |

## 설치

> [!WARNING]
> 먼저 SD카드를 백업하고, 프로펠러를 빼고 하세요. 책임과 되돌리는 방법은 [사용하기 전에](docs/kharma/GUIDE.ko.md#사용하기-전에)에 있습니다.
>
> 펌웨어를 쓰기 전에 조종기 배터리를 충분히 충전하세요. 쓰는 도중 전원이 꺼지면 조종기가 켜지지 않을 수 있습니다.

처음 설치하면 [1번](#처음-설치)부터 모두 합니다. 0.2.0 이하를 쓰고 있다면 [변경 이력](docs/kharma/CHANGELOG.ko.md)에서 바뀐 부품을 확인하세요.

### 0.3.1을 쓰고 있다면: 꼭 할 일 없음

펌웨어, ELRS 설정 화면, 이미지, Model Locator는 그대로입니다. 새 음성을 쓰려면 SD카드 zip에서 `SOUNDS/english-bella`와 `kharma-versions.txt`를
복사하거나, 조종기 업데이트 페이지에서 고르세요.

### 0.3.0을 쓰고 있다면: 작은 파일 2개만

펌웨어와 SD카드 묶음은 다시 받지 않아도 됩니다.

1. [**elrsV3.lua**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.1/elrsV3.lua)와 [**kharma-versions.txt**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.1/kharma-versions.txt)를 받습니다.
2. 조종기를 켠 채 USB로 연결하고 *USB Storage*를 고릅니다.
3. `elrsV3.lua`는 SD카드의 `SCRIPTS/TOOLS`에, `kharma-versions.txt`는 SD카드 맨 위에 복사합니다. 같은 이름의 파일은 바꿉니다.
4. `SCRIPTS/TOOLS/elrsV3.luac`가 있으면 지웁니다.
5. 컴퓨터에서 드라이브를 추출하고 USB를 뽑습니다. **설치 완료 화면은 나오지 않습니다.**
6. ELRS 설정 화면을 열어 맨 아래 **Exit** 줄에 `Lua r18`이 보이면 끝입니다. 펌웨어는 그대로라서 버전 화면의 `KHARMA FPV` 줄에는 0.3.0이 나옵니다.

0.4.0까지의 다른 변화는 필요할 때만 넣으면 됩니다.

### 처음 설치

**1. SD카드를 백업합니다.** 조종기를 USB로 연결하고 *USB Storage*를 고른 뒤 전체를 컴퓨터에 복사합니다.

**2. SD카드 내용을 넣습니다.** 압축을 풀고 안에 있는 폴더를 SD카드 맨 위에 복사합니다. 이름이 같은 파일은 바뀝니다.
모델과 설정은 들어 있지 않습니다. SD카드에 `SCRIPTS/TOOLS/elrsV3.luac`가 있으면 지웁니다. 조종기의 USB보다
SD카드 리더기가 훨씬 빠릅니다.

**3. 펌웨어를 설치합니다.**

TX16S MK3, GX15, GX15 Max:

1. 조종기 전원을 끕니다.
2. 좌우 수평 트림을 모두 안쪽(서로 마주 보는 쪽)으로 민 채 전원을 켭니다. 부트로더 화면이 나옵니다.
3. USB를 연결하면 `KHARMA_UF2` 드라이브가 나타납니다. 조종기에 EdgeTX나 KHARMA FPV 0.2.0 이하가 들어 있으면
   이름이 `EDGETX_UF2`입니다. 드라이브가 없으면 공식 EdgeTX 2.12.5를 먼저 설치하세요.
4. `.uf2` 파일을 그 드라이브에 복사합니다. 복사가 끝나기 전에 SD카드 드라이브를 추출하지 마세요.
5. 조종기에 `Writing complete`가 나오면 USB를 뽑습니다. 조종기가 다시 켜집니다.

TX16S MK2와 MK1(설치용 드라이브가 없습니다):

1. `.bin` 파일을 SD카드의 `FIRMWARE` 폴더에 복사합니다.
2. 조종기를 끄고, 좌우 수평 트림을 모두 안쪽으로 민 채 전원을 켭니다. 부트로더 화면이 나옵니다.
3. *Write firmware*를 고르고 파일을 선택한 뒤 **ENTER**를 길게 누릅니다.
4. 끝나면 **RTN**을 길게 눌러 다시 켭니다. 그 전에는 전원을 끄지 마세요.
5. 부트로더는 이전 것이 그대로 남습니다. 새 부트로더도 넣으려면 조종기의 SD카드 화면에서 같은 `.bin` 파일을 **ENTER**로
   길게 누르고 *Flash bootloader*를 고릅니다.

**4. 비행하기 전에 프로펠러를 빼고 모든 기능을 확인하세요.**

## ExpressLRS (ELRS)

ELRS 설정 화면도 같은 디자인입니다. SD카드 묶음에 들어 있어 따로 받을 것이 없습니다.

![ELRS 설정 화면과 Model Locator](docs/kharma/apps.png)

| 모듈의 ExpressLRS 버전 | 예상 지원 | 실제 기기 시험 |
|---|---|---|
| **3.6.4** | 지원 | **시험함**: TX16S MK3 내장 모듈 |
| 4.1.0 | 지원 | 시험 안 함(ELRS 공식 시험기로만 확인) |
| 3.0.0~3.6.3, 4.0.0, 4.0.1 | 지원 | 시험 안 함 |
| 4.2.0 이상 | 모름(아직 정식 배포 전) | 시험 안 함 |
| 2.x 이하 | 지원하지 않음 | 시험 안 함 |

「예상 지원」의 근거: 통신 부분이 ELRS 공식 스크립트 **Lua r18**과 같고, ELRS는 이 파일을 모든 버전용으로 배포합니다.

- **내 버전 보기:** ELRS 설정 화면의 맨 아래에 `3.6.4`처럼 나옵니다.
- **문제가 있으면:** SD카드에서 `SCRIPTS/TOOLS/elrsV3.lua`를 지우고 [공식 스크립트](https://github.com/ExpressLRS/Lua/releases/latest)를 SD카드 맨 위에 풀어 쓰세요.
- **이 화면은 설정만 바꿉니다.** 조종 신호는 스크립트가 아니라 펌웨어가 보냅니다.
- **여는 곳:** 왼쪽 위 로고 › **Radio Settings** › **Apps** 탭(네모 네 개 아이콘) › **ExpressLRS**
- **값 바꾸기:** 줄을 누르고 `<` `>`로 고른 뒤 **Save**
- **Bind, WiFi 같은 명령:** 두 번 눌러야 실행됩니다.
- ELRS **모듈과 수신기의 펌웨어는 들어 있지 않고**, 설치해도 바뀌지 않습니다. 업데이트는 [ExpressLRS](https://www.expresslrs.org)에서 합니다.

신호 세기로 기체를 찾는 **Model Locator**도 같은 **Apps** 탭에 있습니다.

## Betaflight 설정 (시험판)

조종기에서 Betaflight 기체의 PID, 레이트, 필터, VTX를 바꿉니다. TX16S MK3 화면에서도 열립니다. 시뮬레이터로만 확인했습니다. 조종기 업데이트
페이지에서 고르는 옵션이고 SD카드 zip에는 없습니다: [Betaflight 안내](docs/kharma/BETAFLIGHT.ko.md).

<img src="docs/kharma/images/betaflight/pids-800x480.png" width="400" alt="Betaflight 설정 화면, PID 페이지(시뮬레이터)">

## 화면

![기본 화면, Dark 테마](docs/kharma/screens.png)

![White 테마](docs/kharma/white.png)

GX15(위)와 TX16S MK2(아래):

![GX15와 TX16S MK2의 기본 화면](docs/kharma/small-screens.png)

*시뮬레이터 화면입니다.*

## 자주 쓰는 설정

- **테마(Dark / White), 경고 화면:** 왼쪽 위 로고 › **Radio Settings** › **Themes** 탭(팔레트 아이콘)
- **음성 10가지:** **SYS** 버튼 › **Radio Settings** › **Voice**

메뉴와 조작 방법은 EdgeTX 2.12.5와 같습니다. 달라진 점, 화면과 음성 설정, 지원 버전은 [안내](docs/kharma/GUIDE.ko.md)에,
버전마다 바뀐 점은 [변경 이력](docs/kharma/CHANGELOG.ko.md)에 있습니다.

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
