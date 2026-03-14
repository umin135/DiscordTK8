#pragma once
#include <cstdint>

// ---------------------------------------------------------------------------
// 게임 모드 타입 (SDK 덤프에서 추출한 실제 enum)
// ---------------------------------------------------------------------------
enum class EGameModeType : uint8_t
{
    E_Type_Base               = 0,
    E_Type_Battle             = 1,
    E_Type_CharacterSelect    = 2,
    E_Type_CharacterCustomize = 3,
    E_Type_TAM                = 4,
    E_Type_LobbyIGS           = 5,
    E_Type_AvatarCustomize    = 6,
    E_Type_MainMenu           = 7,
    E_Type_MainMenu_noUI      = 8,
    E_Type_PlayerMatchCreate  = 9,
    E_Type_PlayerProfile      = 10,
    E_Type_PlayerMatchSearch  = 11,
    E_Type_TestMode           = 12,
    E_Type_EffectCapture      = 13,
    E_Type_MAX                = 14, //ㄴㄴㄴ
};

inline const char* GetGameModeString(EGameModeType mode)
{
    switch (mode)
    {
    case EGameModeType::E_Type_Base:              return "E_Type_Base(0)";
    case EGameModeType::E_Type_Battle:            return "E_Type_Battle(1)";
    case EGameModeType::E_Type_CharacterSelect:   return "E_Type_CharacterSelect(2)";
    case EGameModeType::E_Type_CharacterCustomize:return "E_Type_CharacterCustomize(3)";
    case EGameModeType::E_Type_TAM:               return "E_Type_TAM(4)";
    case EGameModeType::E_Type_LobbyIGS:          return "E_Type_LobbyIGS(5)";
    case EGameModeType::E_Type_AvatarCustomize:   return "E_Type_AvatarCustomize(6)";
    case EGameModeType::E_Type_MainMenu:          return "E_Type_MainMenu(7)";
    case EGameModeType::E_Type_MainMenu_noUI:     return "E_Type_MainMenu_noUI(8)";
    case EGameModeType::E_Type_PlayerMatchCreate: return "E_Type_PlayerMatchCreate(9)";
    case EGameModeType::E_Type_PlayerProfile:     return "E_Type_PlayerProfile(10)";
    case EGameModeType::E_Type_PlayerMatchSearch: return "E_Type_PlayerMatchSearch(11)";
    case EGameModeType::E_Type_TestMode:          return "E_Type_TestMode(12)";
    case EGameModeType::E_Type_EffectCapture:     return "E_Type_EffectCapture(13)";
    default:                                      return "E_Type_Unknown";
    }
}

// ---------------------------------------------------------------------------
// 캐릭터 ID 테이블
// TODO: Cheat Engine으로 실제 게임 내 ID 값 확인 후 채워넣기
// ---------------------------------------------------------------------------
enum class CharacterId : int32_t
{
    Unknown     = -1,
    Jin         =  0,
    Kazuya      =  1,
    Paul        =  2,
    Law         =  3,
    King        =  4,
    Lars        =  5,
    Jack8       =  6,
    Xiaoyu      =  7,
    Nina        =  8,
    Leroy       =  9,
    Asuka       = 10,
    Lili        = 11,
    Hwoarang    = 12,
    Steve       = 13,
    Kuma        = 14,
    Yoshimitsu  = 15,
    Shaheen     = 16,
    Claudio     = 17,
    Azucena     = 18,
    Raven       = 19,
    Leo         = 20,
    Jun         = 21,
    Reina       = 22,
    Alisa       = 23,
    DevilJin    = 24,
    Bryan       = 25,
    Dragunov    = 26,
    Eddy        = 27,
    Victor      = 28,
    Zafina      = 29,
    Lidia       = 30,
    Heihachi    = 31,  // DLC
    Anna        = 32,  // DLC
    Clive       = 33,  // DLC
};

