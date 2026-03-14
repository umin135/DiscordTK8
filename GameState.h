#pragma once
#include "GameData.h"

// ---------------------------------------------------------------------------
// 현재 게임 상태 스냅샷
// ---------------------------------------------------------------------------
struct GameState
{
    EGameModeType mode   = EGameModeType::E_Type_MAX;  // 유효하지 않은 초기값
    CharacterId   p1Char = CharacterId::Unknown;
    CharacterId   p2Char = CharacterId::Unknown;
    StageId       stage  = StageId::Unknown;

    bool operator==(const GameState& o) const
    {
        return mode   == o.mode
            && p1Char == o.p1Char
            && p2Char == o.p2Char
            && stage  == o.stage;
    }
    bool operator!=(const GameState& o) const { return !(*this == o); }
};

// 메모리에서 현재 게임 상태를 읽어 반환
GameState ReadGameState();
