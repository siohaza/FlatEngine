#include <windows.h>
#include "../runtime/oberlib/vista_api.h"
#include "dxut.h"
#include "dxutstate.h"
#include "dialog.h"
#include "settingsdlg.h"
#include "game.h"
#include "accessible.h"
#include "prefs.h"
#include "chess_globals.h"
#include "tip.h"
#include "managers.h"
#include "button.h"
#include "dxut_shared.h"
#include "filestream.h"
#include "array.h"
#include "shared_dialogs.h"
#include <objbase.h>
#include <oleacc.h>
#include <commctrl.h>
#include <new>
#ifdef _MSC_VER
#include <new.h>
#endif
#include <string.h>

extern const wchar_t* GAME_NAME;
extern GamePrefs g_Prefs;
extern GameInfo g_GameInfo;
extern Game* g_Game;

struct ResignDialog
{
    static bool __stdcall Show();
};
HBRUSH g_hMCEBrush;
COLORREF g_MCEBackground = 0x00BF9480;
UINT g_SubmenuArrowWidth = 50;
HFONT h;

bool g_IsSceneChanged;
HMENU g_MediaCenterMenu;
bool g_bDontShow;
AccessibleGame* g_AccessibleGame;
CDXUTDialogResourceManager g_DialogResourceManager;
CD3DSettingsDlg g_SettingsDlg;
static bool s_randomStyleEnabled;
static int s_randomStyle0;
static int s_randomStyle1;

struct _SQM_STREAM_ENTRY
{
    DWORD type;
    const wchar_t* value;
};

extern "C" long __stdcall WinSqmAddToStream(unsigned long, unsigned long, unsigned long, void*);
#include "../runtime/oberlib/windows_policy.h"
const WCHAR* __stdcall DXUTGetWindowTitle();
bool __stdcall IsSceneChanged(void* context);
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
void __stdcall DXUTMCE_MouseMove();
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
void __stdcall InitAssets();
void __stdcall InitApp();
LRESULT __stdcall MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam, bool* handled, void* context);
void __stdcall KeyboardProc(unsigned int key, bool down, bool alt, void* context);
void __stdcall MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y, void* context);
void __stdcall OnFrameMove(double time, float elapsed, void* context);
void __stdcall OnFrameRender(IDirect3DDevice9* device, double time, float elapsed, void* context);
long __stdcall OnCreateDevice(IDirect3DDevice9* device, const D3DSURFACE_DESC* surfaceDesc, void* context);
long __stdcall OnResetDevice(IDirect3DDevice9* device, const D3DSURFACE_DESC* surfaceDesc, void* context);
void __stdcall OnLostDevice(void* context);
void __stdcall OnDestroyDevice(void* context);
bool __stdcall IsDeviceAcceptable(D3DCAPS9* caps, D3DFORMAT adapterFormat, D3DFORMAT backBufferFormat, void* context);
bool __stdcall ModifyDeviceSettings(DXUTDeviceSettings* settings, const D3DCAPS9* caps, void* context);
void __stdcall DXUTInitRandom();
void __stdcall DXUTCheckIsPointingDeviceAbsolute();
HMONITOR__* __stdcall DXUT_MonitorFromWindow(HWND__* hWnd, unsigned long flags);
long __stdcall DXUTGetAdapterOrdinalFromMonitor(HMONITOR monitor, UINT* adapterOrdinal);
int __stdcall DXUTGetExitCode();
bool __stdcall DXUTGetShowMsgBoxOnError();
const wchar_t* __stdcall DXUTGetWindowTitle();
Str __stdcall DXUTGetOverrideLoadGame();
void __stdcall DXUTSetCallbackDeviceCreated(long(__stdcall*)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*), void*);
void __stdcall DXUTSetCallbackDeviceReset(long(__stdcall*)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*), void*);
void __stdcall DXUTSetCallbackDeviceLost(void(__stdcall*)(void*), void*);
void __stdcall DXUTSetCallbackDeviceDestroyed(void(__stdcall*)(void*), void*);
void __stdcall DXUTSetCallbackFrameMove(void(__stdcall*)(double, float, void*), void*);
void __stdcall DXUTSetCallbackFrameRender(void(__stdcall*)(IDirect3DDevice9*, double, float, void*), void*);
void __stdcall DXUTSetCallbackKeyboard(void(__stdcall*)(unsigned int, bool, bool, void*), void*);
void __stdcall DXUTSetCallbackMouse(void(__stdcall*)(bool, bool, bool, bool, bool, int, int, int, void*), bool, void*);
void __stdcall DXUTSetCallbackMsgProc(LRESULT(__stdcall*)(HWND, UINT, WPARAM, LPARAM, bool*, void*), void*);
void __stdcall DXUTSetCallbackSceneChanged(bool(__stdcall*)(void*), void*);
extern const int FALLBACK_WIDTH;
extern const int FALLBACK_HEIGHT;
extern const int DEFAULT_WIDTH;
extern const int DEFAULT_HEIGHT;
long __stdcall StringCchCatW(wchar_t* dest, unsigned int cchDest, const wchar_t* src);
bool __stdcall CheckCommandLineArg(const wchar_t* arg);
bool __stdcall PreloadResources(ULONG_PTR shutdownToken);
bool __stdcall LaunchMediaCenter(bool mediaCenter);
long __stdcall ShowHelp();
void __stdcall ShowAbout();
void __stdcall EatUserInputMessages(bool first, bool second);
long __stdcall DXUTSetDeviceAntialias(bool enabled, bool* changed);
void __stdcall DXUTRecreateDevice();
void __stdcall FakeKeyPress(HWND hWnd, unsigned short key, bool alt, bool ctrl, bool shift, int extraInfo);
extern const wchar_t* GAME_CLASS;

namespace DialogHelper
{
void __stdcall InitMCE(const wchar_t* path);
}

struct IGameExplorer : public IUnknown
{
    virtual HRESULT __stdcall AddGame(BSTR, BSTR, int, GUID*) = 0;
    virtual HRESULT __stdcall RemoveGame(GUID) = 0;
    virtual HRESULT __stdcall UpdateGame(GUID) = 0;
    virtual HRESULT __stdcall VerifyAccess(BSTR, BOOL*) = 0;
};

struct GdiplusStartupInput
{
    UINT32 GdiplusVersion;
    void* DebugEventCallback;
    BOOL SuppressBackgroundThread;
    BOOL SuppressExternalCodecs;
    GdiplusStartupInput()
        : GdiplusVersion(1), DebugEventCallback(0), SuppressBackgroundThread(FALSE), SuppressExternalCodecs(FALSE)
    {
    }
};

extern "C" long __stdcall GdiplusStartup(ULONG_PTR* token, const GdiplusStartupInput* input, void* output);
extern "C" void __stdcall GdiplusShutdown(ULONG_PTR token);
extern "C" long __stdcall SHGetFolderPathEx(const GUID* folderId, DWORD flags, HANDLE token, PWSTR path, UINT pathSize);

static const GUID s_clsidGameExplorer = {0x9a5ea990, 0x3034, 0x4d6f, {0x91, 0x28, 0x01, 0xf3, 0xc6, 0x10, 0x22, 0xbc}};
static const GUID s_iidIGameExplorer = {0xe7b2fb72, 0xd728, 0x49b3, {0xa5, 0xf2, 0x18, 0xeb, 0xf5, 0xf1, 0x34, 0x9e}};
static const GUID s_folderIdProgramFiles = {
    0x905e63b6, 0xc1bf, 0x494e, {0xb2, 0x9c, 0x65, 0xb7, 0x32, 0xd3, 0xd2, 0x1a}};

#ifndef __MINGW32__
extern "C" const CLSID CLSID_AccPropServices = {
    0xb5f8350b, 0x0548, 0x48b1, {0xa6, 0xee, 0x88, 0xbd, 0x00, 0xb4, 0xa5, 0xe7}};
