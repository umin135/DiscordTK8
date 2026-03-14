// dllmain.cpp : DLL ? í”Œë¦¬ì??´ì…˜??ì§„ì…?ì„ ?•ì˜?©ë‹ˆ??
#include "pch.h"
#include "GameState.h"
#include "DiscordManager.h"

// ---------------------------------------------------------------------------
// ?¤ì •
// ---------------------------------------------------------------------------
static constexpr DWORD UPDATE_INTERVAL_MS = 2000; // 2ì´ˆë§ˆ??ê°±ì‹ 

// ---------------------------------------------------------------------------
// ?Œì»¤ ?¤ë ˆ??
// ---------------------------------------------------------------------------
static DWORD WINAPI WorkerThread(LPVOID)
{
    // ê²Œì„ ëª¨ë“ˆ???„ì „??ë¡œë“œ???Œê¹Œì§€ ?€ê¸?
    while (GetModuleHandleA("Polaris-Win64-Shipping.exe") == nullptr)
        Sleep(500);

    DiscordManager::Init();

    while (true)
    {
        const GameState gs = ReadGameState();
        DiscordManager::Update(gs);
        Sleep(UPDATE_INTERVAL_MS);
    }

    // NOTE: ?„ì¬ ë¬´í•œë£¨í”„ ??DLL ?¸ë¡œ??ì§€?ì´ ?„ìš”?˜ë©´
    //       ì¢…ë£Œ ?´ë²¤??Event + WaitForSingleObject)ë¡?êµì²´??ê²?

    DiscordManager::Shutdown();
    return 0;
}

// ---------------------------------------------------------------------------
// DLL ì§„ì…??
// ---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CloseHandle(CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr));
    }
    return TRUE;
}
