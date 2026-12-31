# EdgeTX 공식 음성

- 출처: https://github.com/EdgeTX/edgetx-sdcard-sounds/releases/tag/v2.12.3 (2026-08-31 배포, 2026-12-30 받음)
- 라이선스: 저장소 전체 GPL-2.0(같은 폴더의 LICENSE.txt)
- 음성 파일은 바꾸지 않았습니다. **폴더 이름만 바꿨습니다.** 공식 묶음은 영어 8개가 모두 `en` 폴더라 함께 넣을 수 없고,
  KHARMA 펌웨어는 `언어-이름` 폴더를 음성 목록에 보여 줍니다.
- 음성은 Microsoft Azure, ElevenLabs, Google Cloud 등의 음성 합성으로 만든 것이며 제공사 조건이 따로 있을 수 있습니다.
- 폴더 이름을 바꿨으므로 KHARMA 펌웨어 전용입니다. 다른 EdgeTX 펌웨어에서는 고를 수 없습니다.

## 음성별 출처 (2026-12-30 확인)

### english-joshua-bardwell
- 목소리: Joshua Bardwell 본인의 녹음입니다. 합성 음성이 아닙니다. 원본 녹음은 FPV Know-It-All Patreon Discord에 공개됐다고 아래 저장소에 적혀 있습니다.
- 편집: Scincidae(TheBlueGreen), 파일 이름 정리 IDV. https://github.com/TheBlueGreen/Joshua-Bardwell-OpenTX-EdgeTX-Voicepack (1.0.0, 2021-11-17)
- EdgeTX에 넣은 기록: https://github.com/EdgeTX/edgetx-sdcard-sounds/pull/148 . GitHub 계정 `joshuabardwell`이 2022-12-31에 EdgeTX Buddy에 넣어 달라고 요청했습니다: https://github.com/TheBlueGreen/Joshua-Bardwell-OpenTX-EdgeTX-Voicepack/issues/8
- 이용 조건: EdgeTX 저장소는 GPL-2.0, 편집한 저장소에는 라이선스 표시가 없음. 본인이 정한 재배포 조건은 **확인 못 함**

### english-glados
- 목소리: Valve의 게임 Portal에 나오는 GLaDOS를 흉내 낸 합성 음성입니다. 게임 음성 파일이 아닙니다.
- 만든 곳: https://glados.c-net.org/ (Etienne Perot의 https://github.com/EtiennePerot/gladosvoicegen 을 바탕으로 함)
- EdgeTX에 넣은 기록: https://github.com/EdgeTX/edgetx-sdcard-sounds/pull/126 (ruffleFPV, 2024-10-30)
- 이용 조건 1, WTFPL: 만든 사이트에 "The generated voice samples are licensed under the WTFPL."이라고 적혀 있습니다(2026-12-30 확인). 사용, 수정, 배포에 조건이 없습니다. 전문은 같은 폴더의 `WTFPL.txt`(버전 2, https://www.wtfpl.net/txt/copying/ 에서 받음). 만든 사이트가 연결한 전문은 404이고 보관본도 열지 못해, 그 사이트가 같은 버전을 뜻했는지는 **확인 못 함**
- 이용 조건 2, GPL-2.0: EdgeTX 저장소의 배포 조건입니다. 전문은 `LICENSE.txt`. 바꾼 점: 2026-12-30 폴더 이름을 `en`에서 `english-glados`로 바꿈(소리는 그대로). 만드는 데 쓴 스크립트와 문구: https://github.com/EdgeTX/edgetx-sdcard-sounds/tree/v2.12.3 (`voice-gen-glados.py`, `voices/en-GB.csv`)
- Valve의 공식 음성이 아니며 Valve와 관계없습니다. Valve의 허락 여부는 **확인 못 함**
- EdgeTX는 2026-09-04에 Fish Audio 방식으로 바꿨지만, 이 v2.12.3 파일은 그 전 것입니다.

### korean-edgetx
- Google Cloud Text-to-Speech(Wavenet-B), 제작·기여 [@siyeongjang](https://github.com/siyeongjang)

## 받은 파일

| 받은 파일 | 원래 폴더 | 바꾼 폴더 | SHA-256 |
|---|---|---|---|
| edgetx-sdcard-sounds-en_us-joshua-bardwell-2.12.3.zip | en | english-joshua-bardwell | 9831e862703693486b390a00afcdc9ec0469f4e0997ce11527f633f4deee3629 |
| edgetx-sdcard-sounds-en_gb-glados-2.12.3.zip | en | english-glados | 7264f498b9b189fcf008779c2f66e59e883dc156e4c10587d9764cd71cc67298 |
| edgetx-sdcard-sounds-ko-2.12.3.zip | ko | korean-edgetx | aabeeaf1c76f9d82285dfa73e1937c36e6718982b4f25a1e2b22aa773f50412d |