extern "C" const GUID PROPID_ACC_VALUEMAP = {
    0xda1c3d79, 0xfc5c, 0x420e, {0xb3, 0x99, 0x9d, 0x15, 0x33, 0x54, 0x9e, 0x75}};
#endif

static const HEAP_INFORMATION_CLASS kHeapEnableTerminationOnCorruption = static_cast<HEAP_INFORMATION_CLASS>(1);
void __stdcall SetRendering(HWND hDlg, int control);

struct ChangeAppearanceDialog
{
    static void __stdcall Show(bool flat);
};

static HGDIOBJ s_optionsDialogGdiObject;
static bool s_optionsDialogInitializing;

static IStream* __stdcall CreateChangeAppearanceStream(const wchar_t* fileName)
{
    if (!fileName)
        return 0;
    DllFileMgr* resources = Singleton<DllFileMgr>::s_Singleton;
    FileMgrBuffer image = {0, 0};
    if (resources && resources->GetResourceBuffer(Str(fileName), image))
        return FileMgrStream::FromMemory(image.m_pData, image.m_nSize);
    return DialogHelper::StreamFromFileCallback(fileName);
}

static void __stdcall ChangeAppearanceStreamError(int eventId, const wchar_t* message)
{
    switch (eventId)
    {
    case 1:
        DebugLog(L"ChangeAppearance: Localization Error: %s", message);
        break;
    case 2:
        DebugLog(L"ChangeAppearance: Resource Error: %s", message);
        break;
    }
}

// FUNCTION: CHESS 0x0102ff88
void __stdcall WinSqmCreateStringStreamEntry(_SQM_STREAM_ENTRY* entry, const wchar_t* value)
{
    if (!value || !*value)
        value = L"(null)";
    entry->value = value;
    entry->type = 2;
}

// FUNCTION: CHESS 0x0102ffb1
void __stdcall FireHelpEntryDataPoint(const wchar_t* value)
{
    _SQM_STREAM_ENTRY entry;
    entry.type = 0;
    entry.value = 0;
    WinSqmCreateStringStreamEntry(&entry, value);
    WinSqmAddToStream(0, 0x38F, 1, &entry);
}

// FUNCTION: CHESS 0x0102ffe6
bool __stdcall IsSafeMode()
{
    return GetSystemMetrics(SM_CLEANBOOT) != 0;
}

// FUNCTION: CHESS 0x0102fff5
int __stdcall IsGamePlayable(PCWSTR pwszValueName)
{
    if (IsSafeMode())
    {
        DialogHelper::ShowMessageBox(0, 0x450, 1, MAKEINTRESOURCEW(0xFFFE), DXUTGetWindowTitle(), 0, true);
        return 0;
    }
    unsigned long value = 1;
    if (ReadWindowsPolicy(pwszValueName, &value) < 0)
        value = 0;
    return value == 1;
}

// FUNCTION: CHESS 0x0103004d
bool __stdcall ResignDialog::Show()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION;
    config.pszWindowTitle = MAKEINTRESOURCEW(126);
    config.pszMainInstruction = MAKEINTRESOURCEW(127);
    config.hwndParent = DXUTGetHWND();
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(300);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(301);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = 1;
    results[0] = 1;
    results[1] = 2;
    bool mediaCenter = DXUTGetOverrideMediaCenter();
    int result = DialogHelper::ShowDialog(&config, mediaCenter ? 241 : 233, results, 2, 0x446, 0);
    return result == 1;
}

// FUNCTION: CHESS 0x010300e6
void __stdcall UpdateResignMenuItem()
{
    bool enabled = g_Game && g_Game->IsGameResignable();
    HMENU menu = GetMenu(DXUTGetHWND());
    UINT enable = enabled ? 0 : 1;
    EnableMenuItem(menu, 0x800B, enable);
    HMENU subMenu = GetSubMenu(g_MediaCenterMenu, 0);
    EnableMenuItem(subMenu, 0x800B, enable);
}

// FUNCTION: CHESS 0x0103013e
void __stdcall UpdateUndoMenuItem()
{
    bool enabled = g_Game && g_Game->IsGameBegun();
    HMENU menu = GetMenu(DXUTGetHWND());
    UINT enable = enabled ? 0 : 1;
    EnableMenuItem(menu, 0x8007, enable);
    HMENU subMenu = GetSubMenu(g_MediaCenterMenu, 0);
    EnableMenuItem(subMenu, 0x8007, enable);
}

// FUNCTION: CHESS 0x01030196
void __stdcall UpdateRandomStyles()
{
    if (s_randomStyleEnabled)
    {
        s_randomStyle0 = DXUTGetRandom() % 3;
        s_randomStyle1 = DXUTGetRandom() % 3;
    }
}

// FUNCTION: CHESS 0x01032509
long __stdcall InitAccessibility()
{
    if (g_AccessibleGame || !g_Game)
        return E_FAIL;
    AccessibleGame* accessible = new AccessibleGame(DXUTGetHWND(), g_Game);
    g_AccessibleGame = accessible;
    if (!accessible)
        return E_FAIL;
    accessible->AddRef();
    NotifyWinEvent(0x8000, DXUTGetHWND(), -4, 0);
    return 0;
}

// FUNCTION: CHESS 0x0103258c
void __stdcall ExitAccessibility()
{
    if (g_AccessibleGame)
    {
        g_AccessibleGame->Release();
        g_AccessibleGame = 0;
    }
}

// FUNCTION: CHESS 0x01032674
void __stdcall QueryInitialDifficulty()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON radioButtons[3];
    unsigned int results[3];
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(182);
    config.pszMainInstruction = MAKEINTRESOURCEW(183);
    config.pszFooter = MAKEINTRESOURCEW(184);
    config.nDefaultButton = 2;
    radioButtons[0].nButtonID = 2;
    radioButtons[0].pszButtonText = MAKEINTRESOURCEW(185);
    radioButtons[1].nButtonID = -2;
    radioButtons[1].pszButtonText = MAKEINTRESOURCEW(186);
    radioButtons[2].nButtonID = -3;
    radioButtons[2].pszButtonText = MAKEINTRESOURCEW(187);
    config.cButtons = 3;
    config.pButtons = radioButtons;
    results[0] = 2;
    results[1] = 1069;
    results[2] = 1070;
    DXUTPause(true, true);
    bool mediaCenter = DXUTGetOverrideMediaCenter();
    int result = DialogHelper::ShowDialog(&config, mediaCenter ? 246 : 188, results, 3, 0x446, 0);
    DXUTPause(false, false);
    switch (result)
    {
    case 2:
    case 1068:
        g_Prefs.m_difficulty = 1;
        break;
    case 1069:
        g_Prefs.m_difficulty = 4;
        break;
    case 1070:
        g_Prefs.m_difficulty = 7;
        break;
    }
}

// FUNCTION: CHESS 0x01032777
bool __stdcall QueryContinueGame(bool* useAutoload)
{
    return SharedDialogs::LoadGame::Show(DXUTGetHWND(), DXUTGetOverrideMediaCenter(), useAutoload);
}

// FUNCTION: CHESS 0x01032794
bool __stdcall QueryChangedOptions()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(115);
    config.pszMainInstruction = MAKEINTRESOURCEW(179);
    config.nDefaultButton = 1;
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(180);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(181);
    config.cButtons = 2;
    config.pButtons = buttons;
    results[0] = 1;
    results[1] = 2;
    DXUTPause(true, true);
    bool mediaCenter = DXUTGetOverrideMediaCenter();
    int result = DialogHelper::ShowDialog(&config, mediaCenter ? 234 : 187, results, 2, 0x446, 0);
    DXUTPause(false, false);
    return result == 1;
}

// FUNCTION: CHESS 0x0103283a
bool __stdcall QueryResetStatistics(HWND parent)
{
    DXUTPause(true, true);
    bool result = SharedDialogs::ResetStatistics::Show(parent);
    DXUTPause(false, false);
    return result;
}

