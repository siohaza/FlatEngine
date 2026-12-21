#include "chess_globals.h"
#include "atlex.h"
#include "dxut.h"
#include "dxutstate.h"
#include "dxut_ui.h"
#include "settingsdlg.h"
#include "managers.h"
#include "animationmgr.h"
#include "decal.h"
#include "texture.h"
#include "tip.h"
#include "button.h"
#include "game.h"
#include "gamestate.h"
#include "prefs.h"
#include "dialog.h"
#include "dxut_shared.h"
#include "array.h"
#include <d3dx9tex.h>
#include <objbase.h>
#include <oleauto.h>
#include <stdio.h>
#include <wchar.h>

extern CDXUTDialogResourceManager g_DialogResourceManager;
extern CD3DSettingsDlg g_SettingsDlg;
extern const int CHESS_MULTISAMPLE_QUALITY;
extern GamePrefs g_Prefs;
extern bool g_bDontShow;
INT_PTR CALLBACK DisplaySwitchToREFWarningProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

IDirect3DDevice9* __stdcall DXUTGetD3DDevice();
bool __stdcall DXUTGetShowMsgBoxOnError();
const wchar_t* __stdcall DXUTGetWindowTitle();
bool __stdcall DXUTGetOverrideNoExitConfirmation();
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
void __stdcall DXUTShutdown(int exitCode);
long __stdcall DXUTSetDeviceAntialias(bool enabled, bool* changed);
void __stdcall DXUTDisplaySwitchingToREFWarning();
bool __stdcall LaunchMediaCenter(bool mediaCenter);
extern "C" void __stdcall GdiplusShutdown(ULONG_PTR token);

namespace SharedDialogs
{
namespace ExitGame
{
int __stdcall Show(HWND hwnd, bool mediaCenter, bool* resign);
}
}

// FUNCTION: CHESS 0x010325a3
void __stdcall UpdateWindowPreferences()
{
    HWND hwnd = DXUTGetHWND();
    RECT clientRect;
    RECT windowRect;
    if (hwnd && GetClientRect(hwnd, &clientRect) && GetWindowRect(hwnd, &windowRect))
    {
        bool maximized = IsZoomed(DXUTGetHWND()) != 0;
        bool minimized = IsIconic(DXUTGetHWND()) != 0;
        g_Prefs.m_windowMaximized = maximized;
        int width = clientRect.right - clientRect.left;
        if (!maximized && !minimized)
        {
            g_Prefs.m_windowX = windowRect.left;
            g_Prefs.m_windowY = windowRect.top;
            g_Prefs.m_width = clientRect.right - clientRect.left;
            g_Prefs.m_height = clientRect.bottom - clientRect.top;
        }
        g_Tip.SetTipScale(static_cast<float>(static_cast<double>(width) / 800.0));
        if (g_Game)
            g_Game->SavePrefs();
    }
}

