#include "../purbleplace/handlers.h"
#include "gamesolitaire.h"
#include "tilegrid.h"
#include "support.h"
#include "../purbleplace/engine.h"
#include "../runtime/oberlib/dialog.h"
#include <wchar.h>
#include <stdlib.h>

wchar_t* LocalizeMessage(const wchar_t* source, ...);

namespace MjLog
{
const wchar_t* __stdcall MjLogResolver(unsigned int category);
}
namespace DialogHelper
{
int __stdcall ShowMessageBox(unsigned int titleId, unsigned int textId, unsigned long buttons, const wchar_t* icon,
                             const wchar_t* title, const wchar_t* message, bool useTaskDialog);
}

struct _SQM_STREAM_ENTRY
{
    DWORD type;
    const wchar_t* text;
};

extern "C" void WINAPI WinSqmAddToStream(HANDLE, DWORD, DWORD, _SQM_STREAM_ENTRY*);

// FUNCTION: MAHJONG 0x01018578
const wchar_t* IEngineInterface::GetResourceDllFileName() const
{
    return L"files.dll";
}

// FUNCTION: MAHJONG 0x0101857e
const GUID IEngineInterface::GetRichGameMediaGameID() const
{
    GUID id = GUID_NULL;
    return id;
}

// FUNCTION: MAHJONG 0x01018599
void IEngineInterface::GetInitialLayout(unsigned int* width, unsigned int* height)
{
    *width = 800;
    *height = 496;
}

// FUNCTION: MAHJONG 0x010185b4
void IEngineInterface::GetStatusBarParts(unsigned int, unsigned int, unsigned int*) {}

// FUNCTION: MAHJONG 0x010185b7
const wchar_t* IEngineInterface::GetGdfPath()
{
    return L"";
}

// FUNCTION: MAHJONG 0x010185bd
wchar_t* IEngineInterface::GetSplashTextFont()
{
    return const_cast<wchar_t*>(L"Arial");
}

// FUNCTION: MAHJONG 0x010185c3
int IEngineInterface::GetSplashTextFontSize()
{
    return 60;
}

// FUNCTION: MAHJONG 0x010185c7
void __stdcall WinSqmCreateStringStreamEntry(_SQM_STREAM_ENTRY* entry, const wchar_t* text)
{
    entry->text = text && *text ? text : L"(null)";
    entry->type = 2;
}

// FUNCTION: MAHJONG 0x010185f0
void __stdcall FireHelpEntryDataPoint(const wchar_t* name)
{
    _SQM_STREAM_ENTRY entry = {0};
    WinSqmCreateStringStreamEntry(&entry, name);
    WinSqmAddToStream(0, 911, 1, &entry);
}

// FUNCTION: MAHJONG 0x01018625
const wchar_t* EngineHandler::GetProjectName()
{
    return L"Mahjong Titans";
}

// FUNCTION: MAHJONG 0x0101862b
const wchar_t* EngineHandler::GetResourceDllFileName() const
{
    return L"Mahjong.dll";
}

// FUNCTION: MAHJONG 0x01018631
const wchar_t* EngineHandler::GetWindowTitle()
{
    // GLOBAL: MAHJONG 0x01075468
    static wchar_t windowTitle[512];
    if (!windowTitle[0])
    {
        if (!LoadStringW(GetModuleHandleW(0), 0xAD83u, windowTitle, 512))
            wcsncpy_s(windowTitle, 512, GetProjectName(), static_cast<size_t>(-1));
    }
    return windowTitle;
}

// FUNCTION: MAHJONG 0x0101867e
const wchar_t* EngineHandler::GetWindowIcon()
{
    return MAKEINTRESOURCEW(102);
}

// FUNCTION: MAHJONG 0x01018682
const wchar_t* EngineHandler::GetWindowMenu()
{
    return MAKEINTRESOURCEW(103);
}

// FUNCTION: MAHJONG 0x0101868a
const wchar_t* EngineHandler::GetKeyAcceleratorResId()
{
    return MAKEINTRESOURCEW(116);
}

// FUNCTION: MAHJONG 0x0101868e
wchar_t* EngineHandler::GetSplashText()
{
    return const_cast<wchar_t*>(L"|42140|SplashScreen|LOADING// Splash screen text");
}

