#define EngineHandler PurblePlaceEngineHandler
#include "../purbleplace/handlers.h"
#undef EngineHandler
#include <new>
#include <windows.h>
#include <wchar.h>
#include "minesweeper.h"
#include "game.h"
#include "uiboardcanvas.h"
#include "uidialogs.h"
#include "uitile.h"
#include "globals.h"
#include "strings.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/audio.h"

struct _SQM_STREAM_ENTRY
{
    DWORD type;
    const wchar_t* text;
};

extern "C" void WINAPI WinSqmAddToStream(HANDLE, DWORD, DWORD, _SQM_STREAM_ENTRY*);

// FUNCTION: MINESWEEPER 0x0101a722
const wchar_t* IEngineInterface::GetResourceDllFileName() const
{
    return strFilesDll;
}

// FUNCTION: MINESWEEPER 0x0101a728
const GUID IEngineInterface::GetRichGameMediaGameID() const
{
    GUID id = GUID_NULL;
    return id;
}

// FUNCTION: MINESWEEPER 0x0101a743
void IEngineInterface::GetInitialLayout(unsigned int* width, unsigned int* height)
{
    *width = 800;
    *height = 496;
}

// FUNCTION: MINESWEEPER 0x0101a75e
const wchar_t* IEngineInterface::GetGdfPath()
{
    return strString;
}

// FUNCTION: MINESWEEPER 0x0101a764
wchar_t* IEngineInterface::GetSplashTextFont()
{
    return const_cast<wchar_t*>(strArial);
}

// FUNCTION: MINESWEEPER 0x0101a76a
int IEngineInterface::GetSplashTextFontSize()
{
    return 60;
}

// FUNCTION: MINESWEEPER 0x0101a76e
void __stdcall WinSqmCreateStringStreamEntry(_SQM_STREAM_ENTRY* entry, const wchar_t* text)
{
    entry->text = text && *text ? text : strNull;
    entry->type = 2;
}

// FUNCTION: MINESWEEPER 0x0101a797
void __stdcall FireHelpEntryDataPoint(const wchar_t* name)
{
    _SQM_STREAM_ENTRY entry = {0};
    WinSqmCreateStringStreamEntry(&entry, name);
    WinSqmAddToStream(0, 911, 1, &entry);
}

// FUNCTION: MINESWEEPER 0x0101a7cc
const wchar_t* EngineHandler::GetProjectName()
{
    return strMinesweeper;
}

// FUNCTION: MINESWEEPER 0x0101a7d2
const wchar_t* EngineHandler::GetWindowTitle()
{
    // GLOBAL: MINESWEEPER 0x01073258
    static wchar_t windowTitle[512];
    if (!windowTitle[0])
    {
        if (!LoadStringW(GetModuleHandleW(0), 0x66, windowTitle, 512))
            wcsncpy_s(windowTitle, 512, GetProjectName(), static_cast<size_t>(-1));
    }
    return windowTitle;
}

// FUNCTION: MINESWEEPER 0x0101a81c
const wchar_t* EngineHandler::GetContextMenu()
{
    return MAKEINTRESOURCEW(g_Flowerbed ? 118 : 117);
}

// FUNCTION: MINESWEEPER 0x0101a82b
const wchar_t* EngineHandler::GetWindowIcon()
{
    return MAKEINTRESOURCEW(g_Flowerbed ? 111 : 110);
}

// FUNCTION: MINESWEEPER 0x0101a83a
const wchar_t* EngineHandler::GetWindowMenu()
{
    return MAKEINTRESOURCEW(163);
}

// FUNCTION: MINESWEEPER 0x0101a840
const wchar_t* EngineHandler::GetKeyAcceleratorResId()
{
    return MAKEINTRESOURCEW(167);
}

// FUNCTION: MINESWEEPER 0x0101a846
const wchar_t* EngineHandler::GetResourceDllFileName() const
{
    return strMinesweeperDll;
}

// FUNCTION: MINESWEEPER 0x0101a84c
void EngineHandler::GetInitialLayout(unsigned int* width, unsigned int* height)
{
    int w;
    int h;
    if (Game::SafeGetSingleton())
    {
        w = 0;
        h = 0;
        if (Game::G->GetCanvasDimensions(&w, &h))
        {
            *width = w;
            *height = h;
        }
    }
}