// FUNCTION: CHESS 0x010329d5
long __stdcall OnCreateDevice(IDirect3DDevice9* device, const D3DSURFACE_DESC* surfaceDesc, void* context)
{
    (void)surfaceDesc;
    (void)context;
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    double startTime = timer->GetAbsoluteTimeIgnoreStop();
    if (g_DialogResourceManager.OnCreateDevice(device) < 0)
        return E_FAIL;
    if (g_SettingsDlg.OnCreateDevice(device) < 0)
    {
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_MeshMgr.OnCreateDevice(device) < 0)
    {
        g_SettingsDlg.OnDestroyDevice();
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_AnimationMgr.OnCreateDevice(device) < 0)
    {
        g_MeshMgr.OnDestroyDevice();
        g_SettingsDlg.OnDestroyDevice();
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_DecalMgr.OnCreateDevice(device) < 0)
    {
        g_AnimationMgr.OnDestroyDevice();
        g_MeshMgr.OnDestroyDevice();
        g_SettingsDlg.OnDestroyDevice();
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_Tip.OnCreateDevice(device) < 0)
    {
        g_DecalMgr.OnDestroyDevice();
        g_AnimationMgr.OnDestroyDevice();
        g_MeshMgr.OnDestroyDevice();
        g_SettingsDlg.OnDestroyDevice();
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_pMediaCenterNewGameComp && g_pMediaCenterNewGameHuman && g_pMediaCenterExitGame &&
        (g_pMediaCenterNewGameComp->OnCreateDevice(device) < 0 ||
         g_pMediaCenterNewGameHuman->OnCreateDevice(device) < 0 || g_pMediaCenterExitGame->OnCreateDevice(device) < 0))
    {
        if (g_pMediaCenterExitGame)
            g_pMediaCenterExitGame->OnDestroyDevice();
        if (g_pMediaCenterNewGameHuman)
            g_pMediaCenterNewGameHuman->OnDestroyDevice();
        if (g_pMediaCenterNewGameComp)
            g_pMediaCenterNewGameComp->OnDestroyDevice();
        g_Tip.OnDestroyDevice();
        g_DecalMgr.OnDestroyDevice();
        g_AnimationMgr.OnDestroyDevice();
        g_MeshMgr.OnDestroyDevice();
        g_SettingsDlg.OnDestroyDevice();
        g_DialogResourceManager.OnDestroyDevice();
        return E_FAIL;
    }
    if (g_EnvTexturePieces.OnCreateDevice(device) < 0)
        DebugLog(L"EnvTexturePieces failed OnCreateDevice.");
    if (g_EnvTextureTrim.OnCreateDevice(device) < 0)
        DebugLog(L"EnvTextureTrim failed OnCreateDevice.");
    timer = DXUTGetGlobalTimer();
    double elapsed = timer->GetAbsoluteTimeIgnoreStop() - startTime;
    DebugLog(L"OnCreateDevice finished in %f seconds.\n", elapsed);
    return 0;
}

// FUNCTION: CHESS 0x01032c23
void __stdcall OnLostDevice(void* context)
{
    (void)context;
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    double startTime = timer->GetAbsoluteTimeIgnoreStop();
    g_DialogResourceManager.OnLostDevice();
    g_SettingsDlg.OnLostDevice();
    g_MeshMgr.OnLostDevice();

    g_DecalMgr.OnLostDevice();
    g_Tip.OnLostDevice();
    if (g_pMediaCenterNewGameComp)
        g_pMediaCenterNewGameComp->OnLostDevice();
    if (g_pMediaCenterNewGameHuman)
        g_pMediaCenterNewGameHuman->OnLostDevice();
    if (g_pMediaCenterExitGame)
        g_pMediaCenterExitGame->OnLostDevice();
    if (g_ReflTexture)
    {
        g_ReflTexture->Release();
        g_ReflTexture = 0;
    }
    if (g_RenderTargetAA)
    {
        g_RenderTargetAA->Release();
        g_RenderTargetAA = 0;
    }
    timer = DXUTGetGlobalTimer();
    double elapsed = timer->GetAbsoluteTimeIgnoreStop() - startTime;
    DebugLog(L"OnLostDevice finished in %f seconds.\n", elapsed);
}

// FUNCTION: CHESS 0x01032cf9
void __stdcall OnDestroyDevice(void* context)
{
    (void)context;
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    double startTime = timer->GetAbsoluteTimeIgnoreStop();
    g_DialogResourceManager.OnDestroyDevice();
    g_SettingsDlg.OnDestroyDevice();
    g_MeshMgr.OnDestroyDevice();
    g_AnimationMgr.OnDestroyDevice();
    g_DecalMgr.OnDestroyDevice();
    g_EnvTexturePieces.OnDestroyDevice();
    g_EnvTextureTrim.OnDestroyDevice();
    g_Tip.OnDestroyDevice();
    if (g_pMediaCenterNewGameComp)
        g_pMediaCenterNewGameComp->OnDestroyDevice();
    if (g_pMediaCenterNewGameHuman)
        g_pMediaCenterNewGameHuman->OnDestroyDevice();
    if (g_pMediaCenterExitGame)
        g_pMediaCenterExitGame->OnDestroyDevice();
    timer = DXUTGetGlobalTimer();
    double elapsed = timer->GetAbsoluteTimeIgnoreStop() - startTime;
    DebugLog(L"OnDestroyDevice finished in %f seconds.\n", elapsed);
}