// FUNCTION: CHESS 0x01032863
void __stdcall MakeMCEOwnerDrawn(HMENU hMenu)
{
    MENUITEMINFOW mii;
    memset(&mii.fMask, 0, 0x2Cu);
    mii.cbSize = sizeof(MENUITEMINFOW);
    mii.fMask = 20;
    int count = GetMenuItemCount(hMenu);
    for (int i = 0; i < count; ++i)
    {
        GetMenuItemInfoW(hMenu, i, TRUE, &mii);
        if (mii.hSubMenu)
            MakeMCEOwnerDrawn(mii.hSubMenu);
        if ((mii.fType & 0x800) == 0)
        {
            mii.fType |= 0x100;
            SetMenuItemInfoW(hMenu, i, TRUE, &mii);
        }
    }
    HBRUSH brush = g_hMCEBrush;
    if (!g_hMCEBrush)
    {
        brush = CreateSolidBrush(g_MCEBackground);
        g_hMCEBrush = brush;
    }
    MENUINFO info;
    memset(&info.fMask, 0, sizeof(info) - sizeof(info.cbSize));
    info.cbSize = sizeof(MENUINFO);
    info.hbrBack = brush;
    info.fMask = 2;
    SetMenuInfo(hMenu, &info);
}

// FUNCTION: CHESS 0x01032926
void __stdcall ShowPopupMenu(UINT uFlags, int x, int y)
{
    if (g_MediaCenterMenu)
    {
        HMENU subMenu = GetSubMenu(g_MediaCenterMenu, 0);
        TrackPopupMenu(subMenu, uFlags, x, y, 0, DXUTGetHWND(), 0);
    }
}

// FUNCTION: CHESS 0x01032db7
LRESULT CALLBACK PopupMouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (DXUTGetOverrideMediaCenter() && nCode >= 0)
        DXUTMCE_MouseMove();
    return CallNextHookEx(0, nCode, wParam, lParam);
}

// FUNCTION: CHESS 0x01032f43
INT_PTR CALLBACK DisplaySwitchToREFWarningProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hWnd);
        return 1;
    }
    if (message == 0x111 && wParam)
    {
        if (wParam <= 2)
        {
            DialogHelper::DismissDialog(hWnd, wParam);
            return 1;
        }
        if (wParam == 0x44A)
        {
            g_bDontShow = SendMessageW(hWnd, 0xF0, 0, 0) == 1;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x01033077
void __stdcall ShowAbout()
{
    HICON icon = 0;
    wchar_t filename[260];
    if (GetModuleFileNameW(0, filename, 0x104))
    {
        HMODULE module = GetModuleHandleW(0);
        icon = ExtractIconW(module, filename, 0);
    }
    DXUTPause(true, true);
    Str text(0xAC);
    ShellAboutW(DXUTGetHWND(), GAME_NAME, text.text, icon);
    DXUTPause(false, false);
}

// FUNCTION: CHESS 0x01033247
bool __stdcall AutoContinueExists()
{
    if (g_Game)
    {
        Str fileName = g_Game->GetAutoContinueFileName(false);
        if (fileName.length > 0)
        {
            HANDLE file = CreateFileW(fileName.text, FILE_READ_DATA, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
            if (file != INVALID_HANDLE_VALUE)
            {
                CloseHandle(file);
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: CHESS 0x010332b0
INT_PTR CALLBACK QueryNewGameDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hDlg);
        if (lParam)
        {
            Str text(0xA7);
            SetDlgItemTextW(hDlg, 1094, text.text);
        }
        else
        {
            Str text(0xCB);
            SetDlgItemTextW(hDlg, 1094, text.text);
        }
        return 1;
    }
    if (message == 0x111 && wParam && wParam <= 2)
    {
        DialogHelper::DismissDialog(hDlg, wParam);
        return 1;
    }
    return 0;
}

// FUNCTION: CHESS 0x0103333f
bool __stdcall QueryNewGame(bool newGameCommand)
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszMainInstruction = MAKEINTRESOURCEW(195);
    config.pszWindowTitle = MAKEINTRESOURCEW(newGameCommand ? 167 : 203);
    config.nDefaultButton = 1;
    bool bothHuman = g_GameInfo.m_blackHuman && g_GameInfo.m_whiteHuman;
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(bothHuman ? 62158 : 196);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(197);
    config.cButtons = 2;
    config.pButtons = buttons;
    results[0] = 1;
    results[1] = 2;
    DXUTPause(true, true);
    int result;
    if (DXUTGetOverrideMediaCenter())
    {
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(bothHuman ? 305 : 248), DXUTGetHWND(),
                                            QueryNewGameDialogProc, 0, false, 0x446, newGameCommand);
    }
    else
    {
        result = DialogHelper::ShowDialog(&config, 0xBE, results, 2, 0, 0);
    }
    DXUTPause(false, false);
    return result == 1;
}

// FUNCTION: CHESS 0x01034d76
INT_PTR CALLBACK OptionsDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY:
        if (s_optionsDialogGdiObject)
        {
            DeleteObject(s_optionsDialogGdiObject);
            s_optionsDialogGdiObject = 0;
        }

    case WM_HSCROLL:
    {
        HWND trackbar = GetDlgItem(hDlg, 1031);
        if (reinterpret_cast<HWND>(lParam) != trackbar)
            return 0;
        if (static_cast<unsigned short>(wParam) == 0 || static_cast<unsigned short>(wParam) == 1)
            SetRendering(hDlg, -1);
        else if (static_cast<unsigned short>(wParam) == 5 || static_cast<unsigned short>(wParam) == 4)
            SetRendering(hDlg, HIWORD(wParam));
        else
            return 0;
        return 1;
    }
    case WM_NOTIFY:
        if (wParam != 1031)
            return 0;
        SetRendering(hDlg, -1);
        return 1;
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(hDlg);
        s_optionsDialogInitializing = true;
        CheckRadioButton(hDlg, 1007, 1008, g_Prefs.m_playAsWhite ? 1007 : 1008);
        CheckDlgButton(hDlg, 1003, g_Prefs.m_playAnimations ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1002, g_Prefs.m_playSound ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1015, g_Prefs.m_showTips ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1016, g_Prefs.m_autoContinueSavedGame ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1018, g_Prefs.m_autoSaveGame ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1012, g_Prefs.m_showLastMove ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1013, g_Prefs.m_showValidMoves ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1014, g_Prefs.m_autoRotateBoard ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(hDlg, 1017, g_Prefs.m_rendering == 0 ? BST_CHECKED : BST_UNCHECKED);
        if (!DXUTGetOverrideMediaCenter())
            CheckDlgButton(hDlg, 1019, g_Prefs.m_returnToNeutral ? BST_CHECKED : BST_UNCHECKED);
        if (!g_Game->CanSetAnimationEnabled())
        {
            CheckDlgButton(hDlg, 1003, BST_UNCHECKED);
            EnableWindow(GetDlgItem(hDlg, 1003), FALSE);
        }
        if (!g_Game->m_soundManager.m_pDSound)
        {
            CheckDlgButton(hDlg, 1002, BST_UNCHECKED);
            EnableWindow(GetDlgItem(hDlg, 1002), FALSE);
        }
        HWND difficulty = GetDlgItem(hDlg, 1030);
        SendMessageW(difficulty, TBM_SETRANGE, TRUE, MAKELONG(0, 9));
        SendMessageW(difficulty, TBM_SETPOS, TRUE, g_Prefs.m_difficulty);
        IAccPropServices* propServices = 0;
        if (!CoCreateInstance(CLSID_AccPropServices, 0,
                              CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER | CLSCTX_REMOTE_SERVER, IID_IAccPropServices,
                              reinterpret_cast<void**>(&propServices)) &&
            propServices)
        {
            Str helpText(0xE7);
            propServices->SetHwndPropStr(difficulty, OBJID_CLIENT, 0, PROPID_ACC_VALUEMAP, helpText.text);
            propServices->Release();
        }
        HWND rendering = GetDlgItem(hDlg, 1031);
        SendMessageW(rendering, TBM_SETRANGE, TRUE, MAKELONG(0, 5));
        SendMessageW(rendering, TBM_SETPOS, TRUE, g_Prefs.m_rendering);
        DXUTDeviceSettings settings = DXUTGetDeviceSettings();
        if (settings.DeviceType == D3DDEVTYPE_SW)
        {
            SendMessageW(rendering, TBM_SETPOS, TRUE, 0);
            EnableWindow(rendering, FALSE);
            CheckDlgButton(hDlg, 1017, BST_CHECKED);
            EnableWindow(GetDlgItem(hDlg, 1017), FALSE);
            CheckDlgButton(hDlg, 1014, BST_UNCHECKED);
            EnableWindow(GetDlgItem(hDlg, 1014), FALSE);
            if (!DXUTGetOverrideMediaCenter())
            {
                CheckDlgButton(hDlg, 1019, BST_UNCHECKED);
                EnableWindow(GetDlgItem(hDlg, 1019), FALSE);
            }
        }
        else
        {
            SetRendering(hDlg, -1);
        }
        s_optionsDialogInitializing = false;
        return 1;
    }
    case WM_COMMAND:
    {
        switch (wParam)
        {
        case 1:
        {
            g_Prefs.m_playAsWhite = IsDlgButtonChecked(hDlg, 1007) == BST_CHECKED;
            g_Game->SetUserOptionPlayAnimation(IsDlgButtonChecked(hDlg, 1003) == BST_CHECKED);
            g_Game->SetUserOptionPlaySound(IsDlgButtonChecked(hDlg, 1002) == BST_CHECKED);
            g_Prefs.m_showTips = IsDlgButtonChecked(hDlg, 1015) == BST_CHECKED;
            g_Prefs.m_autoContinueSavedGame = IsDlgButtonChecked(hDlg, 1016) == BST_CHECKED;
            g_Prefs.m_autoSaveGame = IsDlgButtonChecked(hDlg, 1018) == BST_CHECKED;
            g_Prefs.m_showLastMove = IsDlgButtonChecked(hDlg, 1012) == BST_CHECKED;
            g_Prefs.m_showValidMoves = IsDlgButtonChecked(hDlg, 1013) == BST_CHECKED;
            g_Prefs.m_autoRotateBoard = IsDlgButtonChecked(hDlg, 1014) == BST_CHECKED;
            if (!DXUTGetOverrideMediaCenter())
                g_Prefs.m_returnToNeutral = IsDlgButtonChecked(hDlg, 1019) == BST_CHECKED;
            HWND difficultySlider = GetDlgItem(hDlg, 1030);
            g_Prefs.m_difficulty = SendMessageW(difficultySlider, TBM_GETPOS, 0, 0);
            HWND renderingSlider = GetDlgItem(hDlg, 1031);
            g_Prefs.m_rendering = SendMessageW(renderingSlider, TBM_GETPOS, 0, 0);
            g_Game->SavePrefs();
            if (!g_Prefs.m_showTips)
                g_Tip.Hide();
            if (g_Prefs.m_returnToNeutral)
                g_Game->UpdateCamera(false);
            break;
        }
        case 2:
            break;
        case 1017:
        {
            HWND trackbar = GetDlgItem(hDlg, 1031);
            if (trackbar)
            {
                int pos = SendMessageW(trackbar, TBM_GETPOS, 0, 0);
                if (IsDlgButtonChecked(hDlg, 1017) == BST_CHECKED)
                {
                    if (pos)
                    {
                        g_Prefs.m_last3DRendering = pos;
                        SendMessageW(trackbar, TBM_SETPOS, TRUE, 0);
                    }
                }
                else if (!pos)
                {
                    SendMessageW(trackbar, TBM_SETPOS, TRUE, g_Prefs.m_last3DRendering);
                }
            }
            if (IsDlgButtonChecked(hDlg, 1017) == BST_CHECKED)
            {
                EnableWindow(GetDlgItem(hDlg, 1014), FALSE);
                if (!DXUTGetOverrideMediaCenter())
                    EnableWindow(GetDlgItem(hDlg, 1019), FALSE);
            }
            else
            {
                EnableWindow(GetDlgItem(hDlg, 1014), TRUE);
                if (!DXUTGetOverrideMediaCenter())
                    EnableWindow(GetDlgItem(hDlg, 1019), TRUE);
            }
            return 1;
        }
        default:
            return 0;
        }
        DialogHelper::DismissDialog(hDlg, 0);
        return 1;
    }
    default:
        return 0;
    }
}