// FUNCTION: MINESWEEPER 0x0101a88f
void EngineHandler::ReportOutOfMemory()
{
    DialogHelper::ShowMessageBox(0x66, 0x67, 1, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
}

// FUNCTION: MINESWEEPER 0x0101a8a6
wchar_t* EngineHandler::GetSplashText()
{
    return const_cast<wchar_t*>(strA41308Splashscr);
}

// FUNCTION: MINESWEEPER 0x0101a8ac
wchar_t* EngineHandler::GetSplashTextFont()
{
    return const_cast<wchar_t*>(strA63004Splashscr);
}

// FUNCTION: MINESWEEPER 0x0101a8b2
int EngineHandler::GetSplashTextFontSize()
{
    wchar_t* localized = LocalizeMessage(strA63357Splashscr);
    int size = _wtoi(localized);
    LocalFree(localized);
    return size;
}

// FUNCTION: MINESWEEPER 0x0101a8d9
bool EngineHandler::InitializeGameCode()
{
    if (!Game::SafeGetSingleton() || !Game::G->InitUi())
        return false;
    Game::G->SetSoundEnabled(Game::G->userOptionSoundEnabled);
    Game::G->SetAnimationsEnabled(Game::G->animationsEnabled);
    Game::G->UpdateMenu();
    g_pRenderManager->SetBackground(false, 0);
    Engine_ResetTimer();
    return true;
}

// FUNCTION: MINESWEEPER 0x0101a936
void EngineHandler::UpdateGameCode()
{
    if (Game::G)
        Game::G->Update(0.0f);
}

// FUNCTION: MINESWEEPER 0x0101a94c
const wchar_t* EngineHandler::GetHelpGUID() const
{
    FireHelpEntryDataPoint(strHelpEntryIdGam);
    return strMshelpWindowsI;
}

// FUNCTION: MINESWEEPER 0x0101a95c
const GUID EngineHandler::GetRichGameMediaGameID() const
{
    static const GUID gameId = {0x89FE5CB3, 0x11CB, 0x489C, {0xAC, 0x0D, 0x0C, 0x0B, 0x67, 0x07, 0xE1, 0xF6}};
    return gameId;
}

// FUNCTION: MINESWEEPER 0x0101a977
const wchar_t* EngineHandler::GetGdfPath()
{
    return strMicrosoftGames;
}

static void OnMenuCommand(HWND window, unsigned int id)
{
    switch (id)
    {
    case 40002:
        UIDialogs::StartChangeAppearanceDialog();
        break;
    case 40003:
        UIDialogs::StartStatsDialog();
        break;
    case 40004:
    case 40017:
        UIDialogs::StartOptionDialog();
        break;
    case 40005:
    case 40019:
        SendMessageW(window, WM_CLOSE, 0, 0);
        return;
    case 40006:
    case 40016:
        Game::G->RequestStartNewGame();
        break;
    case 40007:
        UIDialogs::StartAboutDialog();
        break;
    case 40008:
        MessageBoxW(window,
                    L"Uncover every square that does not contain a mine.\n\n"
                    L"Click a square to reveal it. A number tells you how many of the eight surrounding "
                    L"squares contain mines.\n\n"
                    L"Right-click a square to flag a suspected mine. Right-click again to change or remove "
                    L"the mark.\n\n"
                    L"When the flags around a number match it, click the number with both mouse buttons "
                    L"to reveal the remaining neighbors. A misplaced flag can cost you the game.",
                    L"Minesweeper Help", MB_OK | MB_ICONINFORMATION);
        break;
    case 40010:
        g_cheatKeysEnabled = !g_cheatKeysEnabled;
        break;
    case 40011:
        Game::G->canvas->SetShowMines(!Game::G->canvas->showMines);
        Game::G->canvas->needsRefresh = true;
        break;
    case 40015:
        Game::G->DisarmBoard();
        break;
    case 40020:
        if (Game::G->gameStyleIndex)
            Game::G->SetArt(0, Game::G->boardStyleIndex, true);
        break;
    case 40021:
        if (Game::G->gameStyleIndex != 1)
            Game::G->SetArt(1, Game::G->boardStyleIndex, true);
        break;
    case 40022:
        if (Game::G->boardStyleIndex)
            Game::G->SetArt(Game::G->gameStyleIndex, 0, true);
        break;
    case 40023:
        if (Game::G->boardStyleIndex != 1)
            Game::G->SetArt(Game::G->gameStyleIndex, 1, true);
        break;
    default:
        break;
    }
}

// FUNCTION: MINESWEEPER 0x0101ab12
LRESULT EngineHandler::HandleWindowsMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, bool& handled)
{
    (void)lParam;
    handled = false;
    if (message > WM_SYSKEYDOWN)
    {
        if (message > WM_SYSCHAR)
        {
            if (message == WM_COMMAND)
            {
                if (g_pRenderManager && g_pRenderManager->engineState)
                    OnMenuCommand(hWnd, LOWORD(wParam));
                return 1;
            }
            if (message != WM_ENTERMENULOOP)
                return 1;
            GameAudio::StopAllSounds();
            return 1;
        }
        if (wParam != VK_F10 || (GetKeyState(VK_SHIFT) & 0x8000) == 0)
            return 1;
        handled = true;
        return 0;
    }
    switch (message)
    {
    case WM_SYSKEYDOWN:
        if (Game::G && wParam == VK_F10 && (GetKeyState(VK_SHIFT) & 0x8000))
        {
            if (Game::G->RequestFlagToggle())
            {
                handled = true;
                return 0;
            }
        }
        return 1;
    case WM_CREATE:
        g_hMainMenu = GetMenu(hWnd);
        {
            Str title(strString);
            wchar_t* localized = LocalizeMessage(strA44037UiMineswe);
            title = localized;
            LocalFree(localized);
            SetWindowTextW(hWnd, title.text);
        }
        GameAudio::StopAllSounds();
        return 1;
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            UITile::ClearRumble();
        return 1;
    default:
        break;
    }
    if (message != WM_KEYDOWN || !g_pRenderManager || !g_pRenderManager->engineState || !Game::G)
        return 1;
    if (wParam == VK_ESCAPE)
        UITile::HandleEsc();
    else if (wParam != VK_SPACE)
    {
        if (static_cast<WORD>(wParam) == '1' || wParam == VK_APPS)
        {
            Game::G->RequestFlagToggle();
            handled = true;
            return 0;
        }
        return 1;
    }
    Game::G->RequestSkipAnimation();
    return 0;
}