// FUNCTION: CHESS 0x01032de5
void __stdcall SetRendering(HWND hDlg, int control)
{
    HWND controlHwnd = GetDlgItem(hDlg, 1031);
    if (!controlHwnd)
        return;
    const int selected = control < 0 ? static_cast<int>(SendMessageW(controlHwnd, WM_USER, 0, 0)) : control;
    for (int quality = 1; quality <= 5; ++quality)
        CheckDlgButton(hDlg, 1065 - quality, selected == quality ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hDlg, 1017, selected ? BST_UNCHECKED : BST_CHECKED);
    EnableWindow(GetDlgItem(hDlg, 1014), selected != 0);
    if (!DXUTGetOverrideMediaCenter())
        EnableWindow(GetDlgItem(hDlg, 1019), selected != 0);
}

// FUNCTION: CHESS 0x01033108
bool __stdcall PreloadResources(ULONG_PTR shutdownToken)
{
    HWND hwnd = DXUTGetHWND();
    HMENU menu = GetMenu(hwnd);
    EnableMenuItem(menu, 0x800B, MF_GRAYED);
    EnableMenuItem(menu, 0x8007, MF_GRAYED);
    EnableMenuItem(menu, 0x8003, MF_GRAYED);
    EnableMenuItem(menu, 0x8004, MF_GRAYED);
    EnableMenuItem(menu, 0x8009, MF_GRAYED);
    EnableMenuItem(menu, 0x8008, MF_GRAYED);
    EnableMenuItem(menu, 0x800A, MF_GRAYED);
    DllFileMgr* fileMgr = Singleton<DllFileMgr>::s_Singleton;
    fileMgr->StartPreloadingResources();
    bool finished = fileMgr->IsPreloadFinished(100);
    for (;;)
    {
        if (finished)
        {
            EnableMenuItem(menu, 0x8003, MF_ENABLED);
            EnableMenuItem(menu, 0x8004, MF_ENABLED);
            EnableMenuItem(menu, 0x8009, MF_ENABLED);
            EnableMenuItem(menu, 0x8008, MF_ENABLED);
            EnableMenuItem(menu, 0x800A, MF_ENABLED);
            return true;
        }
        MSG msg;
        if (!PeekMessageW(&msg, 0, 0, 0, 0))
        {
            finished = fileMgr->IsPreloadFinished(100);
            continue;
        }
        if (!GetMessageW(&msg, 0, 0, 0))
            break;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    fileMgr->KillPreload();
    if (g_Game)
        delete g_Game;
    g_Game = 0;
    DXUTExitRandom();
    CoUninitialize();
    GdiplusShutdown(shutdownToken);
    LaunchMediaCenter(DXUTGetOverrideMediaCenter());
    return false;
}

// FUNCTION: CHESS 0x01035b7d
void __stdcall DXUTDisplaySwitchingToREFWarning()
{
    if (!DXUTGetShowMsgBoxOnError() || !g_Prefs.m_displayRefWarning)
        return;
    TASKDIALOGCONFIG config;
    memset(&config, 0, sizeof(config));
    config.cbSize = sizeof(config);
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION;
    config.pszWindowTitle = DXUTGetWindowTitle();
    config.pszMainInstruction = MAKEINTRESOURCEW(1100);
    config.pszExpandedInformation = MAKEINTRESOURCEW(1101);
    config.pszMainIcon = MAKEINTRESOURCEW(0xFFFF);
    TASKDIALOG_BUTTON buttons[2];
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(1102);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(1103);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = 1;
    unsigned int results[2];
    results[0] = 1;
    results[1] = 2;
    int result;
    if (DXUTGetOverrideMediaCenter())
    {
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x130), DXUTGetHWND(), DisplaySwitchToREFWarningProc, 0,
                                            true, 0x446, 0);
    }
    else
    {
        result = DialogHelper::ShowDialog(&config, 0x12F, results, 2, 0, &g_bDontShow);
    }
    if (g_bDontShow)
    {
        g_Prefs.m_displayRefWarning = false;
        if (g_Game)
            g_Game->SavePrefs();
    }
    if (result == 2)
        DXUTShutdown(1);
}