// FUNCTION: CHESS 0x0103535a
void __stdcall ChangeAppearanceDialog::Show(bool flat)
{
    Str porcelain(0xDB);
    Str frostedGlass(0xDC);
    Str wood(0xDD);
    Str blackGold(0xDE);
    Str marble(0xDF);

    Array<void*> gameStyleNames(16);
    Array<void*> gameStyleThumbnails(16);
    Array<void*> boardStyleNames(16);
    Array<void*> boardStyleThumbnails(16);

    if (!flat)
    {
        gameStyleNames.Add(porcelain.text);
        gameStyleNames.Add(frostedGlass.text);
        gameStyleNames.Add(wood.text);
    }
    else
    {
        gameStyleNames.Add(blackGold.text);
    }
    boardStyleNames.Add(porcelain.text);
    boardStyleNames.Add(marble.text);
    boardStyleNames.Add(wood.text);
    if (!flat)
    {
        gameStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\PiecePorcelainThumb.png"));
        gameStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\PieceGlassThumb.png"));
        gameStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\PieceWoodThumb.png"));
    }
    else
    {
        gameStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\PieceFlatThumb.png"));
    }
    boardStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\BoardPorcelainThumb.png"));
    boardStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\BoardMarbleThumb.png"));
    boardStyleThumbnails.Add(const_cast<wchar_t*>(L"Media\\ChangeAppearance\\BoardWoodThumb.png"));

    SharedDialogs::ChangeAppearance::SShowInfo info;
    info.instance = GetModuleHandleW(0);
    info.owner = DXUTGetHWND();
    info.randomArt = g_Prefs.m_randomizeStyles;
    info.gameStyleThumbnails = &gameStyleThumbnails;
    info.gameStyleNames = &gameStyleNames;
    info.streamFromFile = reinterpret_cast<void*>(&CreateChangeAppearanceStream);
    info.streamCallback = reinterpret_cast<void*>(&ChangeAppearanceStreamError);
    info.gameStyleLabel = L"|62139|ChangeApp|Select Piece Style// Label above top listview";
    info.boardStyleLabel = L"|62140|ChangeApp|Select Board// Label above second listview";
    info.selectedGameStyle = flat ? 0 : g_Prefs.m_pieceStyle;
    info.boardStyleThumbnails = &boardStyleThumbnails;
    info.boardStyleNames = &boardStyleNames;
    info.selectedBoardStyle = g_Prefs.m_boardStyle;
    info.randomLabel = L"|62141|ChangeApp|&Randomly choose piece style and board// Checkbox for random selection";
    if (SharedDialogs::ChangeAppearance::Show(info) == 1)
    {
        if (!flat && info.selectedGameStyle != -1 &&
            static_cast<unsigned int>(info.selectedGameStyle) < gameStyleNames.count)
            g_Prefs.m_pieceStyle = info.selectedGameStyle;
        if (info.selectedBoardStyle != -1 && static_cast<unsigned int>(info.selectedBoardStyle) < boardStyleNames.count)
            g_Prefs.m_boardStyle = info.selectedBoardStyle;
        g_Prefs.m_randomizeStyles = info.randomArt;
        UpdateRandomStyles();
        g_Game->SavePrefs();
    }
}

// FUNCTION: CHESS 0x01035b75
bool __stdcall IsSceneChanged(void* context)
{
    (void)context;
    return g_IsSceneChanged;
}

