# Betaflight TX Lua 스크립트

- 출처: https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0 (커밋 c93054d0e1b9bb8530b6ab12e49edd01933c385b, 2026-12-31 받음)
- 라이선스: GPL-3.0(같은 폴더의 LICENSE.txt). 펌웨어(GPL-2.0)와 합쳐진 프로그램이 아니라 SD카드에 따로 놓이는 스크립트입니다.
- `v1.8.0/`: 배포 zip의 `obj` 그대로. 받은 zip의 SHA-256: 79406ddbfefe68971eaff2746c2e57c9347829bd406f8d43c313995a4c8370ac
- `v1.7.0/`, `v1.6.0/`: 배포 [1.7.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.7.0), [1.6.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.6.0) zip의 `obj` 그대로. SHA-256: 4af43682af0e4c428a27cea872e04cd4d3c1c0c87e8ec2c9a854c87fd40a7ca0, ce49d2df5e74dd216aeeda8e17b3e8bc85810fdea3b19e214fa7a6fb298b7eb5
- `kharma/`: KHARMA FPV가 2026년 12월에 고친 판(0.1.0). 공식 Betaflight 스크립트가 아닙니다. 고친 내용 전체는 `kharma.patch`에 있습니다.
  - 새 파일: `SCRIPTS/BF/ui_kharma.lua`(화면과 터치), `SCRIPTS/BF/TEMPLATES/800x480.lua`
  - 고친 파일: `SCRIPTS/BF/ui.lua`, `SCRIPTS/BF/radios.lua`, `SCRIPTS/BF/COMPILE/scripts.lua`, `SCRIPTS/TOOLS/bf.lua`
  - 기체와 주고받는 부분(MSP, PAGES)은 고치지 않았습니다.
- `SOUNDS/en`의 파일 4개는 en 음성 폴더에서만 쓰여 페이지가 SD카드에 넣지 않습니다.
- 새 판 따라가기: 새 배포 zip의 `obj`를 풀고 그 안에서 `patch -p1 < kharma.patch`. 어긋나면 `ui.lua`의 연결 부분만 손보면 됩니다.