// FUNCTION: MAHJONG 0x01018694
wchar_t* EngineHandler::GetSplashTextFont()
{
    return const_cast<wchar_t*>(L"|46014|SplashScreen|Segoe UI// Splash screen font");
}

// FUNCTION: MAHJONG 0x0101869a
int EngineHandler::GetSplashTextFontSize()
{
    wchar_t* text = LocalizeMessage(L"|52618|SplashScreen|60// Splash screen font size");
    int size = _wtoi(text);
    LocalFree(text);
    return size;
}

// FUNCTION: MAHJONG 0x010186c1
void EngineHandler::ReportOutOfMemory()
{
    DialogHelper::ShowMessageBox(0xAD83, 0xAD84, 1, MAKEINTRESOURCEW(0xFFFE), 0, 0, true);
}

void EngineHandler::OnLostFocus() {}

// FUNCTION: MAHJONG 0x010186de
const wchar_t* EngineHandler::GetHelpGUID() const
{
    FireHelpEntryDataPoint(L"HELP_ENTRY_ID_GAMES_MAHJONG_TITANS_HELP");
    return L"mshelp://windows/?id=1cf4d1f7-b5a6-4819-ab0c-e273f7088fdd";
}

// FUNCTION: MAHJONG 0x010186ee
const GUID EngineHandler::GetRichGameMediaGameID() const
{
    static const GUID gameId = {0x084434bc, 0x021f, 0x4086, {0x81, 0x5c, 0xb4, 0xd7, 0x16, 0x38, 0x6b, 0x93}};
    return gameId;
}

// FUNCTION: MAHJONG 0x01018709
bool EngineHandler::OnClose()
{
    if (GameSolitaire::G)
    {
        if (GameSolitaire::G->m_state == 0 || GameSolitaire::G->m_state == 3)
            return true;
        TileGrid* grid = GameSolitaire::G->m_tileGrid;
        if (grid->m_won && !grid->m_lost)
            return true;
        if (grid->m_modified)
            return MahjongTaskDialogs::StartExitGameDialog(g_hWnd);
        return true;
    }
    return MahjongTaskDialogs::StartExitGameDialog(g_hWnd);
}

// FUNCTION: MAHJONG 0x01018744
unsigned int EngineHandler::ShouldCreateStatusBar() const
{
    return 5;
}

// FUNCTION: MAHJONG 0x01018748
void EngineHandler::GetStatusBarParts(unsigned int width, unsigned int, unsigned int* parts)
{
    parts[0] = 0;
    float scaled = static_cast<float>(width);
    parts[1] = static_cast<unsigned int>(scaled * 0.325f);
    parts[2] = static_cast<unsigned int>(scaled * 0.625f);
    parts[3] = static_cast<unsigned int>(scaled * 0.8f);
    parts[4] = width;
}

// FUNCTION: MAHJONG 0x010187a9
bool EngineHandler::InitializeGameCode()
{
    DialogHelper::Init(g_hInstance, g_hWnd, Engine_IsMediaCenter());
    g_pGameSolitaire = new GameSolitaire();
    RegisterLogNameResolver(MjLog::MjLogResolver);
    Engine_ResetTimer();
    return true;
}

// FUNCTION: MAHJONG 0x0101880a
void EngineHandler::ShutdownGameCode()
{
    GameSolitaire::G->SaveStats();
    GameSolitaire::G->SaveOptions();
    DialogHelper::Cleanup();
    if (GameSolitaire::G)
        delete GameSolitaire::G;
    GameSolitaire::G = 0;
}

// FUNCTION: MAHJONG 0x0101883e
void EngineHandler::UpdateGameCode()
{
    static bool bFirstUpdate = true;
    if (GameSolitaire::G)
    {
        GameSolitaire::G->Update(0.03333f);
        if (bFirstUpdate)
        {
            GameSolitaire::G->ShowLoadGame();
            GameSolitaire::G->m_uiReady = true;
        }
    }
    bFirstUpdate = false;
}

// FUNCTION: MAHJONG 0x0101887f
const wchar_t* EngineHandler::GetGdfPath()
{
    return L"\\Microsoft Games\\Mahjong\\Mahjong.exe";
}