static int StringCchLengthWInternal(unsigned int cch, unsigned int* length, const wchar_t* source, unsigned int max)
{
    if (!cch || cch > max)
    {
        if (length)
            *length = 0;
        return E_INVALIDARG;
    }
    if (length)
    {
        unsigned int remaining = cch;
        const wchar_t* p = source;
        while (remaining && *p)
        {
            ++p;
            --remaining;
        }
        if (remaining)
        {
            *length = cch - remaining;
            return S_OK;
        }
        *length = 0;
        return E_INVALIDARG;
    }
    return S_OK;
}

// FUNCTION: CHESS 0x01035c7a
long __stdcall StringCchCatW(wchar_t* dest, unsigned int cchDest, const wchar_t* src)
{
    unsigned int length = 0;
    long result = StringCchLengthWInternal(cchDest, &length, dest, 0x7FFFFFFF);
    if (result < 0)
        return result;
    unsigned int remaining = cchDest - length;
    wchar_t* out = dest + length;
    if (remaining == 0)
    {
        out -= 1;
        result = -2147024774;
    }
    else
    {
        result = 0;
        for (;;)
        {
            if (!remaining)
                break;
            wchar_t ch = *src;
            if (!ch)
                break;
            *out++ = ch;
            ++src;
            --remaining;
        }
        if (!remaining)
        {
            --out;
            result = -2147024774;
        }
    }
    *out = 0;
    return result;
}

// FUNCTION: CHESS 0x01035ceb
long __stdcall ShowHelp()
{
    HWND owner = DXUTGetHWND();
    if (!IsWindowEnabled(owner))
        return S_FALSE;
    int result = MessageBoxW(owner,
                             L"Select a piece, then select its destination. White moves first.\n\n"
                             L"Protect your king. If your king is in check, your next move must get it out of "
                             L"check. Checkmate your opponent by leaving their king in check with no legal escape.\n\n"
                             L"Hold the right mouse button and drag to rotate the board.",
                             L"Chess Titans Help", MB_OK | MB_ICONINFORMATION);
    return result ? S_OK : E_FAIL;
}

