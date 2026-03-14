#include "pch.h"
#include "GameState.h"
#include "Memory.h"
#include <cstdio>

// ---------------------------------------------------------------------------
// 디버그 로그 (게임 폴더에 DiscordTK8_debug.log 생성)
// 릴리즈 배포 시 #define DEBUG_LOG 0 으로 끄기
// ---------------------------------------------------------------------------
#define DEBUG_LOG 1

static void DebugLog(const char* fmt, ...)
{
#if DEBUG_LOG
    static FILE* s_log = nullptr;
    if (!s_log)
        fopen_s(&s_log, "DiscordTK8_debug.log", "w");
    if (!s_log) return;

    va_list args;
    va_start(args, fmt);
    vfprintf(s_log, fmt, args);
    va_end(args);
    fputc('\n', s_log);
    fflush(s_log);
#endif
}

// ---------------------------------------------------------------------------
// 게임 모듈 이름
// 실제 UE5 프로세스는 Polaris-Win64-Shipping.exe 이지만
// 스팀 실행 환경에 따라 Tekken8.exe 일 수 있음 — 확인 후 수정
// ---------------------------------------------------------------------------
static constexpr const char* GAME_MODULE = "Polaris-Win64-Shipping.exe";

// ---------------------------------------------------------------------------
// UE5 포인터 체인 오프셋
//
// [체인 구조]
//   ModuleBase + GWORLD_OFFSET          -> UWorld*
//   UWorld*    + GAMEMODE_OFFSET        -> APolarisBaseGameMode*
//   GameMode*  + GAMEMODE_TYPE_OFFSET   -> EGameModeType (uint8_t)
//
// TODO: SDK 덤프 또는 CE/x64dbg로 실제 값 확인 후 채울 것
// ---------------------------------------------------------------------------
static constexpr uintptr_t GWORLD_OFFSET        = 0x09B3EF70;      // TODO
static constexpr uintptr_t GAMEMODE_OFFSET      = 0x150;    // UWorld::GameMode, UE5 일반값
static constexpr uintptr_t GAMEMODE_TYPE_OFFSET = 0x03B0;   // APolarisBaseGameMode::GameModeType

// ---------------------------------------------------------------------------
// 캐싱: 모듈 베이스는 매 틱마다 조회하지 않음
// ---------------------------------------------------------------------------
static uintptr_t s_moduleBase = 0;

static uintptr_t GetCachedModuleBase()
{
    if (s_moduleBase == 0)
        s_moduleBase = GetModuleBase(GAME_MODULE);
    return s_moduleBase;
}

// ---------------------------------------------------------------------------
// EGameModeType 읽기
//
// 안전 조건:
//   1. 모듈 베이스가 유효해야 함
//   2. GWorld 포인터가 null이 아니어야 함  (UE5가 World를 파괴/재생성함)
//   3. GameMode 포인터가 null이 아니어야 함
//   4. GWORLD_OFFSET이 0x0이면 (미설정) Unknown 반환
// ---------------------------------------------------------------------------
static EGameModeType ReadGameModeType()
{
    if (GWORLD_OFFSET == 0x0)
    {
        DebugLog("[FAIL] GWORLD_OFFSET not set");
        return EGameModeType::E_Type_MAX;
    }

    const uintptr_t base = GetCachedModuleBase();
    if (base == 0)
    {
        DebugLog("[FAIL] Module not found: %s", GAME_MODULE);
        return EGameModeType::E_Type_MAX;
    }

    // 1단계: UWorld*
    const uintptr_t worldAddr = base + GWORLD_OFFSET;
    const uintptr_t worldPtr  = ReadMemory<uintptr_t>(worldAddr);
    DebugLog("[1] base=0x%llX  +GWORLD(0x%llX) => addr=0x%llX  worldPtr=0x%llX",
        (unsigned long long)base,
        (unsigned long long)GWORLD_OFFSET,
        (unsigned long long)worldAddr,
        (unsigned long long)worldPtr);
    if (worldPtr == 0)
    {
        DebugLog("[FAIL] worldPtr is null");
        return EGameModeType::E_Type_MAX;
    }

    // 2단계: APolarisBaseGameMode*
    const uintptr_t gameModeAddr = worldPtr + GAMEMODE_OFFSET;
    const uintptr_t gameModePtr  = ReadMemory<uintptr_t>(gameModeAddr);
    DebugLog("[2] worldPtr=0x%llX  +GAMEMODE(0x%llX) => addr=0x%llX  gameModePtr=0x%llX",
        (unsigned long long)worldPtr,
        (unsigned long long)GAMEMODE_OFFSET,
        (unsigned long long)gameModeAddr,
        (unsigned long long)gameModePtr);
    if (gameModePtr == 0)
    {
        DebugLog("[FAIL] gameModePtr is null");
        return EGameModeType::E_Type_MAX;
    }

    // 3단계: EGameModeType (uint8_t)
    const uintptr_t typeAddr = gameModePtr + GAMEMODE_TYPE_OFFSET;
    const uint8_t   raw      = ReadMemory<uint8_t>(typeAddr);
    DebugLog("[3] gameModePtr=0x%llX  +TYPE(0x%llX) => addr=0x%llX  raw=%u",
        (unsigned long long)gameModePtr,
        (unsigned long long)GAMEMODE_TYPE_OFFSET,
        (unsigned long long)typeAddr,
        (unsigned int)raw);

    if (raw >= static_cast<uint8_t>(EGameModeType::E_Type_MAX))
    {
        DebugLog("[FAIL] raw value %u out of range", (unsigned int)raw);
        return EGameModeType::E_Type_MAX;
    }

    DebugLog("[OK] EGameModeType = %u", (unsigned int)raw);
    return static_cast<EGameModeType>(raw);
}

static CharacterId ReadCharacterId(bool p2)
{
    // TODO: P1 / P2 캐릭터 ID 포인터 체인 채우기
    (void)p2;
    return CharacterId::Unknown;
}

static StageId ReadStageId()
{
    // TODO: 스테이지 ID 포인터 체인 채우기
    return StageId::Unknown;
}

// ---------------------------------------------------------------------------
// 공개 인터페이스
// ---------------------------------------------------------------------------
GameState ReadGameState()
{
    GameState gs;
    gs.mode   = ReadGameModeType();
    gs.p1Char = ReadCharacterId(false);
    gs.p2Char = ReadCharacterId(true);
    gs.stage  = ReadStageId();
    return gs;
}
