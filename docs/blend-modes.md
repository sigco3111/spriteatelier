# 블렌드 모드 치트시트 (Blend Modes Cheatsheet)

> ⚠️ **레거시 백업 문서** — 이 프로젝트는 더 이상 적극적으로 개발되지 않습니다. 본 문서는 2026-07-30 시점 코드를 기준으로 작성된 **현 상태 충실 기록**이며, 추후 수정 계획이 없습니다.

`Package/CDraw2D.cpp`의 `switch (blendType)` 블록이 이펙트의 **유일한 진실 공급원(SSOT)** 입니다. 본 문서는 그 분기 한 곳에서 실제로 호출되는 23개 블렌드 모드를 그룹별 정리 + 모드별 한 줄 해설 + 코드 레퍼런스로 묶어 둔 것입니다.

---

## 1. 코드 위치 (Single Source of Truth)

| 항목 | 경로 |
|------|------|
| **enum 정의** | `Package/CDraw2D.h` (`BLAND_*` 상수, `enum { … }`) |
| **enum 재선언** ⚠️ | `MainFrm.h`, `ImgDrawView.h`, `spritest/Sprite.h` (3곳 동기화 필요) |
| **분기 (`switch`)** | `Package/CDraw2D.cpp` 라인 2487 부근, `case BLAND_*: … break;` |
| **알고리즘 함수** | 같은 파일 안 `ColorBlend_<Name>(RGB3 dest, RGB1 src, RGB2 dst_back)` |
| **UI 콤보박스 ID** | `IDC_COMBO_BLEND` (값 보존 = enum index) |

> **함정** — enum 인덱스(0~22)가 곧 SAB/ImageList 출력 정수값입니다. 가운데 모드를 끼워 넣으면 저장된 모든 프로젝트의 blendType 필드가 한꺼번에 어긋나므로 **반드시 끝에 추가**하세요.

---

## 2. 빠른 참조 표

| # | 상수 | 그룹 | 알고리즘 함수 | 한 줄 해설 |
|---|------|------|---------------|------------|
| 0 | `BLAND_COLORDODGE` | 밝게 (Dodge) | `ColorBlend_ColorDodge` | dst를 src로 밝게 누적, 검정 무반응 |
| 1 | `BLAND_LIGHTEN` | 비교 (Comparative) | `ColorBlend_Lighten` | 채널별 max(a, b) |
| 2 | `BLAND_SCREEN` | 밝게 (Dodge) | `ColorBlend_Screen` | 1 − (1−a)(1−b), 밝게 누적 |
| 3 | `BLAND_DIFFERENCE` | 비교 (Comparative) | `ColorBlend_Difference` | \|a − b\|, 차이 강조 |
| 4 | `BLAND_DARKEN` | 비교 (Comparative) | `ColorBlend_Darken` | 채널별 min(a, b) |
| 5 | `BLAND_MULTIPLY` | 곱셈 (Multiply) | `ColorBlend_Multiply` | a × b / 255, 어둡게 |
| 6 | `BLAND_ADDBLEND` | 합산 (Additive) | `ColorBlend_Add` | a + b, 클램프 |
| 7 | `BLAND_SUBTRACT` | 합산 (Additive) | `ColorBlend_Subtract` | a − b, 클램프 |
| 8 | `BLAND_NEGATION` | 비교 (Comparative) | `ColorBlend_Negation` | 255 − \|255 − a − b\| |
| 9 | `BLAND_EXCLUSION` | 비교 (Comparative) | `ColorBlend_Exclusion` | a + b − 2·a·b/255 |
| 10 | `BLAND_OVERLAY` | 조건부 (Overlay) | `ColorBlend_Overlay` | Multiply / Screen의 dst < 0.5 분기 |
| 11 | `BLAND_SOFTLIGHT` | 조건부 (Soft Light) | `ColorBlend_SoftLight` | Pegtop 공식 |
| 12 | `BLAND_HARDLIGHT` | 조건부 (Hard Light) | `ColorBlend_HardLight` | src < 0.5 분기 Multiply/Screen |
| 13 | `BLAND_COLORBURN` | 어둡게 (Burn) | `ColorBlend_ColorBurn` | 1 − (1−a)/b |
| 14 | `BLAND_LINEARDODGE` | 어둡게/밝게 (HSL) | `ColorBlend_LinearDodge` | Add와 동등 (Photoshop 공식명) |
| 15 | `BLAND_LINEARBURN` | 어둡게 (Burn) | `ColorBlend_LinearBurn` | a + b − 255 (Add와 짝) |
| 16 | `BLAND_LINEARLIGHT` | 조건부 (HSL) | `ColorBlend_LinearLight` | Dodge/Burn을 Linear로 합성 |
| 17 | `BLAND_VIVIDLIGHT` | 조건부 (HSL) | `ColorBlend_VividLight` | ColorDodge/ColorBurn을 LinearLight로 합성 |
| 18 | `BLAND_PINLIGHT` | 조건부 (HSL) | `ColorBlend_PinLight` | src < 0.5 → Darken, 그 외 → Lighten |
| 19 | `BLAND_HARDMIX` | 조건부 (HSL) | `ColorBlend_HardMix` | a + b ≥ 255 → 255 : 0 |
| 20 | `BLAND_REFLECT` | 어둡게 (Burn) | `ColorBlend_Reflect` | 1 − (1−a)² / b |
| 21 | `BLAND_GLOW` | 어둡게 (Burn) | `ColorBlend_Glow` | Reflect를 dst/src 뒤집어 |
| 22 | `BLAND_PHOENIX` | 비교 (Comparative) | `ColorBlend_Phoenix` | min(a, b) − max(a, b) + 255 |

