# Betaflight 설정 화면 (KHARMA 판)

[English](BETAFLIGHT.md) | **한국어** | [README로 돌아가기](../../README.ko.md)

컴퓨터 없이 조종기에서 Betaflight 기체의 PID, 레이트, 필터, VTX를 바꾸는 화면입니다.
[Betaflight TX Lua Scripts 1.8.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0)을 KHARMA 디자인과 터치 조작으로 고쳤습니다.

> [!WARNING]
> **시험판 0.1.0입니다. 시뮬레이터로만 확인했고, 실제 조종기와 기체로는 시험하지 않았습니다.** 프로펠러를 빼고 설정을 바꾸고,
> 비행하기 전에 Betaflight Configurator에서 값을 확인하세요.
>
> **배포 파일의 SD카드 zip에는 들어 있지 않습니다.** 아직 시험 중인 [조종기 업데이트 페이지](RADIO-UPDATE.ko.md)에서 고르는 옵션입니다.

| 첫 화면 | PIDs 1 |
|---|---|
| ![첫 화면, 800x480](images/betaflight/menu-800x480.png) | ![PIDs 1, 800x480](images/betaflight/pids-800x480.png) |

*TX16S MK3(800x480). 그림은 모두 예시 값을 넣은 시뮬레이터 화면입니다.*

## 필요한 것

- KHARMA FPV나 EdgeTX가 들어 있는 조종기
- 모듈과 수신기의 **ExpressLRS 2.0.1 이상**
- Betaflight *Receiver* 탭에서 켠 **텔레메트리**
- 조종기에서 모듈의 Baud rate **400K**(원본의 권장값)

원본은 Crossfire, Tracer, FrSky SmartPort, Ghost도 지원합니다. KHARMA 판은 이 모듈들로 확인하지 않았습니다.

## 넣는 법

**조종기 업데이트 페이지:** 2단계(SD카드)의 「Betaflight 설정 화면 (Lua)」에서 **KHARMA**를 고르고 넣습니다. 기본값은 「넣지 않음」입니다.

**직접 복사:** SD카드를 백업한 뒤 [`web/radio-update/parts/betaflight/kharma`](../../web/radio-update/parts/betaflight/kharma)의 파일을
SD카드의 같은 위치에 복사합니다.

| SD카드 위치 | 내용 |
|---|---|
| `SCRIPTS/TOOLS/` | `bf.lua`, `bfCms.lua` |
| `SCRIPTS/BF/` | 폴더 전체 |
| `SCRIPTS/FUNCTIONS/` | `bfbkgd.lua`, `bfpids.lua` |

SD카드에 `SCRIPTS/TOOLS/bf.luac`가 있으면 지웁니다.

## 처음 실행

1. 기체를 켜고 조종기에 텔레메트리가 들어올 때까지 기다립니다.
2. 왼쪽 위 로고 › **Radio Settings** › **Apps** 탭(네모 네 개 아이콘) › **Betaflight setup**을 엽니다.
3. **처음 한 번은 파일을 준비만 하고 닫힙니다.** 다시 여세요.
4. 처음 연결한 기체라면 보드 정보와 VTX 표를 먼저 내려받습니다. 시간이 걸릴 수 있습니다.

## 쓰는 법

- **페이지 열기, 값 바꾸기:** 누릅니다. 값은 `<` `>`로 바꾸고 **OK**를 누릅니다. 휠과 **ENTER**로도 됩니다.
- **저장:** 값을 바꾸면 위에 나오는 **Save**를 눌러야 기체로 보냅니다.
- **Menu:** 저장, 다시 읽기, 비행 컨트롤러 다시 시작, 가속도계 보정, VTX 표와 보드 정보 내려받기
- 위에 **No link**가 나오면 기체의 텔레메트리가 들어오지 않는 것입니다.

| 페이지 | 바꾸는 것 |
|---|---|
| VTX Settings | 밴드, 채널, 출력 |
| Profiles, PIDs 1, PIDs 2, Advanced PIDs, Simplified Tuning | 프로필과 PID 튜닝 |
| Rates | 레이트 |
| Filters 1, Filters 2 | 필터 |
| System / Motor, Battery, Receiver, Failsafe | 기체 기본 설정 |
| GPS Rescue, GPS PIDs | GPS Rescue |
| Trim Accelerometer, OSD Elements | 가속도계 트림, OSD 위치 |

나오는 페이지는 Betaflight 버전과 기체의 기능에 따라 다릅니다. Apps 탭에 함께 보이는 *Betaflight CMS*는 고치지 않은 원본입니다.

## 공식 판과 다른 점

| | 공식 1.8.0 | KHARMA 판 |
|---|---|---|
| TX16S MK3 (800x480) | **열리지 않음**(`800x480 not supported`) | 열림 |
| GX15, GX15 Max (480x320) | 열림 | 열림 |
| TX16S MK2, MK1 (480x272) | 열림 | 열림 |
| 조작 | 버튼 | 버튼과 터치 |
| 텔레메트리 모듈이 꺼져 있을 때 | 말없이 닫힘 | 안내 문구 |
| 기체와의 통신(MSP)과 페이지 구성 | | 같은 코드 |

| GX15 (480x320) | TX16S MK2, MK1 (480x272) |
|---|---|
| ![첫 화면, 480x320](images/betaflight/menu-480x320.png) | ![첫 화면, 480x272](images/betaflight/menu-480x272.png) |
| ![PIDs 1, 480x320](images/betaflight/pids-480x320.png) | ![PIDs 1, 480x272](images/betaflight/pids-480x272.png) |

## 확인 상태

- **시뮬레이터에서 가짜 응답으로 확인:** 세 화면 크기, 페이지 17개, 터치, PID를 저장하면 바꾼 값만 달라져 나가는 것
- **확인하지 못함:** 실제 조종기와 기체, 실제 통신, VTX 표와 보드 정보 내려받기

TX16S MK2, MK1, GX15에서 문제가 있으면 [공식 판](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0)을 쓰세요.

## 출처와 라이선스

- 원본: [betaflight/betaflight-tx-lua-scripts 1.8.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0), **[GPL-3.0](licenses/GPL-3.0.txt)**. KHARMA 판도 같은 라이선스이고 어떤 보증도 하지 않습니다.
- **Betaflight의 공식 배포가 아닙니다.** 문제를 Betaflight에 신고하지 마세요.
- 새 파일: `SCRIPTS/BF/ui_kharma.lua`, `SCRIPTS/BF/TEMPLATES/800x480.lua`. 고친 파일: `SCRIPTS/BF`의 `ui.lua`, `radios.lua`,
  `COMPILE/scripts.lua`와 `SCRIPTS/TOOLS/bf.lua`.
- 고친 내용 전체는 1.8.0용 패치 하나입니다: [`kharma.patch`](../../web/radio-update/parts/betaflight/kharma.patch). 라이선스와 출처는 SD카드의 `SCRIPTS/BF/LICENSE.txt`,
  `SCRIPTS/BF/SOURCE.txt`에도 들어갑니다.
