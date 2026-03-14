#pragma once
#include "GameState.h"

// ---------------------------------------------------------------------------
// Discord Rich Presence 매니저
// discord-rpc SDK: https://github.com/discord/discord-rpc/releases
// third_party/discord-rpc/include/  <-- discord_rpc.h
// third_party/discord-rpc/lib/x64/  <-- discord-rpc.lib, discord-rpc.dll
// ---------------------------------------------------------------------------
class DiscordManager
{
public:
    // TODO: https://discord.com/developers/applications 에서 앱 생성 후 발급받은 ID
    static constexpr const char* APP_ID = "1482323734600749220";

    static void Init();
    static void Update(const GameState& gs);
    static void Shutdown();

private:
    static void BuildPresence(const GameState& gs);
};
