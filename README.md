# SpriteAtelier

> 🗄️ **레거시 백업 (2026-07-30 스냅샷)** — 본 리포지토리는 더 이상 적극적으로 개발되지 않는 레거시 Visual C++ 프로젝트의 보존용 백업입니다. 기능 추가 계획은 없으며, 기록 보강·문서화 수준만 유지합니다.

**MFC + DirectX 7 기반 2D 스프라이트 에디터** + **WIPI(한국 휴대 게임 플랫폼)용 C 런타임 샘플 게임**

---

## 📚 부속 문서

- [`docs/blend-modes.md`](docs/blend-modes.md) — `Package/CDraw2D.cpp` 23종 블렌드 모드 치트시트 (한글, 현 상태 충실 기록)

---

## 📋 개요

SpriteAtelier은 Windows에서 동작하는 2D 스프라이트(프레임 단위 비트맵) 편집 도구입니다. 이미지를 직접 그리고 변형한 뒤, 프레임과 스프라이트 시퀀스로 묶어 모바일 게임 플랫폼인 **WIPI**(Wireless Internet Platform for Interoperability, 한국 이동통신 3종-SKT/KTF/LGT 합동 규격)에서 실행 가능한 포맷(`*.sab`, ImageList)으로 내보낼 수 있습니다.

본 리포지토리는 두 가지 산출물을 묶어 관리합니다.

| 영역 | 위치 | 설명 |
|------|------|------|
| 윈도우 에디터 (MFC) | `SpriteAtelier.sln` 루트 | Visual C++ 6 / 2005 시대 MFC 프로젝트 |
| 2D 그래픽 엔진 | `Package/` | `CDirectDraw`, `CDraw2D`, `CFImage`, `CUtil` |
| WIPI 게임 런타임 샘플 | `spritetest/` | SKT/KTF/LGT 3종 WIPI 헤더 분기 + DSP/네트워크 모듈 |

---

## 🗂 디렉토리 구조

```
spriteatelier/
├── SpriteAtelier.sln              # 솔루션 파일 (Visual C++ 6 / 2005)
├── SpriteAtelier.vcproj           # VC++ 프로젝트
├── SpriteAtelier.cpp / .h         # MFC 앱 진입점
├── SpriteAtelierDoc.*             # 문서 (스프라이트 시퀀스)
├── SpriteAtelierView.*            # 메인 뷰 (배경 캔버스)
├── MainFrm.*                      # 4분할 메인 프레임 (스플리터)
│
├── ImageFormView.*                # [좌상] 이미지 목록
├── FrameFormView.*                # [좌중] 프레임 목록
├── SpriteFormView.*               # [좌하] 스프라이트(노드) 편집
├── ImgDrawView.*                  # [우상] DirectX 렌더 캔버스
├── InfoFormView.*                 # [우하] 속성/정보 패널
│
├── DLG_Image.*                    # 이미지 등록 다이얼로그
├── DLG_Frame.*                    # 프레임 다이얼로그
├── DLG_Rect.*                     # RECT 노드 다이얼로그
├── DLG_InputStr.*                 # 이름 입력 다이얼로그
├── DLG_DX_Size.*                  # 출력(스프라이트) 크기 다이얼로그
│
├── FreeImage.dll                  # 외부 이미지 디코더 (BMP 외 포맷)
├── Resource.h, *.rc               # MFC 리소스
│
├── Package/                       # ✨ 2D 엔진 라이브러리
│   ├── CDirectDraw.*              # DirectX 7 surface 관리
│   ├── CDraw2D.*                  # 2D 그리기·이펙트 (블렌드/회전/모자이크 등)
│   ├── CFImage.*                  # 32-bit ARGB 비트맵 객체
│   └── CUtil.*                    # 유틸리티 (SaveData, 키 입력 등)
│
├── res/                           # 아이콘, 툴바 비트맵
└── spritetest/                    # 🎮 WIPI 게임 샘플
    ├── Sprite.h / .c              # 스프라이트 시퀀스 런타임
    ├── draw.h / .c                # MC_GrpImage 그리기 헬퍼 (≈157 KB)
    ├── util.h / .c                # 유틸
    ├── sound.h / .c               # 사운드
    ├── global.h                   # 3종 캐리어 분기 (SKT/KTF/LGT)
    ├── AppSet.h                   # 플랫폼 컴파일 스위치
    ├── DSPModul.*  GXGNet.*       # SKT DSP / GXG 네트워크 모듈
    ├── NetModul.*                 # 네트워크 추상화
    ├── m.bat / mgcc.bat           # 빌드 스크립트 (MSVC / GCC)
    │
    ├── macro/                     # 📦 WIPI 매크로 + 빌드 환경
    │   ├── CletModule.c           # 클렛 (WIPI 게임 모듈) 진입
    │   ├── DSPModul.c / GXGNet.* # 통신 모듈
    │   ├── MC_Game.dsp/.dsw      # WIPI 빌드 워크스페이스
    │   ├── WIPIModule.mak        # WIPI Makefile
    │   ├── m.bat                 # Visual C 빌드
    │   ├── mgcc.bat              # GCC 크로스 컴파일
    │   ├── config.min            # 빌드 설정
    │   └── draw.c/.h             # (전용 사본 또는 디버그 빌드)
    │
    └── resource/                  # 🖼 리소스 시퀀스 + 메이커
        ├── 0.png ~ 27.png        # 28장 프레임 시퀀스 (회전 애니메이션)
        ├── ColorKey.png          # 컬러키 샘플
        ├── test.sab              # SAB(스프라이트 아카이브) 샘플
        ├── work.spr              # SPR 프로젝트 샘플
        ├── MC_Game.xrf           # XRF 리소스 스크립트
        ├── XRFMaker.cfg / .exe   # XRF 빌더
        └── MC_Game_start.bas     # WIPI 베이스 앱
```

