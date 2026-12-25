# RadioMaster 조종기용 KHARMA FPV 펌웨어

[English](README.md) | **한국어**

[EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.5의 화면을 새로 디자인한 비공식 포크입니다.

## 다운로드 (0.3.0)

| 조종기 | 받을 파일 | 상태 |
|---|---|---|
| RadioMaster TX16S MK3 | [**kharma-tx16smk3-0.3.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.0/kharma-tx16smk3-0.3.0.uf2) | 조종기에서 확인 |
| RadioMaster GX15 | [**kharma-gx15-0.3.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.0/kharma-gx15-0.3.0.uf2) | **시험하지 않은 버전** |
| RadioMaster TX16S MK2 | [**kharma-tx16s-0.3.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.0/kharma-tx16s-0.3.0.bin) | **시험하지 않은 버전** |
| 모든 조종기: SD카드 내용(음성, 이미지, **ELRS 설정 화면**) | [**kharma-sdcard-0.3.0.zip**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.0/kharma-sdcard-0.3.0.zip) (357 MB) | |

**조종기 파일 하나와 SD카드 묶음**을 받습니다. 자기 조종기의 파일만 쓰세요. 다른 파일을 넣으면 켜지지 않을 수 있습니다.
이전 버전과 체크섬은 [배포 페이지](https://github.com/kharmafpv/kharma-fpv/releases)에 있습니다.

### 0.3.0에 들어 있는 버전

| 부품 | 버전 |
|---|---|
| EdgeTX | **2.12.5** |
| ELRS 설정 화면 | **Lua r16**: ExpressLRS **3.6.2~4.0.1**용. 4.1.0 이상은 [아래 표](#expresslrs-elrs)를 먼저 확인하세요 |
| Model Locator by RSSI | 1.12 |
| ELRS 모듈·수신기 펌웨어 | 들어 있지 않음 |

## 설치

> [!WARNING]
> 먼저 SD카드를 백업하고, 프로펠러를 빼고 하세요. 책임과 되돌리는 방법은 [사용하기 전에](docs/kharma/GUIDE.ko.md#사용하기-전에)에 있습니다.

처음 설치하면 1번부터 모두 합니다. 이미 KHARMA FPV를 쓰고 있다면 [변경 이력](docs/kharma/CHANGELOG.ko.md)에서 바뀐 부품만
확인해 넣으면 됩니다.

**1. SD카드를 백업합니다.** 조종기를 USB로 연결하고 *USB Storage*를 고른 뒤 전체를 컴퓨터에 복사합니다.

**2. SD카드 내용을 넣습니다.** 압축을 풀고 안에 있는 폴더를 SD카드 맨 위에 복사합니다. 이름이 같은 파일은 바뀝니다.
모델과 설정은 들어 있지 않습니다. SD카드에 `SCRIPTS/TOOLS/elrsV3.luac`가 있으면 지웁니다. 조종기의 USB보다
SD카드 리더기가 훨씬 빠릅니다.

**3. 펌웨어를 설치합니다.**

TX16S MK3와 GX15:

1. 조종기 전원을 끕니다.
2. 좌우 수평 트림을 모두 안쪽(서로 마주 보는 쪽)으로 민 채 전원을 켭니다. 부트로더 화면이 나옵니다.
3. USB를 연결하면 `KHARMA_UF2` 드라이브가 나타납니다. 조종기에 EdgeTX나 KHARMA FPV 0.2.0 이하가 들어 있으면
   이름이 `EDGETX_UF2`입니다. 드라이브가 없으면 공식 EdgeTX 2.12.5를 먼저 설치하세요.
4. `.uf2` 파일을 그 드라이브에 복사합니다. 복사가 끝나기 전에 SD카드 드라이브를 추출하지 마세요.
5. 조종기에 `Writing complete`가 나오면 USB를 뽑습니다. 조종기가 다시 켜집니다.

TX16S MK2(설치용 드라이브가 없습니다):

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

| 모듈의 ExpressLRS 버전 | 이 ELRS 설정 화면(Lua r16) | 할 일 |
|---|---|---|
| **3.6.4** | **조종기에서 확인**(TX16S MK3 내장 모듈) | 그대로 사용 |
| 3.6.2, 3.6.3, 4.0.0, 4.0.1 | 공식 스크립트도 같은 r16. 조종기에서는 시험하지 않음 | 그대로 사용 |
| **4.1.0 이상** | **시험하지 않음.** 공식 스크립트는 r18 이상 | [공식 스크립트](https://github.com/ExpressLRS/Lua/releases/latest) 사용 |
| 3.6.1 이하 | **시험하지 않음.** 공식 스크립트는 r15 이하 | 모듈을 업데이트하거나 [공식 스크립트](https://github.com/ExpressLRS/Lua/releases/latest) 사용 |

- **내 버전 보기:** ELRS 설정 화면의 맨 아래에 `3.6.4`처럼 나옵니다.
- **공식 스크립트로 바꾸기:** SD카드에서 `SCRIPTS/TOOLS/elrsV3.lua`를 지우고 공식 묶음을 SD카드 맨 위에 풉니다. ELRS 3.5.4 이상은
  `expresslrs-lua-<버전>.zip`, 그보다 오래된 버전은 `expresslrs-lua-legacy.zip`입니다. 화면 모양은 공식 디자인으로 바뀝니다.
- **이 화면은 설정만 바꿉니다.** 조종 신호는 스크립트가 아니라 펌웨어가 보냅니다.
- **여는 곳:** 왼쪽 위 로고 › **Radio Settings** › **Apps** 탭(네모 네 개 아이콘) › **ExpressLRS**
- **값 바꾸기:** 줄을 누르고 `<` `>`로 고른 뒤 **Save**
- **Bind, WiFi 같은 명령:** 두 번 눌러야 실행됩니다.
- ELRS **모듈과 수신기의 펌웨어는 들어 있지 않고**, 설치해도 바뀌지 않습니다. 업데이트는 [ExpressLRS](https://www.expresslrs.org)에서 합니다.

신호 세기로 기체를 찾는 **Model Locator**도 같은 **Apps** 탭에 있습니다.

## 화면

![기본 화면, Dark 테마](docs/kharma/screens.png)

![White 테마](docs/kharma/white.png)

GX15(위)와 TX16S MK2(아래):

![GX15와 TX16S MK2의 기본 화면](docs/kharma/small-screens.png)

*시뮬레이터 화면입니다.*

## 자주 쓰는 설정

- **테마(Dark / White), 경고 화면:** 왼쪽 위 로고 › **Radio Settings** › **Themes** 탭(팔레트 아이콘)
- **음성 9가지:** **SYS** 버튼 › **Radio Settings** › **Voice**

메뉴와 조작 방법은 EdgeTX 2.12.5와 같습니다. 달라진 점, 화면과 음성 설정, 지원 버전은 [안내](docs/kharma/GUIDE.ko.md)에,
버전마다 바뀐 점은 [변경 이력](docs/kharma/CHANGELOG.ko.md)에 있습니다.

## 라이선스

비공식 포크이며 EdgeTX 팀과 RadioMaster는 지원하지 않습니다. 문제를 EdgeTX에 신고하지 마세요.

펌웨어는 EdgeTX와 같은 [GPL-2.0](LICENSE)이고, 어떤 보증도 하지 않습니다. 음성과 모델 로고는 GPL이 아니며, 미타마 음성은
비상업 용도만 가능합니다: [자세한 조건](docs/kharma/GUIDE.ko.md#라이선스).

음성: VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ, Kokoro-82M, EdgeTX 음성팩. 일부 아이콘은 [ICONS8](https://icons8.com)에서
제공했습니다. [EdgeTX](https://edgetx.org) 팀과 커뮤니티에 감사드립니다.