// FUNCTION: CHESS 0x01035d96
bool __stdcall SaveScreenshotToMemory(unsigned int width, unsigned int height, Array<unsigned char>& data,
                                      const wchar_t* fileName)
{
    (void)fileName;
    bool result = false;
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    IDirect3DSurface9* backBuffer = 0;
    if (device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer) < 0)
        return false;
    D3DSURFACE_DESC* surfaceDesc = const_cast<D3DSURFACE_DESC*>(DXUTGetBackBufferSurfaceDesc());
    D3DFORMAT format = surfaceDesc->Format;
    IDirect3DTexture9* texture = 0;
    HRESULT hr = device->CreateTexture(width, height, 1, 1, format, D3DPOOL_DEFAULT, &texture, 0);
    if (hr < 0)
    {
        if (hr != -2005532292)
        {
            unsigned int texW = 1;
            unsigned int texH = 1;
            while (texW < width)
                texW <<= 1;
            while (texH < height)
                texH += texH;
            hr = device->CreateTexture(texW, texH, 1, 1, format, D3DPOOL_DEFAULT, &texture, 0);
        }
        if (hr < 0)
        {
            backBuffer->Release();
            return false;
        }
    }
    IDirect3DSurface9* textureSurface = 0;
    texture->GetSurfaceLevel(0, &textureSurface);
    if (textureSurface)
    {
        width = DXUTGetBackBufferSurfaceDesc()->Width;
        RECT rc = {0, 0, static_cast<LONG>(width), static_cast<LONG>(DXUTGetBackBufferSurfaceDesc()->Height)};
        if (device->StretchRect(backBuffer, &rc, textureSurface, 0, D3DTEXF_LINEAR) < 0)
        {
            textureSurface->Release();
        }
        else
        {
            LPD3DXBUFFER buffer = 0;
            if (D3DXSaveSurfaceToFileInMemory(&buffer, D3DXIFF_PNG, textureSurface, 0, 0) >= 0)
            {
                data.count = 0;
                data.FreeExtra();
                unsigned int size = buffer->GetBufferSize();
                if (size)
                {
                    data.Reserve(size);
                    data.count = size;
                    memcpy(data.data, buffer->GetBufferPointer(), size);
                }
                buffer->Release();
                result = true;
            }
            textureSurface->Release();
        }
    }
    if (texture)
        texture->Release();
    backBuffer->Release();
    return result;
}

// FUNCTION: CHESS 0x01035f21
bool __stdcall QueryExitGame()
{
    if (!g_Game || !g_Game->IsGameResignable() || DXUTGetOverrideNoExitConfirmation())
        return true;

    int choice = 1;
    if (!g_Prefs.m_autoSaveGame)
    {
        DXUTPause(true, true);
        bool remember = false;
        choice = SharedDialogs::ExitGame::Show(DXUTGetHWND(), DXUTGetOverrideMediaCenter(), &remember);
        DXUTPause(false, false);
        if (remember && choice == 1)
        {
            g_Prefs.m_autoSaveGame = true;
            g_Game->SavePrefs();
        }
    }
    if (choice == 1)
    {
        Str fileName = g_Game->GetAutoContinueFileName(true);
        if (fileName.length)
        {
            Array<unsigned char> thumbnail;
            thumbnail.SetAt(0, 0);
            SaveScreenshotToMemory(0x100, 0xC0, thumbnail, L"Media\\RGMH_Thumbnail_Chess.png");
            g_Game->SaveToFile(fileName, thumbnail.count ? &thumbnail : 0);
        }
    }
    else if (choice == 2)
    {
        g_Game->DiscardDefaultSave();
        g_Game->AddLoss();
    }
    else
    {
        return false;
    }
    return true;
}

// FUNCTION: CHESS 0x01036058
bool __stdcall ModifyDeviceSettings(DXUTDeviceSettings* settings, const D3DCAPS9* caps, void* context)
{
    (void)caps;
    (void)context;
    if (g_pendingReferenceDeviceWarning)
    {
        bool ref = settings->DeviceType == D3DDEVTYPE_REF;
        g_pendingReferenceDeviceWarning = false;
        if (ref)
            DXUTDisplaySwitchingToREFWarning();
    }
    if (g_pendingReferenceDeviceError)
    {
        bool ref = settings->DeviceType == D3DDEVTYPE_REF;
        g_pendingReferenceDeviceError = false;
        if (ref)
            DialogHelper::ShowMessageBox(0x12E, 0x81, 1, MAKEINTRESOURCEW(0xFFFF), 0, 0, true);
    }
    if (settings->DeviceType == D3DDEVTYPE_SW || g_Prefs.m_rendering < 5)
    {
        settings->MultiSampleType = D3DMULTISAMPLE_NONE;
        settings->MultiSampleQuality = 0;
        return true;
    }
    settings->MultiSampleType = static_cast<D3DMULTISAMPLE_TYPE>(1);
    settings->Flags &= ~1u;
    settings->MultiSampleQuality = CHESS_MULTISAMPLE_QUALITY;
    return true;
}