> "Photoshop 공식명"은 Adobe 사양 기준이며, 본 프로젝트의 알고리즘이 모든 픽셀 정확히 일치한다는 검증은 없습니다. 시각적 비교용으로만 참고하세요.

---

## 3. 그룹별 설명

### 밝게 누적 (Dodge, #0 / #2)
밝기를 더합니다. 곱셈군보다 시각적으로 "빛이 새는" 느낌.
- **`COLORDODGE`** — dst의 어두운 영역에 src를 강하게 비춤 (반대: COLORBURN)
- **`SCREEN`** — 두 레이어 모두 밝아짐, 자연스러운 합광 (Photoshop 기본)

### 어둡게 누적 (Burn, #13 / #15 / #20 / #21)
밝기를 깎습니다. 글로우/하이라이트 효과.
- **`COLORBURN`** — src가 밝을수록 dst를 강하게 어둡게
- **`LINEARBURN`** — 선형 감산
- **`REFLECT` / `GLOW`** — 반사광/발광체 효과. GLOW는 REFLECT를 뒤집은 것

### 곱셈군 (Multiply, #5)
기본 어둡게 합성. 흰색(255)은 그대로, 검정(0)은 검정 유지.
- **`MULTIPLY`** — 색 농도 누적, 그림자 합성에 최적

### 합산군 (Additive, #6 / #7)
산술 연산 단순 합/차. 광선·발광체 효과에 자주 사용.
- **`ADDBLEND`** / **`SUBTRACT`** — 클램프된 가감산

### 비교군 (Comparative, #1 / #3 / #4 / #8 / #9 / #22)
한 채널씩 max/min/차이 계산.
- **`LIGHTEN` / `DARKEN`** — 채널별 max/min
- **`DIFFERENCE`** — 차이 강조 (네거티브 반전 효과에 활용)
- **`NEGATION`** — Photoshop Negation 색상 효과와 동등
- **`EXCLUSION`** — 부드러운 차이 (Contrast 낮음)
- **`PHOENIX`** — 한국어 휴대 게임 시각효과로 자주 쓰던 비공식 명칭