// FUNCTION: CHESS 0x01035d86
void __stdcall InitApp()
{
    g_SettingsDlg.Init(&g_DialogResourceManager);
}

// FUNCTION: CHESS 0x010360dd
LRESULT __stdcall MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam, bool* handled, void* context)
{
    (void)context;
    bool handledByUI = g_DialogResourceManager.MsgProc(hWnd, message, wParam, lParam);
    *handled = handledByUI;
    if (handledByUI)
        return 0;
    if (g_SettingsDlg.m_dialogVisible)
    {
        g_SettingsDlg.MsgProc(hWnd, message, wParam, lParam);
        return 0;
    }
    if (!g_Game)
        return 0;

    if (message == WM_COMMAND)
    {
        switch (wParam & 0xFFFF)
        {
        case 0x8003:
        case 0x8004:
            if (!(g_Game->m_state.IsGameStarted() && g_Game->m_state.IsActive() &&
                  !QueryNewGame((wParam & 0xFFFF) == 0x8004)))
            {
                if (g_Game->IsGameResignable())
                    g_Game->AddLoss();
                if ((wParam & 0xFFFF) == 0x8004)
                    g_Game->BeginGame(true, true, true);
                else if (g_Prefs.m_playAsWhite)
                    g_Game->BeginGame(true, false, true);
                else
                    g_Game->BeginGame(false, true, true);
                UpdateResignMenuItem();
                UpdateUndoMenuItem();
                UpdateRandomStyles();
            }
            g_ForceSceneChange = true;
            break;
        case 0x8007:
            if (g_Game->UndoMoves(static_cast<int>(lParam)))
            {
                UpdateResignMenuItem();
                UpdateUndoMenuItem();
                g_ForceSceneChange = true;
            }
            break;
        case 0x8008:
            if (DXUTGetOverrideMediaCenter())
                break;
            g_Game->ShowStatistics();
            g_ForceSceneChange = true;
            break;
        case 0x8009:
        {
            bool oldPlayAsWhite = g_Prefs.m_playAsWhite;
            int oldDifficulty = g_Prefs.m_difficulty;
            bool oldHighDetail = g_Prefs.m_rendering >= 3;
            DXUTPause(true, true);
            DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(DXUTGetOverrideMediaCenter() ? 239 : 164), DXUTGetHWND(),
                                       OptionsDialogProc, 1007, true, 1094, 0);
            DXUTPause(false, false);
            HCURSOR oldCursor = SetCursor(LoadCursorW(0, MAKEINTRESOURCEW(0x7F02)));
            bool isSoftware = true;
            if (g_Prefs.m_rendering >= 1)
            {
                DXUTDeviceSettings settings = DXUTGetDeviceSettings();
                if (settings.DeviceType != D3DDEVTYPE_SW)
                    isSoftware = false;
            }
            bool changed = false;
            long hr = DXUTSetDeviceAntialias(!isSoftware && g_Prefs.m_rendering >= 5, &changed);
            if (hr < 0)
            {
                if (hr != D3DERR_DEVICELOST)
                {
                    if (DXUTGetShowMsgBoxOnError())
                    {
                        DialogHelper::ShowMessageBox(0, 0xFB, 1, MAKEINTRESOURCEW(0xFFFE), DXUTGetWindowTitle(), 0,
                                                     true);
                    }
                    while (g_Prefs.m_rendering > 0 || g_Prefs.m_rendering >= 5)
                        --g_Prefs.m_rendering;
                    hr = DXUTSetDeviceAntialias(false, &changed);
                }
            }
            if (hr >= 0)
            {
                if (!changed && oldHighDetail != (g_Prefs.m_rendering >= 3))
                    DXUTRecreateDevice();
            }
            changed = false;
            if (!(g_Game->IsWhitePlayerHuman() && g_Game->IsBlackPlayerHuman()))
            {
                if (oldPlayAsWhite != g_Prefs.m_playAsWhite)
                {
                    if (g_Prefs.m_playAsWhite && (!g_Game->IsWhitePlayerHuman() || g_Game->IsBlackPlayerHuman()))
                        changed = true;
                    if (!g_Prefs.m_playAsWhite && (g_Game->IsWhitePlayerHuman() || !g_Game->IsBlackPlayerHuman()))
                        changed = true;
                }
            }
            if (oldDifficulty != g_Prefs.m_difficulty && g_Prefs.m_difficulty != g_Game->GetDifficulty())
                changed = true;
            if (changed && (!g_Game->IsGameBegun() || QueryChangedOptions()))
            {
                if (g_Game->IsGameResignable())
                    g_Game->AddLoss();
                if (g_Prefs.m_playAsWhite)
                    g_Game->BeginGame(true, false, true);
                else
                    g_Game->BeginGame(false, true, true);
                UpdateResignMenuItem();
                UpdateUndoMenuItem();
                UpdateRandomStyles();
            }
            SetCursor(oldCursor);
            g_ForceSceneChange = true;
            break;
        }
        case 0x800A:
        {
            if (DXUTGetOverrideMediaCenter())
                break;
            DXUTPause(true, true);
            bool flat = g_Prefs.m_rendering < 1;
            if (!flat)
            {
                DXUTDeviceSettings settings = DXUTGetDeviceSettings();
                flat = settings.DeviceType == D3DDEVTYPE_SW;
            }
            ChangeAppearanceDialog::Show(flat);
            EatUserInputMessages(false, true);
            DXUTPause(false, false);
            g_ForceSceneChange = true;
            break;
        }
        case 0x800B:
            DXUTPause(true, true);
            if (ResignDialog::Show())
            {
                DXUTPause(false, false);
                g_Game->ResignGame();
            }
            else
            {
                DXUTPause(false, false);
            }
            UpdateResignMenuItem();
            UpdateUndoMenuItem();
            g_ForceSceneChange = true;
            break;
        case 0x800C:
            SendMessageW(DXUTGetHWND(), WM_CLOSE, 0, 0);
            break;
        case 0x800D:
            g_Game->m_camera.m_whiteSide = !g_Game->m_camera.m_whiteSide;
            g_Game->m_camera.StartCameraAnimation(0.1f, 0.7f);
            break;
        case 0x800E:
            g_Game->BeginGame(false, false, true);
            UpdateResignMenuItem();
            UpdateUndoMenuItem();
            UpdateRandomStyles();
            g_ForceSceneChange = true;
            break;
        case 0x800F:
            g_Prefs.m_rendering = g_Prefs.m_rendering < 1;
            g_Game->SavePrefs();
            g_ForceSceneChange = true;
            break;
        case 0x8010:
            ShowHelp();
            break;
        case 0x8011:
            ShowAbout();
            break;
        case 0x8015:
        {
            HMENU menu = GetMenu(hWnd);
            MENUITEMINFOW info;
            memset(&info, 0, sizeof(info));
            info.cbSize = sizeof(info);
            info.fMask = MIIM_STATE;
            if (GetMenuItemInfoW(menu, 0x8015, FALSE, &info))
            {
                if (info.fState & MFS_CHECKED)
                    CheckMenuItem(menu, 0x8015, MF_UNCHECKED);
                else
                    CheckMenuItem(menu, 0x8015, MF_CHECKED);
            }
            break;
        }
        case 0x801C:
            g_Prefs.m_boardStyle = 0;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        case 0x801D:
            g_Prefs.m_boardStyle = 1;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        case 0x801E:
            g_Prefs.m_boardStyle = 2;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        case 0x801F:
            g_Prefs.m_pieceStyle = 0;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        case 0x8020:
            g_Prefs.m_pieceStyle = 1;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        case 0x8021:
            g_Prefs.m_pieceStyle = 2;
            g_ForceSceneChange = true;
            g_Game->SavePrefs();
            break;
        default:
            break;
        }
    }
    else
    {
        if (message == WM_GETOBJECT && lParam == static_cast<long> OBJID_CLIENT)
        {
            DebugLog(L"MSAA: WM_GETOBJECT/OBJID_CLIENT request\n");
            if (!g_AccessibleGame)
            {
                DebugLog(L"MSAA: Initializing IAccessible objects\n");
                InitAccessibility();
            }
            if (g_AccessibleGame)
            {
                *handled = true;
                return LresultFromObject(IID_IAccessible, wParam, g_AccessibleGame);
            }
        }
        else if (message == WM_HELP)
        {
            ShowHelp();
            *handled = true;
            return 1;
        }
    }

    if (!DXUTGetOverrideMediaCenter())
        return 0;

    if (message == WM_CREATE)
    {
        HDC dc = GetDC(hWnd);
        NONCLIENTMETRICSW metrics;
        memset(&metrics, 0, sizeof(metrics));
        metrics.cbSize = sizeof(metrics);
        if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0))
        {
            int fontSize = DialogHelper::GetMCEFontSize(false);
            int dpi = GetDeviceCaps(dc, LOGPIXELSY);
            metrics.lfMenuFont.lfHeight = -MulDiv(fontSize, dpi, 72);
            h = CreateFontIndirectW(&metrics.lfMenuFont);
        }
        ReleaseDC(hWnd, dc);
    }

    if (message == WM_MEASUREITEM)
    {
        if (wParam)
            return 0;
        HDC dc = GetDC(hWnd);
        HGDIOBJ oldFont = SelectObject(dc, h);
        SIZE size;
        size.cx = 0;
        size.cy = 0;
        WCHAR text[260];
        MENUITEMINFOW info;
        memset(&info, 0, sizeof(info));
        info.cbSize = sizeof(info);
        info.fMask = MIIM_STRING;
        info.dwTypeData = text;
        info.cch = 260;
        MEASUREITEMSTRUCT* measure = reinterpret_cast<MEASUREITEMSTRUCT*>(lParam);
        GetMenuItemInfoW(GetSubMenu(g_MediaCenterMenu, 0), measure->itemID, FALSE, &info);
        GetTextExtentPoint32W(dc, text, info.cch, &size);
        measure->itemWidth = size.cx;
        measure->itemHeight = size.cy;
        if (DXUTGetOverrideMediaCenter())
            measure->itemWidth += g_SubmenuArrowWidth;
        SelectObject(dc, oldFont);
        ReleaseDC(hWnd, dc);
        return 1;
    }

    if (message == WM_DRAWITEM)
    {
        if (wParam)
            return 0;
        DRAWITEMSTRUCT* draw = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        HDC dc = draw->hDC;
        HGDIOBJ oldFont = SelectObject(dc, h);
        WCHAR text[260];
        MENUITEMINFOW info;
        memset(&info, 0, sizeof(info));
        info.cbSize = sizeof(info);
        info.fMask = MIIM_STRING | MIIM_SUBMENU;
        info.dwTypeData = text;
        info.cch = 260;
        info.hSubMenu = 0;
        GetMenuItemInfoW(GetSubMenu(g_MediaCenterMenu, 0), draw->itemID, FALSE, &info);
        COLORREF oldTextColor;
        COLORREF oldBkColor;
        if (draw->itemState & ODS_SELECTED)
        {
            oldTextColor = SetTextColor(dc, g_MCEBackground);
            oldBkColor = SetBkColor(dc, 0xFFFFFF);
        }
        else
        {
            oldTextColor = SetTextColor(dc, 0xFFFFFF);
            oldBkColor = SetBkColor(dc, g_MCEBackground);
        }
        if (draw->itemState & ODS_DISABLED)
            SetTextColor(dc, GetSysColor(COLOR_GRAYTEXT));
        ExtTextOutW(dc, draw->rcItem.left + GetSystemMetrics(SM_CXMENUCHECK), draw->rcItem.top, ETO_OPAQUE,
                    &draw->rcItem, text, info.cch, 0);
        if (info.hSubMenu && DXUTGetOverrideMediaCenter())
        {
            int x = draw->rcItem.left;
            int y = draw->rcItem.top;
            int right = draw->rcItem.right;
            int bottom = draw->rcItem.bottom;
            x = right - g_SubmenuArrowWidth;
            HDC memDC = CreateCompatibleDC(dc);
            if (memDC)
            {
                int height = bottom - y;
                int width = right - x;
                HBITMAP bitmap = CreateBitmap(width, height, 1, 1, 0);
                if (bitmap)
                {
                    SelectObject(memDC, bitmap);
                    RECT rc;
                    rc.left = 0;
                    rc.top = 0;
                    rc.right = width;
                    rc.bottom = height;
                    DrawFrameControl(memDC, &rc, DFC_MENU, DFCS_MENUARROW);
                    BitBlt(dc, x, y, right, height, memDC, 0, 0, SRCCOPY);
                    SelectObject(memDC, 0);
                    DeleteObject(bitmap);
                    ExcludeClipRect(dc, x, y, right, bottom);
                }
                DeleteObject(memDC);
            }
        }
        SetTextColor(dc, oldTextColor);
        SetBkColor(dc, oldBkColor);
        SelectObject(dc, oldFont);
        return 1;
    }

    if (message == 0x00FF)
    {
        if (wParam & 0xFF)
            return 0;
        UINT size = 0;
        GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), 0x10000003, 0, &size, sizeof(RAWINPUTHEADER));
        BYTE* raw = new BYTE[size];
        if (raw)
        {
            UINT readSize = size;
            if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), 0x10000003, raw, &readSize,
                                sizeof(RAWINPUTHEADER)) == size)
            {
                RAWINPUT* rawInput = reinterpret_cast<RAWINPUT*>(raw);
                if (rawInput->header.dwType == 2 && rawInput->data.hid.dwSizeHid == 3 &&
                    rawInput->data.hid.dwCount != 0)
                {
                    for (UINT i = 0; i < rawInput->data.hid.dwCount; ++i)
                    {
                        BYTE* data = rawInput->data.hid.bRawData + 1 + i * 3;
                        if (data[-1] == 2 && data[0] == 9 && data[1] == 2)
                        {
                            if (g_bContextMenuVisible)
                                FakeKeyPress(hWnd, VK_ESCAPE, false, false, false, 0);
                            else
                                FakeKeyPress(hWnd, VK_APPS, false, false, false, 0);
                        }
                    }
                }
            }
        }
        delete[] raw;
    }

    if (message == 0x319)
    {
        if (((HIWORD(lParam) & 0xFFF) != 1) || !g_bContextMenuVisible)
            return 0;
        FakeKeyPress(hWnd, VK_ESCAPE, false, false, false, 0);
        *handled = true;
    }
    if (message == WM_RBUTTONDOWN && g_MediaCenterMenu)
    {
        POINT point;
        GetCursorPos(&point);
        ShowPopupMenu(2, point.x, point.y);
        *handled = true;
    }
    return 0;
}