// FUNCTION: MINESWEEPER 0x0101acb0
bool EngineHandler::OnClose()
{
    Game* game = Game::G;
    if (!game)
        return true;

    UIDialogs::CancelClose = false;
    UIDialogs::SaveOnExit = true;
    const bool inProgress = game->gameState == GameStatePlaying && game->boardChanged;
    if (inProgress && !game->autoSaveGameOnExit)
    {
        UIDialogs::StartExitGameDialog(g_hWnd, true);
        if (UIDialogs::CancelClose)
            return false;
        if (!UIDialogs::SaveOnExit)
        {
            if (game->resumedDefaultSave)
                game->RemoveSavedGame();
            game->AddLoss();
        }
    }
    game->Save(inProgress && UIDialogs::SaveOnExit, true);
    return true;
}

// FUNCTION: MINESWEEPER 0x0101ad50
void EngineHandler::ShutdownGameCode()
{
    GameAudio::CleanupGameAudio();
    DialogHelper::Cleanup();
    if (Game::G)
        delete Game::G;
    Game::G = 0;
}

// FUNCTION: MINESWEEPER 0x0101ad95
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    HeapSetInformation(0, static_cast<HEAP_INFORMATION_CLASS>(1), 0, 0);
    if (!IsGamePlayable(strPwszValueName))
        return 1;
    g_hInstance = hInstance;
    wchar_t buffer[16] = {0};
    if (LoadStringW(GetModuleHandleW(0), 0xFBC, buffer, 16))
    {
        if (!lstrcmpW(buffer, strString2))
            g_Flowerbed = true;
    }
    EngineHandler handler;
    RegisterLogNameResolver(MsLog::MsLogResolver);
    return InitializeEngine(&handler, 0) ? 0 : 1;
}