### 조건부군 (Overlay / Soft·Hard Light, #10 / #11 / #12)
기준 채널의 0.5를 중심으로 가지를 침.
- **`OVERLAY`** — dst < 0.5 → Multiply, 그 외 → Screen (Photoshop 4.x+ 표준)
- **`SOFTLIGHT`** — 부드러운 버전 (Pegtop)
- **`HARDLIGHT`** — 더 강한 콘트라스트 (src가 기준)

### HSL 파생군 (Linear/Vivid/Pin/Hard Mix, #14 ~ #19)
HSL 공간의 Lighten/Darken을 RGB에서 에뮬레이션한 계열.

| 모드 | Light/Dark 분기 기준 |
|------|---------------------|
| `LINEARDODGE` | 항상 + (Add와 동일) |
| `LINEARBURN` | 항상 − |
| `LINEARLIGHT` | src < 0.5 → Add; ≥ 0.5 → Subtract |
| `VIVIDLIGHT` | src < 0.5 → ColorDodge; ≥ 0.5 → ColorBurn |
| `PINLIGHT` | src < 0.5 → Darken; ≥ 0.5 → Lighten |
| `HARDMIX` | a+b < 255 → 0; ≥ 255 → 255 (2진 클램프) |

---

## 4. 알고리즘 함수 인덱스

각 `BLAND_*` 상수는 `RGB3 = ColorBlend_<Name>(RGB3, RGB1, RGB2);` 한 줄로 매핑됩니다. 함수 본체는 `CDraw2D.cpp` 안에서 이름순으로 묶여 있어 검색으로 찾기 쉽습니다.

```cpp
// 실측 코드 인용 (Package/CDraw2D.cpp, line 2488~)
case BLAND_COLORDODGE:  ColorBlend_ColorDodge (RGB3, RGB1, RGB2); break;
case BLAND_LIGHTEN:     ColorBlend_Lighten    (RGB3, RGB1, RGB2); break;
case BLAND_SCREEN:      ColorBlend_Screen     (RGB3, RGB1, RGB2); break;
// ...
```

함수 시그니처 약속:
- `RGB1` = src 색 (스프라이트 노드 픽셀)
- `RGB2` = dst 색 (기존 백그라운드)
- `RGB3` = dest (덮어쓰기 출력)

---

## 5. 추천 사용처 (현 상태 기준)

> 신규 기획 시 참고용. 현 코드엔 가이드가 박혀 있지 않으므로 본 메모에 한해 정리.

| 의도 | 권장 모드 |
|------|----------|
| 발광체 (불, 마법, 네온) | `ADDBLEND` / `COLORDODGE` |
| 그림자 누적 | `MULTIPLY` / `COLORBURN` |
| 유리/물 반사광 | `SCREEN` / `SOFTLIGHT` |
| 8-bit 풍 픽셀 게임 톤 | `HARDMIX` |
| 네거티브/하프톤 | `DIFFERENCE` / `NEGATION` |
| 양각/음각 UI 버튼 | `OVERLAY` / `HARDLIGHT` |

---

## 6. 변경 시 주의

1. **`enum` 추가 위치** — 반드시 `#23` 다음(끝)에 추가. 기존 사용자 프로젝트 호환성.
2. **3곳 동기화** — `MainFrm.h`, `ImgDrawView.h`, `spritest/Sprite.h`의 enum 사본 갱신. 누락 시 빌드 단계에서 enum 누락 경고가 뜨지 않지만 런타임 분기 누락이 발생.
3. **함수 본체 추가** — `ColorBlend_NewMode(RGB3, RGB1, RGB2)` 형태로 다른 함수들과 동일 시그니처 유지.
4. **콤보박스 갱신** — `IDC_COMBO_BLEND` 의 항목 문자열 목록도 같이 늘려야 UI에 표시됨.
5. **SAB 출력 정수값** — `.sab` 안에 blendType이 인덱스로 직렬화됨. 문서화하지 않으면 다음 백업 시 또 미스터리가 됨.