// FUNCTION: CHESS 0x01036d48
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nShowCmd;

    HeapSetInformation(0, kHeapEnableTerminationOnCorruption, 0, 0);
    if (!IsGamePlayable(L"Shell-PremiumInBoxGames-Chess-EnableGame"))
        return 1;

    struct WindowDefaults
    {
        enum
        {
            MediaCenterWidth = 320,
            MediaCenterHeight = 240
        };
    };
    struct LocalScope
    {
        static void HandleNewFail()
        {
            DialogHelper::ShowMessageBox(0, 0xF2D0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, 0, true);
            ExitProcess(0);
        }
#ifdef _MSC_VER
        static int __cdecl HandleAllocationFailure(size_t)
        {
            HandleNewFail();
            return 0;
        }
#endif
    };
#ifdef _MSC_VER
    _set_new_handler(LocalScope::HandleAllocationFailure);
    _set_new_mode(1);
#else
    std::set_new_handler(LocalScope::HandleNewFail);
#endif
    DialogHelper::Init(GetModuleHandleW(0), 0, false);

    {
        Str mutexName;
        mutexName.Format(L"Local\\Oberon_%s_Singleton", GAME_NAME);
        if (CreateMutexW(0, TRUE, mutexName.text) && GetLastError() == ERROR_ALREADY_EXISTS)
        {
            HWND existing = FindWindowW(GAME_CLASS, 0);
            if (existing)
            {
                if (IsIconic(existing))
                    ShowWindow(existing, SW_RESTORE);
                BringWindowToTop(existing);
                SetForegroundWindow(existing);
            }
            return ERROR_ALREADY_EXISTS;
        }
    }

    RegisterApplicationRestart(GetCommandLineW(), 0);
    SetProcessDPIAware();
    GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    GdiplusStartup(&gdiplusToken, &gdiplusInput, 0);

    wchar_t filename[260];
    filename[0] = 0;
    memset(&filename[1], 0, sizeof(filename) - 2);
    if (GetModuleFileNameW(0, filename, 260))
    {
        filename[259] = 0;
        wchar_t* slash = wcsrchr(filename, L'\\');
        if (slash)
            *slash = 0;
    }
    else
    {
        wcscpy_s(filename, 260, L".");
    }

    Str resourceDll(0xDA);
    DllFileMgr fileMgr(true);
    if (!fileMgr.Open(resourceDll, false, 0))
    {
        Str error;
        error.Format(Str(0xA9).text, resourceDll.text);
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, error.text, true);
        return 2;
    }

    HMENU menu = LoadMenuW(LoadLocalizedStringResources(), MAKEINTRESOURCEW(0x81));
    RemoveMenu(menu, 2, MF_BYPOSITION);
    DXUTInit(true, true);
    if (FAILED(CoInitialize(0)))
    {
        DialogHelper::ShowMessageBox(0, 0x8D, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, 0, true);
        return 50;
    }

    bool gameExplorerAccess = false;
    IGameExplorer* explorer = 0;
    wchar_t gamePath[260];
    if (SUCCEEDED(CoCreateInstance(s_clsidGameExplorer, 0, CLSCTX_INPROC_SERVER, s_iidIGameExplorer,
                                   reinterpret_cast<void**>(&explorer))) &&
        SUCCEEDED(SHGetFolderPathEx(&s_folderIdProgramFiles, 0, 0, gamePath, 260)) &&
        SUCCEEDED(StringCchCatW(gamePath, 260, L"\\Microsoft Games\\Chess\\Chess.exe")))
    {
        BSTR bstrPath = SysAllocString(gamePath);
        if (bstrPath && SysStringLen(bstrPath))
        {
            BOOL hasAccess = FALSE;
            if (explorer->VerifyAccess(bstrPath, &hasAccess) >= 0 && hasAccess)
                gameExplorerAccess = true;
        }
        SysFreeString(bstrPath);
    }
    if (explorer)
        explorer->Release();
    if (!gameExplorerAccess)
        return 5;

    DXUTSetCallbackDeviceCreated(OnCreateDevice, 0);
    DXUTSetCallbackDeviceReset(OnResetDevice, 0);
    DXUTSetCallbackDeviceLost(OnLostDevice, 0);
    DXUTSetCallbackDeviceDestroyed(OnDestroyDevice, 0);
    DXUTSetCallbackMsgProc(MsgProc, 0);
    DXUTSetCallbackKeyboard(KeyboardProc, 0);
    DXUTSetCallbackMouse(MouseProc, true, 0);
    DXUTSetCallbackFrameRender(OnFrameRender, 0);
    DXUTSetCallbackFrameMove(OnFrameMove, 0);
    DXUTSetCallbackSceneChanged(IsSceneChanged, 0);

    HHOOK mouseHook = 0;
    if (DXUTGetOverrideMediaCenter())
    {
        DWORD threadId = GetCurrentThreadId();
        mouseHook = SetWindowsHookExW(WH_MOUSE, PopupMouseProc, 0, threadId);
    }

    DXUTInitRandom();
    InitApp();
    InitAssets();

    if (DXUTGetOverrideMediaCenter())
    {
        if (IsRTL())
        {
            g_pMediaCenterNewGameComp = new Button(Str(0x80), Str(L"MediaCenterLongNoFocus"), Str(L"MediaCenterLong"),
                                                   0.57f, 0.045f, 0.41f, 0.0484f, 0.605f, 0.049f, 0.944f, 0.092f);
            g_pMediaCenterNewGameHuman = new Button(Str(0x82), Str(L"MediaCenterLongNoFocus"), Str(L"MediaCenterLong"),
                                                    0.23f, 0.045f, 0.41f, 0.0484f, 0.266f, 0.049f, 0.604f, 0.092f);
            g_pMediaCenterExitGame = new Button(Str(0x83), Str(L"MediaCenterShortNoFocus"), Str(L"MediaCenterShort"),
                                                0.056f, 0.045f, 0.194f, 0.0484f, 0.06f, 0.049f, 0.25f, 0.092f);
        }
        else
        {
            g_pMediaCenterNewGameComp = new Button(Str(0x80), Str(L"MediaCenterLongNoFocus"), Str(L"MediaCenterLong"),
                                                   0.022f, 0.045f, 0.41f, 0.0484f, 0.055f, 0.049f, 0.394f, 0.092f);
            g_pMediaCenterNewGameHuman = new Button(Str(0x82), Str(L"MediaCenterLongNoFocus"), Str(L"MediaCenterLong"),
                                                    0.362f, 0.045f, 0.41f, 0.0484f, 0.394f, 0.049f, 0.735f, 0.092f);
            g_pMediaCenterExitGame = new Button(Str(0x83), Str(L"MediaCenterShortNoFocus"), Str(L"MediaCenterShort"),
                                                0.752f, 0.045f, 0.1936f, 0.0484f, 0.753f, 0.049f, 0.941f, 0.092f);
        }
    }

    g_Game = new Game(g_Tip, g_pMediaCenterNewGameComp, g_pMediaCenterNewGameHuman, g_pMediaCenterExitGame);
    g_Game->LoadPrefs();

    if ((GetKeyState(VK_SHIFT) & 0xFFF8) != 0)
    {
        g_Prefs.m_width = DEFAULT_WIDTH;
        g_Prefs.m_windowX = 0x80000000;
        g_Prefs.m_windowY = 0x80000000;
        g_Prefs.m_height = DEFAULT_HEIGHT;
        g_Prefs.m_windowMaximized = false;
    }
    if ((g_Prefs.m_windowX == 0x80000000 || g_Prefs.m_windowY == 0x80000000) &&
        (GetSystemMetrics(SM_CXSCREEN) <= 800 || GetSystemMetrics(SM_CYSCREEN) <= 600))
        g_Prefs.m_windowMaximized = true;

    bool maximized = g_Prefs.m_windowMaximized;
    if (DXUTGetOverrideMediaCenter())
    {
        DXUTCreateWindow(GAME_NAME, 0, 0, 0, WindowDefaults::MediaCenterWidth, WindowDefaults::MediaCenterHeight, 0, 0);
        MONITORINFO mi;
        memset(&mi, 0, sizeof(mi));
        mi.cbSize = sizeof(mi);
        HWND monitorWindow = DXUTGetHWND();
        HWND mediaCenterWindow = FindWindowW(L"eHome Render Window", 0);
        if (mediaCenterWindow)
            monitorWindow = mediaCenterWindow;
        HMONITOR monitor = MonitorFromWindow(monitorWindow, MONITOR_DEFAULTTONEAREST);
        GetMonitorInfoW(monitor, &mi);
        WINDOWPLACEMENT placement;
        memset(&placement, 0, sizeof(placement));
        GetWindowPlacement(DXUTGetHWND(), &placement);
        placement.rcNormalPosition = mi.rcMonitor;
        placement.showCmd = SW_HIDE;
        SetWindowPlacement(DXUTGetHWND(), &placement);
        maximized = true;
    }
    else
    {
        DXUTAdjustRectToMonitor(g_Prefs.m_windowX, g_Prefs.m_windowY, g_Prefs.m_width, g_Prefs.m_height);
        DXUTCreateWindow(GAME_NAME, 0, 0, menu, g_Prefs.m_width, g_Prefs.m_height, g_Prefs.m_windowX,
                         g_Prefs.m_windowY);
    }
    ShowWindow(DXUTGetHWND(), maximized ? SW_SHOWMAXIMIZED : SW_SHOW);
    UpdateWindow(DXUTGetHWND());

    if (!CheckCommandLineArg(L"-nopreload") && !PreloadResources(gdiplusToken))
        return 0;

    if (DXUTGetOverrideMediaCenter())
    {
        RAWINPUTDEVICE rawInput;
        rawInput.usUsagePage = 0x0C;
        rawInput.usUsage = 0x01;
        rawInput.hwndTarget = DXUTGetHWND();
        rawInput.dwFlags = 0;
        if (!RegisterRawInputDevices(&rawInput, 1, sizeof(RAWINPUTDEVICE)))
        {
            DebugLog(L"Registering remote control input failed.\n");
            return 50;
        }
    }

    g_Game->InitSound();
    g_Game->SetPlaySound(g_Prefs.m_playSound);
    UINT adapterOrdinal = 0;
    DialogHelper::Init(GetModuleHandleW(0), DXUTGetHWND(), DXUTGetOverrideMediaCenter());
    if (DXUTGetOverrideMediaCenter())
        DialogHelper::InitMCE(L"Media");
    DXUTCheckIsPointingDeviceAbsolute();
    HMONITOR monitor = DXUT_MonitorFromWindow(DXUTGetHWND(), MONITOR_DEFAULTTOPRIMARY);
    DXUTGetAdapterOrdinalFromMonitor(monitor, &adapterOrdinal);

    long hr;
    if (DXUTGetOverrideMediaCenter())
        hr = DXUTCreateDevice(adapterOrdinal, 0, 0, IsDeviceAcceptable, ModifyDeviceSettings, 0);
    else
        hr = DXUTCreateDevice(adapterOrdinal, g_Prefs.m_width, g_Prefs.m_height, IsDeviceAcceptable,
                              ModifyDeviceSettings, 0);
    if (hr != 0)
    {
        if (g_Prefs.m_rendering >= 1)
        {
            g_Prefs.m_rendering = 1;
            g_Game->SavePrefs();
        }
        if (DXUTGetOverrideMediaCenter())
        {
            hr = DXUTCreateDevice(adapterOrdinal, 0, 0, IsDeviceAcceptable, ModifyDeviceSettings, 0);
        }
        else
        {
            if (hr == D3DERR_NOTAVAILABLE)
            {
                if (DXUTGetShowMsgBoxOnError())
                {
                    DialogHelper::ShowMessageBox(0, 0xFB, 1, MAKEINTRESOURCEW(0xFFFE), DXUTGetWindowTitle(), 0, true);
                }
                SetWindowPos(DXUTGetHWND(), 0, 0, 0, FALLBACK_WIDTH, FALLBACK_HEIGHT, SWP_NOMOVE | SWP_NOZORDER);
                ShowWindow(DXUTGetHWND(), SW_SHOWNORMAL);
                UpdateWindow(DXUTGetHWND());
            }
            hr = DXUTCreateDevice(adapterOrdinal, FALLBACK_WIDTH, FALLBACK_HEIGHT, IsDeviceAcceptable,
                                  ModifyDeviceSettings, 0);
        }
        if (hr == D3DERR_NOTAVAILABLE)
        {
            if (DXUTGetShowMsgBoxOnError())
            {
                DialogHelper::ShowMessageBox(0, 0xA8, 1, MAKEINTRESOURCEW(0xFFFE), DXUTGetWindowTitle(), 0, true);
            }
        }
    }

    if (hr >= 0)
    {
        bool loaded = false;
        Str loadGame = DXUTGetOverrideLoadGame();
        if (loadGame.length && !CheckCommandLineArg(L"-newgame"))
        {
            Str path = g_Game->GetUserDataDirectory(false);
            if (wcschr(loadGame.text, L'\\'))
            {
                path = loadGame;
            }
            else
            {
                if (path.length)
                    path += L"\\";
                path += loadGame;
            }
            if (g_Game->LoadFromFile(path))
                loaded = true;
        }

        CommonControllerThread* controllerThread =
            new CommonControllerThread(DXUTGetHWND(), DXUTGetOverrideMediaCenter(), 0);
        g_CommonControllerThread = controllerThread;
        if (controllerThread)
            controllerThread->Begin();

        bool askContinue = !loaded && AutoContinueExists() && !CheckCommandLineArg(L"-newgame") &&
                           DXUTGetOverrideLoadGame().length == 0;
        if (askContinue)
        {
            bool useAutoload = false;
            bool continueGame;
            if (g_Prefs.m_autoContinueSavedGame)
                continueGame = true;
            else
                continueGame = QueryContinueGame(&useAutoload);
            if (useAutoload)
            {
                g_Prefs.m_autoContinueSavedGame = true;
                g_Game->SavePrefs();
            }
            if (continueGame)
            {
                Str continueFile = g_Game->GetAutoContinueFileName(false);
                if (continueFile.length)
                {
                    if (g_Game->ResumeDefaultSave(continueFile))
                        loaded = true;
                    else
                        DeleteFileW(continueFile.text);
                }
            }
        }
        if (!loaded)
        {
            if (g_Prefs.m_playAsWhite)
                g_Game->BeginGame(true, false, true);
            else
                g_Game->BeginGame(false, true, true);
        }

        UpdateResignMenuItem();
        UpdateUndoMenuItem();
        UpdateRandomStyles();
        g_MediaCenterMenu = LoadMenuW(LoadLocalizedStringResources(), MAKEINTRESOURCEW(0xBD));
        if (DXUTGetOverrideMediaCenter())
            MakeMCEOwnerDrawn(GetSubMenu(g_MediaCenterMenu, 0));
        HMODULE module = GetModuleHandleW(0);
        HACCEL accelerators = LoadAcceleratorsW(
            LoadLocalizedStringResources() ? LoadLocalizedStringResources() : module, MAKEINTRESOURCEW(0xAD));
        if (!accelerators)
            DebugLog(L"Failed to load accelerators from resources.\n");
        fileMgr.DisableCache();
        DXUTMainLoop(accelerators);
        if (DXUTGetOverrideMediaCenter() && mouseHook)
            UnhookWindowsHookEx(mouseHook);
        ShowCursor(TRUE);
    }

    ExitAccessibility();
    DialogHelper::Cleanup();
    if (g_CommonControllerThread)
    {
        g_CommonControllerThread->End();
        delete g_CommonControllerThread;
    }
    g_CommonControllerThread = 0;
    delete g_Game;
    g_Game = 0;
    if (g_pMediaCenterNewGameComp)
    {
        g_pMediaCenterNewGameComp->OnDestroyDevice();
        g_pMediaCenterNewGameComp->OnLostDevice();
        delete g_pMediaCenterNewGameComp;
        g_pMediaCenterNewGameComp = 0;
    }
    if (g_pMediaCenterNewGameHuman)
    {
        g_pMediaCenterNewGameHuman->OnDestroyDevice();
        g_pMediaCenterNewGameHuman->OnLostDevice();
        delete g_pMediaCenterNewGameHuman;
        g_pMediaCenterNewGameHuman = 0;
    }
    if (g_pMediaCenterExitGame)
    {
        g_pMediaCenterExitGame->OnDestroyDevice();
        g_pMediaCenterExitGame->OnLostDevice();
        delete g_pMediaCenterExitGame;
        g_pMediaCenterExitGame = 0;
    }
    DXUTExitRandom();
    CoUninitialize();
    GdiplusShutdown(gdiplusToken);
    bool mediaCenter = DXUTGetOverrideMediaCenter();
    LaunchMediaCenter(mediaCenter);
    return DXUTGetExitCode();
}