---

## 🧩 핵심 컴포넌트

### 1. MFC 에디터 — `SpriteAtelier`

`MainFrm` 안에서 4분할 스플리터(`CSplitterWnd`) + DirectX 오프스크린 캔버스로 동작합니다.

| 영역 | 역할 |
|------|------|
| `ImageFormView` | 비트맵 이미지를 등록하고 관리 |
| `FrameFormView` | 등록된 이미지로 프레임을 정의 (지속시간, 루프) |
| `SpriteFormView` | 프레임들을 묶어 **스프라이트 시퀀스**를 만들고, 각 노드(이미지/RECT)에 대해 위치·알파·회전·블렌드 등 **이펙트 속성**을 설정 |
| `ImgDrawView` | `Package/CDraw2D`로 모든 노드를 합성하여 **DirectX 오프스크린에 렌더링**, 색상키/가이드 라인/줌/플레이 지원 |
| `InfoFormView` | 선택 노드의 속성 표시 |

#### `SpriteFormView::SpriteListNode` 속성

에디터가 관리하는 노드 한 개의 구조:

- **위치/크기**: `x, y, cx, cy, cw, ch`
- **변형**: `zw, zh (zoom)`, `rot`, `crot`, `FlipType`, `Refraction`
- **이펙트 서브타입** (`Type=Image`): `DIT_DEFAULT` · `DIT_CLIP` · `DIT_ZOOM` · `DIT_FLIP` · `DIT_ROT` · `DIT_CROT` · `DIT_REFRACTION` · `DIT_BLEND` · `DIT_RASTER` · `DIT_GRAY` · `DIT_ONECOLOR` · `DIT_MOSAIC` · `DIT_BRIGHTNESS` · `DIT_DITHERING` · `DIT_INVERT` · `DIT_BLUR`
- **이펙트 서브타입** (`Type=Rect`): `DRT_DRAW` · `DRT_FILL` · `DRT_FILL_ALPHA` · `DRT_INVERT` · `DRT_BLUR` · `DRT_GRADIENT`
- **색상**: `OR/OG/OB (one-color)`, `ER/EG/EB (edge/gradient)`, `GF (gradient flag)`

> **알림**: 본 프로젝트는 **`Package/` 의 `CDraw2D`에 정의된 이펙트**가 실제 기준입니다. `ImgDrawView.h`, `MainFrm.h`의 enum 순서가 서로 일치하지 않으니 새 이펙트를 추가할 때 `CDraw2D::DrawImage/DrawRect`의 분기와 세 곳 모두 동기화해야 합니다.

### 2. 2D 엔진 — `Package/`

| 파일 | 책임 |
|------|------|
| `CDirectDraw` | `LPDIRECTDRAW7` 프라이머리/백/오프스크린 surface 생성·관리 |
| `CDraw2D` | 회전(8방향 `DD_TRAN_*`), 미러, 클립, 줌, **20종 블렌드 모드**(`BLAND_COLORDODGE`~`BLAND_PHOENIX`), ROP 9종, 알파, 모자이크, 디더링 등 |
| `CFImage` | 32-bit ARGB 비트맵 컨테이너 (FreeImage DLL로 BMP 외 포맷 디코딩) |
| `CUtil` | 키 입력, 진동, SaveData 등 |

### 3. 출력 포맷

`SpriteAtelierDoc::OnExportSab`로 **`*.sab` (Sprite Atelier Binary)** 내보내기, `OnExportImglist`로 **ImageList** 출력 둘 다 지원합니다. `spritetest/resource/test.sab`가 샘플입니다.

### 4. WIPI 게임 샘플 — `spritest/`