static void HandleMenuCommand(int command, HWND hWnd)
{
    switch (command)
    {
    case 40002:
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
        return;
    case 40008:
        MessageBoxW(hWnd,
                    L"Clear the board by removing pairs of matching tiles.\n\n"
                    L"A tile is available if nothing covers it and its left or right side is free. "
                    L"Select two available tiles to remove them.\n\n"
                    L"Any two flowers match, as do any two seasons.",
                    L"Mahjong Titans Help", MB_OK | MB_ICONINFORMATION);
        return;
    case 40016:
        MahjongDialogs::StartOptionDialog();
        return;
    case 40020:
        if (GameSolitaire::G->m_state == 3 || (GameSolitaire::G->m_tileGrid && GameSolitaire::G->m_tileGrid->m_won &&
                                               !GameSolitaire::G->m_tileGrid->m_lost))
        {
            GameSolitaire::G->ScoreGame();
            GameSolitaire::G->EndGame(false);
            GameSolitaire::G->RestartGame(true, false, true, false);
        }
        else
        {
            MahjongTaskDialogs::StartNewGameDialog();
        }
        return;
    case 40021:
        if (GameSolitaire::G)
            GameSolitaire::G->m_tileGrid->PerformUndo();
        return;
    case 40022:
        if (GameSolitaire::G)
            GameSolitaire::G->m_tileGrid->ToggleHints();
        return;
    case 40025:
        MahjongDialogs::StartAboutDialog();
        return;
    case 40026:
        GameSolitaire::G->SaveGame();
        return;
    case 40027:
        GameSolitaire::G->LoadGame();
        return;
    case 40028:
        if (!Engine_IsMediaCenter())
            MahjongDialogs::StartChangeAppearanceDialog();
        return;
    case 40030:
        if (!Engine_IsMediaCenter())
            MahjongDialogs::StartStatsDialog();
        return;
    case 40048:
        GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(0));
        break;
    case 40049:
        GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(1));
        break;
    case 40050:
        GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(0));
        break;
    case 40051:
        GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(1));
        break;
    case 40052:
        GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(2));
        break;
    case 40053:
        GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(3));
        break;
    case 40055:
        GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(4));
        break;
    case 40057:
        GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(2));
        break;
    case 40058:
        GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(3));
        break;
    default:
        return;
    }
    GameSolitaire::G->SaveOptions();
}

// FUNCTION: MAHJONG 0x01018a65
LRESULT EngineHandler::HandleWindowsMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM, bool& handled)
{
    handled = false;
    switch (message)
    {
    case WM_CREATE:
        g_hMainMenu = GetMenu(hWnd);
        return 0;
    case WM_CHAR:
        if (g_pRenderManager && g_pRenderManager->engineState)
        {
            if (wParam == VK_ESCAPE)
            {
                if (GameSolitaire::G && GameSolitaire::G->m_tileGrid && GameSolitaire::G->m_state)
                {
                    GameSolitaire::G->m_tileGrid->ClearSelectedTile();
                    GameSolitaire::G->m_tileGrid->m_hintVisible = false;
                    GameSolitaire::G->m_tileGrid->UpdateAllTiles();
                }
            }
            else if (wParam == VK_RETURN || wParam == VK_SPACE)
            {
                if (GameSolitaire::G && GameSolitaire::G->m_tileGrid && GameSolitaire::G->m_state &&
                    GameSolitaire::G->m_tileGrid->m_hintVisible)
                    GameSolitaire::G->m_tileGrid->PerformHintMatch();
            }
            else if (g_bDebugEnabled && static_cast<unsigned short>(wParam) == 'g')
            {
                if (GameSolitaire::G)
                    GameSolitaire::G->m_tileGrid->PerformHintMatch();
            }
        }
        return 1;
    case WM_COMMAND:
        if (g_pRenderManager && g_pRenderManager->engineState)
            HandleMenuCommand(static_cast<unsigned short>(wParam), hWnd);
        return 1;
    case WM_KEYDOWN:
        if (g_pRenderManager && g_pRenderManager->engineState && wParam == 0xA6)
            PostMessageW(g_hWnd, WM_COMMAND, 0x9C55, 0);
        return 1;
    default:
        return 1;
    }
}

const wchar_t* IEngineInterface::GetContextMenu()
{
    return MAKEINTRESOURCEW(119);
}

void IEngineInterface::OnGainFocus() {}

bool IEngineInterface::UseDoubleClick()
{
    return false;
}
