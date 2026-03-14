# DiscordTK8 — 철권 8 Discord Rich Presence ASI 플러그인

## 프로젝트 개요

철권 8 실행 중 Discord Rich Presence(현재 게임 상태)를 표시하는 x64 DLL 프로젝트.
빌드 결과물을 `.asi`로 이름 변경 후 Ultimate ASI Loader로 게임에 인젝션한다.

- 게임 프로세스: `Polaris-Win64-Shipping.exe` (UE5 기반)
- 빌드 대상: **Release | x64** (32비트 빌드 불필요)
- 인젝션 방식: Ultimate ASI Loader (`dinput8.dll` 프록시)

---

## 파일 구조

```
DiscordTK8/
├── GameData.h          — EGameModeType enum (SDK 덤프 추출), 캐릭터/스테이지 테이블
├── Memory.h            — ReadMemory<T>, ResolvePointerChain, AOBScan (헤더 온리)
├── GameState.h         — GameState 구조체 선언
├── GameState.cpp       — UE5 포인터 체인으로 메모리 읽기 + 디버그 로그
├── DiscordManager.h    — Discord RPC 매니저 선언
├── DiscordManager.cpp  — Discord RPC 초기화/상태 업데이트/종료
├── dllmain.cpp         — DLL 진입점, 워커 스레드 생성
└── third_party/
    └── discord-rpc/
        ├── include/discord_rpc.h
        └── lib/x64/
            ├── discord-rpc.lib
            └── discord-rpc.dll     ← 게임 폴더에도 복사 필요
```

---

## 메모리 구조 (포인터 체인)

`GameState.cpp` 상단 `constexpr`로 관리:

```
Polaris-Win64-Shipping.exe + GWORLD_OFFSET     → UWorld*
UWorld*                    + GAMEMODE_OFFSET   → APolarisBaseGameMode*
APolarisBaseGameMode*      + 0x03B0            → EGameModeType (uint8_t)
```

| 상수 | 현재 값 | 비고 |
|------|---------|------|
| `GWORLD_OFFSET` | `0x09B3EF70` | CE로 확인된 값. 게임 업데이트 시 바뀔 수 있음 |
| `GAMEMODE_OFFSET` | `0x150` | UWorld → APolarisBaseGameMode*. 업데이트 시 확인 필요 |
| `GAMEMODE_TYPE_OFFSET` | `0x03B0` | SDK 덤프에서 추출한 값 |

> **게임 업데이트 후 작동 안 할 경우** `GWORLD_OFFSET`부터 다시 확인할 것.
> 확인 방법: CE에서 `Polaris-Win64-Shipping.exe` 모듈 범위 포인터 스캔.

---

## EGameModeType (SDK 덤프 추출 실제 enum)

`GameData.h`에 정의. 각 값의 실제 의미는 테스트로 검증 중.

| 값 | 이름 | 확인된 의미 |
|----|------|------------|
| 0  | E_Type_Base | 미확인 |
| 1  | E_Type_Battle | 대전 중 |
| 2  | E_Type_CharacterSelect | 캐릭터 선택 |
| 3  | E_Type_CharacterCustomize | 캐릭터 커스터마이즈 |
| 4  | E_Type_TAM | 미확인 (Training All Moves 추정) |
| 5  | E_Type_LobbyIGS | 파이트 라운지 |
| 6  | E_Type_AvatarCustomize | 아바타 커스터마이즈 |
| 7  | E_Type_MainMenu | 메인 메뉴 |
| 8  | E_Type_MainMenu_noUI | 미확인 (메인 메뉴 변형 추정) |
| 9  | E_Type_PlayerMatchCreate | 플레이어 매치 생성 |
| 10 | E_Type_PlayerProfile | 미확인 |
| 11 | E_Type_PlayerMatchSearch | 매치 탐색 중 |
| 12 | E_Type_TestMode | 연습 모드 |
| 13 | E_Type_EffectCapture | 미확인 |

---

## Discord 앱 설정

- **App ID**: `DiscordManager.h`의 `APP_ID` 상수
- **Large Image**: Discord 앱 Assets에 키 `tekken8`으로 이미지 업로드 필요
- **Small Image**: 캐릭터별 이미지 — `DiscordManager.cpp` `E_Type_Battle` 케이스에 TODO 주석으로 준비됨

---

## 현재 구현 상태

### 완료
- [x] UE5 GWorld 포인터 체인으로 `EGameModeType` 읽기
- [x] Discord RPC 연결 및 상태 업데이트 (2초 주기)
- [x] 배틀 진입 시 경과 시간 타이머 표시
- [x] 상태 변경 시에만 RPC 업데이트 (불필요한 호출 방지)
- [x] 포인터 체인 전 단계 null 체크 (게임 크래시 방지)

### 미완료 (TODO)
- [ ] `EGameModeType` 각 값의 실제 의미 검증 완료
  - 현재 `GetGameModeString()`이 enum 이름 그대로 반환 중 (테스트 모드)
  - 검증 완료 후 친화적인 문자열로 교체 (`GameData.h`)
- [ ] P1/P2 캐릭터 ID 포인터 체인 (`GameState.cpp: ReadCharacterId`)
- [ ] 스테이지 ID 포인터 체인 (`GameState.cpp: ReadStageId`)
- [ ] Discord 앱 Assets에 캐릭터별 이미지 업로드 및 연결
- [ ] 디버그 로그 비활성화 (`GameState.cpp: #define DEBUG_LOG 0`)

---

## 게임 폴더 배포 방법

```
Tekken8/Binaries/Win64/
├── dinput8.dll          ← Ultimate ASI Loader
├── DiscordTK8.asi       ← 빌드된 DiscordTK8.dll을 이름 변경
└── discord-rpc.dll      ← third_party/discord-rpc/lib/x64/ 에서 복사
```

---

## 디버그 로그

`GameState.cpp` 상단 `#define DEBUG_LOG 1` 상태일 때,
게임 실행 폴더에 `DiscordTK8_debug.log` 파일이 생성됨.

```
[1] base=...  worldPtr=...       ← GWORLD_OFFSET 결과
[2] worldPtr=...  gameModePtr=...  ← GAMEMODE_OFFSET 결과
[3] gameModePtr=...  raw=N        ← EGameModeType 최종 값
[FAIL] ...                        ← 체인 어느 단계에서 실패했는지 표시
```

포인터 체인 검증 후 배포 시에는 `DEBUG_LOG 0`으로 변경하고 빌드.