에디터가 만든 스프라이트 시퀀스를 **휴대폰에서 실제로 재생**하기 위한 C 런타임.

- `Sprite.h / .c` — `LoadSpr` (외부 시퀀스 인덱스 로드), `DarwSpr`, `PlaySpr`, `StopSpr`
- `global.h` — `SKT_APP / KTF_APP / LGT_APP` 매크로로 캐리어별 헤더·네트워크 모듈 분기
- `macro/CletModule.c` — WIPI 클렛 진입점 (`MC_Game` DEF export)
- `macro/m.bat` (MSVC), `macro/mgcc.bat` (GCC 크로스 컴파일), `macro/WIPIModule.mak`
- `macro/MC_Game.dsp/.dsw` — Visual Studio 6 워크스페이스

`resource/`의 `0.png ~ 27.png`는 28프레임 회전 애니메이션 시퀀스 + `ColorKey.png`로, `XRFMaker.exe`로 `MC_Game.xrf` 리소스 묶음을 빌드합니다.

---

## 🔨 빌드

### 에디터 (MFC + DirectX 7)

| 항목 | 요구 사항 |
|------|----------|
| OS | Windows XP 이후 (한글판 권장 — 한글로케일 리소스 사용) |
| IDE | Visual C++ 6.0 또는 Visual Studio 2005 (`MYCOM-Acros.user`, `SIGCO-Administrator.user` user 파일 존재) |
| SDK | DirectX 7 SDK (`ddraw.h`, `LPDIRECTDRAW7`) |
| 런타임 | `FreeImage.dll` (실행 폴더에 동봉) |

빌드 절차:
1. `SpriteAtelier.sln`을 Visual C++ 6 / 2005에서 열기
2. `Win32 Release` 또는 `Win32 Debug` 구성으로 빌드
3. 출력 폴더에 `FreeImage.dll` 배치
4. 실행 시 화면이 하얗게만 나오면 `d3dref.dll` / 그래픽 드라이버가 DX7을 지원하는지 확인

### WIPI 게임 샘플 (`spritest/`)

```bat
:: Visual C 빌드
cd spritetest\macro
m.bat

:: GCC 크로스 컴파일 (WIPI 타겟)
mgcc.bat
```

생성물: `MC_Game.xrf` + 클렛 바이너리 (`.def`의 `MC_Game_*` 익스포트)

---

## 🧪 리소스 시퀀스 예제 (`spritest/resource/`)

`0.png` ~ `27.png` 28장은 동일 객체의 회전 시퀀스 + `ColorKey.png`로 구성됩니다. 에디터에서 `test.sab`를 열어 같은 결과를 재현할 수 있습니다.

| 시퀀스 | 의미 |
|--------|------|
| `ColorKey.png` | 투명 키 처리용 기준 |
| `0 ~ 5.png` | 회전 첫 사이클 (각도 6스텝) |
| `6 ~ 27.png` | 회전 후반 사이클 |

> `XRFMaker.exe`로 XRF를 다시 묶을 때 `XRFMaker.cfg`의 경로가 현재 PC와 일치하는지 확인하세요.

---

## ⚠️ 알려진 함정 / 노트

1. **인코딩** — 기존 `ReadMe.txt`는 euc-kr로 작성돼 Visual Studio 외부에서 한글이 깨집니다. 이 `README.md`는 UTF-8입니다.
2. **enum 중복 정의** — `MainFrm.h`, `ImgDrawView.h`, `Sprite.h`에 같은 `DIT_*/DRT_*` enum이 3번 등장합니다 (동기화 필요).
3. **DirectX 7 종속** — `LPDIRECTDRAW7`, `DDSURFACEDESC2` 같은 구버전 API를 사용합니다. Windows 10 이후 호환성 모드로 실행하세요.
4. **FreeImage DLL** — `CDraw2D::CFImage`가 BMP 외 포맷을 읽을 때 사용. 실행 폴더 PATH에 같이 배포해야 합니다.
5. **WIPI 빌드 툴체인** — 2000년대 초 SKT/KTF/LGT WIPI SDK가 별도로 필요합니다. 본 리포에는 소스만 포함되어 있습니다.
6. **사용자 (.user) 파일** — `SpriteAtelier.vcproj.MYCOM.Acros.user`, `.SIGCO.Administrator.user` 두 명이 협업했던 흔적입니다. 신규 사용자 환경에서 무시하거나 본인 이름으로 변경하세요.

---

## 📜 라이선스 / 만든이

소스 헤더와 `ReadMe.txt`의 한글 주석으로 미루어 사내(혹은 동인) 프로젝트로 보입니다. 라이선스 명시 파일은 없으므로 외부 배포 전 원작자 확인이 필요합니다.
