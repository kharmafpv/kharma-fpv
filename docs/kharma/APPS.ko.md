# 앱: ExpressLRS와 Model Locator

[English](APPS.md) | **한국어** | [가이드 목차](GUIDE.ko.md)

왼쪽 위 로고 › **Radio Settings** › **Apps** 탭(네모 네 개 아이콘)에서 엽니다. Dark와 White 테마를 따라가며, SD카드 내용에 들어 있습니다.

- [ExpressLRS 설정](#expresslrs-설정)
- [Model Locator](#model-locator)
- Betaflight 설정: [따로 있는 안내](BETAFLIGHT.ko.md)

## ExpressLRS 설정

ELRS 설정 화면도 같은 디자인입니다. SD카드 묶음에 들어 있어 따로 받을 것이 없습니다.

![ELRS 설정 화면과 Model Locator](apps.png)

| 모듈의 ExpressLRS 버전 | 지원 |
|---|---|
| 3.0.0~4.1.0 | 지원 |
| 2.x 이하 | 지원하지 않음 |

- **내 버전 보기:** ELRS 설정 화면의 맨 아래에 `3.6.4`처럼 나옵니다.
- **문제가 있으면:** SD카드에서 `SCRIPTS/TOOLS/elrsV3.lua`를 지우고 [공식 스크립트](https://github.com/ExpressLRS/Lua/releases/latest)를 SD카드 맨 위에 풀어 쓰세요.
- **이 화면은 설정만 바꿉니다.** 조종 신호는 스크립트가 아니라 펌웨어가 보냅니다.
- **여는 곳:** 왼쪽 위 로고 › **Radio Settings** › **Apps** 탭(네모 네 개 아이콘) › **ExpressLRS**
- **값 바꾸기:** 줄을 누르고 `<` `>`로 고른 뒤 **Save**
- **Bind, WiFi 같은 명령:** 두 번 눌러야 실행됩니다.
- ELRS **모듈과 수신기의 펌웨어는 들어 있지 않고**, 설치해도 바뀌지 않습니다. 업데이트는 [ExpressLRS](https://www.expresslrs.org)에서 합니다.

화면을 만드는 도구는 [tools/elrs-theme](../../tools/elrs-theme/README.md)(영문)에 있습니다.

## Model Locator

신호 세기로 기체를 찾습니다. Model Locator by RSSI 1.12이고, 고친 파일은 [app.lua](../../tools/locator-theme/app.lua)입니다.

다른 Lua 도구의 화면은 바뀌지 않습니다.