// ---------------------------------------------------------------------------
// 스테이지 ID 테이블
// TODO: 실제 게임 내 ID 값 확인 후 채워넣기
// ---------------------------------------------------------------------------
enum class StageId : int32_t
{
    Unknown             = -1,
    Yakushima           =  0,
    UrbanSquare         =  1,
    ColiseumOfFate      =  2,
    Sanctum             =  3,
    OrtizFarm           =  4,
    FallenDestiny       =  5,
    MidnightSiege       =  6,
    IntoTheStratosphere =  7,
    AgainstTheCurrent   =  8,
    CorruptedSanctum    =  9,
    CanyonOfAbyss       = 10,
    Altitude            = 11,
    SelebrationOnSeine  = 12,
};

// ---------------------------------------------------------------------------
// 게임 상태 ID 테이블
// TODO: 실제 게임 내 ID 값 확인 후 채워넣기
// ---------------------------------------------------------------------------
enum class GameStateId : int32_t
{
    Unknown         = -1,
    MainMenu        =  0,
    CharacterSelect =  1,
    Loading         =  2,
    InMatch         =  3,
    ResultScreen    =  4,
    PracticeMode    =  5,
    Replay          =  6,
};

// ---------------------------------------------------------------------------
// 이름 조회 함수
// ---------------------------------------------------------------------------
inline const char* GetCharacterName(CharacterId id)
{
    switch (id)
    {
    case CharacterId::Jin:          return "Jin";
    case CharacterId::Kazuya:       return "Kazuya";
    case CharacterId::Paul:         return "Paul";
    case CharacterId::Law:          return "Law";
    case CharacterId::King:         return "King";
    case CharacterId::Lars:         return "Lars";
    case CharacterId::Jack8:        return "Jack-8";
    case CharacterId::Xiaoyu:       return "Ling Xiaoyu";
    case CharacterId::Nina:         return "Nina";
    case CharacterId::Leroy:        return "Leroy";
    case CharacterId::Asuka:        return "Asuka";
    case CharacterId::Lili:         return "Lili";
    case CharacterId::Hwoarang:     return "Hwoarang";
    case CharacterId::Steve:        return "Steve";
    case CharacterId::Kuma:         return "Kuma";
    case CharacterId::Yoshimitsu:   return "Yoshimitsu";
    case CharacterId::Shaheen:      return "Shaheen";
    case CharacterId::Claudio:      return "Claudio";
    case CharacterId::Azucena:      return "Azucena";
    case CharacterId::Raven:        return "Raven";
    case CharacterId::Leo:          return "Leo";
    case CharacterId::Jun:          return "Jun";
    case CharacterId::Reina:        return "Reina";
    case CharacterId::Alisa:        return "Alisa";
    case CharacterId::DevilJin:     return "Devil Jin";
    case CharacterId::Bryan:        return "Bryan";
    case CharacterId::Dragunov:     return "Dragunov";
    case CharacterId::Eddy:         return "Eddy";
    case CharacterId::Victor:       return "Victor";
    case CharacterId::Zafina:       return "Zafina";
    case CharacterId::Lidia:        return "Lidia";
    case CharacterId::Heihachi:     return "Heihachi";
    case CharacterId::Anna:         return "Anna";
    case CharacterId::Clive:        return "Clive";
    default:                        return "Unknown";
    }
}

inline const char* GetStageName(StageId id)
{
    switch (id)
    {
    case StageId::Yakushima:            return "Yakushima";
    case StageId::UrbanSquare:          return "Urban Square";
    case StageId::ColiseumOfFate:       return "Coliseum of Fate";
    case StageId::Sanctum:              return "Sanctum";
    case StageId::OrtizFarm:            return "Ortiz Farm";
    case StageId::FallenDestiny:        return "Fallen Destiny";
    case StageId::MidnightSiege:        return "Midnight Siege";
    case StageId::IntoTheStratosphere:  return "Into the Stratosphere";
    case StageId::AgainstTheCurrent:    return "Against the Current";
    case StageId::CorruptedSanctum:     return "Corrupted Sanctum";
    case StageId::CanyonOfAbyss:        return "Canyon of Abyss";
    case StageId::Altitude:             return "Altitude";
    case StageId::SelebrationOnSeine:   return "Celebration on the Seine";
    default:                            return "Unknown Stage";
    }
}
