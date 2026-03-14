#include "pch.h"
#include <cstdio>
#include "DiscordManager.h"
#include "GameData.h"
#include "discord_rpc.h"

#include <cstring>
#include <ctime>

// ---------------------------------------------------------------------------
// 콜백 (에러 로깅용 — 필요 시 확장)
// ---------------------------------------------------------------------------
static void OnDiscordError(int errorCode, const char* message)
{
    // TODO: 필요 시 로그 파일 출력 등 처리
    (void)errorCode;
    (void)message;
}

// ---------------------------------------------------------------------------
// Init / Shutdown
// ---------------------------------------------------------------------------
void DiscordManager::Init()
{
    DiscordEventHandlers handlers{};
    handlers.errored = OnDiscordError;

    Discord_Initialize(APP_ID, &handlers, /*autoRegister=*/1, /*steamId=*/nullptr);
}

void DiscordManager::Shutdown()
{
    Discord_ClearPresence();
    Discord_Shutdown();
}

static int64_t s_battleStartTime = 0;
static bool    s_inBattle        = false;

// ---------------------------------------------------------------------------
// 상태별 Presence 구성
// ---------------------------------------------------------------------------
void DiscordManager::BuildPresence(const GameState& gs)
{
    DiscordRichPresence presence{};

    // 공통: 게임 큰 이미지
    // TODO: Discord 앱 Asset에 "tekken8" 키로 게임 아트 업로드
    presence.largeImageKey  = "tekken8";
    presence.largeImageText = "TEKKEN 8";

    static char detailsBuf[128];
    static char stateBuf[128];

    // 게임 모드 문자열 설정
    presence.details = GetGameModeString(gs.mode);

    switch (gs.mode)
    {
    case EGameModeType::E_Type_Battle:
    {
        // "Jin vs Kazuya" 형식
        if (gs.p1Char != CharacterId::Unknown && gs.p2Char != CharacterId::Unknown)
        {
            snprintf(detailsBuf, sizeof(detailsBuf), "%s vs %s",
                GetCharacterName(gs.p1Char),
                GetCharacterName(gs.p2Char));
            presence.details = detailsBuf;
        }

        // 스테이지 이름
        if (gs.stage != StageId::Unknown)
        {
            snprintf(stateBuf, sizeof(stateBuf), "%s", GetStageName(gs.stage));
            presence.state = stateBuf;
        }

        // 배틀 시작 시각 기록 (처음 Battle 진입 시에만)
        if (!s_inBattle)
        {
            s_battleStartTime = static_cast<int64_t>(time(nullptr));
            s_inBattle = true;
        }
        presence.startTimestamp = s_battleStartTime;
        break;
    }

    case EGameModeType::E_Type_TestMode:
    {
        // 연습 모드: 캐릭터 표시
        if (gs.p1Char != CharacterId::Unknown)
        {
            snprintf(detailsBuf, sizeof(detailsBuf), "Practice: %s",
                GetCharacterName(gs.p1Char));
            presence.details = detailsBuf;
        }
        s_inBattle = false;
        break;
    }

    default:
        s_inBattle = false;
        break;
    }

    Discord_UpdatePresence(&presence);
}

// ---------------------------------------------------------------------------
// 매 틱 호출 — 상태 변경 시에만 Presence 갱신
// ---------------------------------------------------------------------------
void DiscordManager::Update(const GameState& gs)
{
    static GameState lastState{};

    Discord_RunCallbacks();

    if (gs != lastState)
    {
        BuildPresence(gs);
        lastState = gs;
    }
}
