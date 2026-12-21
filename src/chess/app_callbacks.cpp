#include "chess_globals.h"
#include "dxut.h"
#include "dxutstate.h"
#include "dxut_ui.h"
#include "settingsdlg.h"
#include "accessible.h"
#include "game.h"
#include "gamestate.h"
#include "camera.h"
#include "managers.h"
#include "animationmgr.h"
#include "decal.h"
#include "texture.h"
#include "button.h"
#include "tip.h"
#include "prefs.h"
#include "dialog.h"
#include <d3d9.h>
#include <d3dx9math.h>
#include <math.h>

extern CDXUTDialogResourceManager g_DialogResourceManager;
extern CD3DSettingsDlg g_SettingsDlg;
extern GamePrefs g_Prefs;
extern bool g_bDontShow;
extern HMENU g_MediaCenterMenu;
extern COLORREF g_MCEBackground;
extern bool g_IsSceneChanged;
extern int g_AccTileWidth;
extern int g_AccTileHeight;

IDirect3DDevice9* __stdcall DXUTGetD3DDevice();
int __stdcall DXUTGetDeviceAntialias();
bool __stdcall DXUTGetIsPointingDeviceAbsolute();
bool __stdcall DXUTIsFirstFrameRendered();
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
void __stdcall ShowPopupMenu(UINT uFlags, int x, int y);
void __stdcall UpdateResignMenuItem();
void __stdcall UpdateUndoMenuItem();
void __stdcall UpdateRandomStyles();
bool __stdcall QueryChangedOptions();
bool __stdcall QueryNewGame(bool newGameCommand);
void __stdcall QueryInitialDifficulty();
void __stdcall EatUserInputMessages(bool first, bool second);
void __stdcall ShowAbout();
void __stdcall FakeKeyPress(HWND hWnd, unsigned short key, bool alt, bool ctrl, bool shift, int extraInfo);

// FUNCTION: CHESS 0x0103343d
void __stdcall SetupMatrices(IDirect3DDevice9* device, bool flat)
{
    device->SetRenderState(D3DRS_LIGHTING, FALSE);
    device->SetRenderState(D3DRS_ZENABLE, TRUE);
    if (flat)
    {
        D3DXVECTOR3 eye(0.0f, 10.0f, 0.0f);
        D3DXVECTOR3 at(0.0f, 0.0f, 0.0f);
        D3DXVECTOR3 up(0.0f, 0.0f, g_Game->IsFlatFlipped() ? 1.0f : -1.0f);
        D3DXMatrixLookAtRH(&g_ViewMatrix, &eye, &at, &up);
    }
    else
    {
        float cosAltitude = cosf(g_CameraAltitude);
        float cosAzimuth = cosf(g_CameraAzimuth);
        D3DXVECTOR3 eye(cosAzimuth * cosAltitude * g_CameraDistance, sinf(g_CameraAltitude) * g_CameraDistance,
                        -sinf(g_CameraAzimuth) * cosAltitude * g_CameraDistance);
        D3DXVECTOR3 at(0.0f, 0.0f, 0.0f);
        D3DXVECTOR3 up(0.0f, 1.0f, 0.0f);
        D3DXMatrixLookAtRH(&g_ViewMatrix, &eye, &at, &up);
    }
    float width = static_cast<float>(DXUTGetBackBufferSurfaceDesc()->Width);
    float height = static_cast<float>(DXUTGetBackBufferSurfaceDesc()->Height);
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        width = static_cast<float>(rect.right - rect.left);
        height = static_cast<float>(rect.bottom - rect.top);
    }
    if (flat)
    {
        const float nearPlane = 0.1f;
        const float farPlane = 20.0f;
        float used;
        if (height >= width)
        {
            float h = height / width * 55.0f;
            D3DXMatrixOrthoRH(&g_ProjectionMatrix, 55.0f, h, nearPlane, farPlane);
            used = width;
        }
        else
        {
            float w = width / height * 55.0f;
            D3DXMatrixOrthoRH(&g_ProjectionMatrix, w, 55.0f, nearPlane, farPlane);
            used = height;
        }
        int tile = static_cast<int>(used / 55.0f * 5.0f);
        g_AccTileWidth = tile;
        g_AccTileHeight = tile;
    }
    else
    {
        float halfFov = g_FOV * 0.01745329238474369f * 0.5f;
        float tanHalf = tanf(halfFov);
        float heightFov = tanHalf + tanHalf;
        float aspect = width / height;
        float used;
        if (height >= width)
        {
            float w = heightFov / aspect;
            D3DXMatrixPerspectiveRH(&g_ProjectionMatrix, heightFov, w, 1.0f, 500.0f);
            used = width;
        }
        else
        {
            float h = aspect * heightFov;
            D3DXMatrixPerspectiveRH(&g_ProjectionMatrix, h, heightFov, 1.0f, 500.0f);
            used = height;
        }
        float tile = used / (g_CameraDistance * heightFov) * 5.0f;
        g_AccTileWidth = static_cast<int>(0.699999988079071f * tile);
        g_AccTileHeight = static_cast<int>(tile * 0.550000011920929f);
    }
}

// FUNCTION: CHESS 0x01033731
long __stdcall OnResetDevice(IDirect3DDevice9* device, const D3DSURFACE_DESC* surfaceDesc, void* context)
{
    (void)context;
    double startTime = DXUTGetGlobalTimer()->GetAbsoluteTimeIgnoreStop();
    if (g_DialogResourceManager.OnResetDevice() < 0 || g_SettingsDlg.OnResetDevice() < 0)
        return E_FAIL;
    if (g_MeshMgr.OnResetDevice(device) < 0)
        return E_FAIL;
    if (g_AnimationMgr.OnResetDevice(device) < 0)
        return E_FAIL;
    if (g_DecalMgr.OnResetDevice(device) < 0)
        return E_FAIL;
    if (g_Tip.OnResetDevice(device) < 0)
        return E_FAIL;
    if (g_pMediaCenterNewGameComp)
    {
        if (g_pMediaCenterNewGameHuman && g_pMediaCenterExitGame &&
            (g_pMediaCenterNewGameComp->OnResetDevice(device) < 0 ||
             g_pMediaCenterNewGameHuman->OnResetDevice(device) < 0 ||
             g_pMediaCenterExitGame->OnResetDevice(device) < 0))
            return E_FAIL;
    }
    DXUTDeviceSettings settings = DXUTGetDeviceSettings();
    if (g_Prefs.m_rendering >= 3 && settings.DeviceType != D3DDEVTYPE_SW)
    {
        if (device->CreateTexture(surfaceDesc->Width, surfaceDesc->Height, 1, 1, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT,
                                  &g_ReflTexture, 0) < 0)
        {
            DebugLog(L"");
        }
        if (g_ReflTexture && DXUTGetDeviceAntialias())
        {
            if (device->CreateRenderTarget(surfaceDesc->Width, surfaceDesc->Height, D3DFMT_A8R8G8B8,
                                           surfaceDesc->MultiSampleType, surfaceDesc->MultiSampleQuality, FALSE,
                                           &g_RenderTargetAA, 0) < 0)
            {
                if (g_ReflTexture)
                {
                    g_ReflTexture->Release();
                    g_ReflTexture = 0;
                }
                DebugLog(L"");
            }
        }
    }
    DXUTGetGlobalTimer()->GetAbsoluteTimeIgnoreStop();
    g_ForceSceneChange = true;
    (void)startTime;
    return 0;
}

// FUNCTION: CHESS 0x010338e0
void __stdcall OnFrameMove(double time, float elapsed, void* context)
{
    (void)time;
    (void)context;
    if (g_Prefs.m_difficulty == -1 && DXUTIsFirstFrameRendered())
    {
        g_Prefs.m_difficulty = 2;
        QueryInitialDifficulty();
        g_Game->SavePrefs();
        if (g_Prefs.m_playAsWhite)
            g_Game->BeginGame(true, false, true);
        else
            g_Game->BeginGame(false, true, true);
    }
    if (g_bPendingIntroductionTip)
    {
        if (DXUTIsFirstFrameRendered())
        {
            g_bPendingIntroductionTip = false;
            if (!g_Prefs.m_tipHowToPlay)
            {
                Str title(0x72);
                Str text(0xCC);
                g_Game->ShowTip(TIP_BUBBLE_BLUE, title, text, 86400.0f);
                g_Prefs.m_tipHowToPlay = true;
                g_Game->SavePrefs();
            }
        }
    }
    if (!g_Prefs.m_tipRotationFeature && !DXUTGetOverrideMediaCenter() && g_Prefs.m_rendering >= 1)
    {
        DXUTDeviceSettings settings = DXUTGetDeviceSettings();
        int boards = g_Game->m_state.GetBoardCount();
        if (settings.DeviceType != D3DDEVTYPE_SW &&
            ((g_Game->IsWhitePlayerHuman() && boards - 1 > 5) || boards - 1 > 6))
        {
            Str title(0x76);
            Str text(0xCD);
            g_Game->ShowTip(TIP_BUBBLE_BLUE, title, text, 30.0f);
            g_Prefs.m_tipRotationFeature = true;
            g_Game->SavePrefs();
        }
    }
    g_IsSceneChanged = g_Tip.OnFrameMove(elapsed);
    float azimuth = 0.0f;
    float altitude = 0.0f;
    if (g_Game->m_camera.UpdateCameraPosition(elapsed, &azimuth, &altitude) &&
        (azimuth != g_CameraAzimuth || altitude != g_CameraAltitude))
    {
        g_IsSceneChanged = true;
        g_CameraAzimuth = azimuth;
        g_CameraAltitude = altitude;
    }
    g_Game->ProcessRestart();
    g_Game->ProcessGameOver();
    if (g_Game->OnFrameMove(g_AnimationMgr, elapsed))
        g_IsSceneChanged = true;
    UpdateResignMenuItem();
    UpdateUndoMenuItem();
    if (g_ForceSceneChange)
    {
        g_ForceSceneChange = false;
        g_IsSceneChanged = true;
    }
}

// FUNCTION: CHESS 0x01033bf8
void __stdcall OnFrameRender(IDirect3DDevice9* device, double time, float elapsed, void* context)
{
    (void)time;
    (void)elapsed;
    (void)context;
    if (g_SettingsDlg.m_dialogVisible)
    {
        g_SettingsDlg.OnRender(elapsed);
        return;
    }
    DXUTDeviceSettings settings = DXUTGetDeviceSettings();
    bool software = settings.DeviceType == D3DDEVTYPE_SW;
    g_DecalMgr.ChangeQuickMode(device, software);
    bool reflection = g_Prefs.m_rendering >= 3;
    if (g_Prefs.m_rendering < 1)
        reflection = false;
    if (software)
        reflection = false;
    if (!g_ReflTexture)
        reflection = false;
    bool useAA = false;
    if (reflection)
    {
        useAA = true;
        if (!g_RenderTargetAA)
            useAA = false;
    }
    bool envPieces = g_Prefs.m_rendering >= 4;
    bool envTrim = g_Prefs.m_rendering >= 4;
    if (g_Prefs.m_rendering < 1)
    {
        envTrim = false;
        envPieces = false;
    }
    if (software)
    {
        envTrim = false;
        envPieces = false;
    }
    if (!g_EnvTexturePieces.GetTexture())
        envPieces = false;
    if (!g_EnvTextureTrim.GetTexture())
        envTrim = false;
    bool flat = g_Prefs.m_rendering < 1;
    if (software)
        flat = true;

    Str meshPath(g_Prefs.m_rendering < 2 ? L"Media\\MeshesLow" : L"Media\\MeshesHigh");
    g_MeshMgr.ChangeMeshSetPath(device, meshPath);

    if (g_Prefs.m_pieceStyle == 0)
    {
        Str shader(L"Media\\Shaders\\MeshPorcelain.fx");
        g_MeshMgr.ChangeShaderFile(device, shader);
    }
    else if (g_Prefs.m_pieceStyle == 1)
    {
        Str shader(L"Media\\Shaders\\MeshGlass.fx");
        g_MeshMgr.ChangeShaderFile(device, shader);
    }
    else if (g_Prefs.m_pieceStyle == 2)
    {
        Str shader(L"Media\\Shaders\\MeshWood.fx");
        g_MeshMgr.ChangeShaderFile(device, shader);
    }

    if (g_Prefs.m_pieceStyle == 0)
    {
        Str env(L"Media\\Environments\\Checker.dds");
        g_EnvTexturePieces.ChangeFileName(device, env);
    }
    else if (g_Prefs.m_pieceStyle == 1)
    {
        Str env(L"Media\\Environments\\Frosted.dds");
        g_EnvTexturePieces.ChangeFileName(device, env);
    }
    else if (g_Prefs.m_pieceStyle == 2)
    {
        Str env(L"Media\\Environments\\Checker.dds");
        g_EnvTexturePieces.ChangeFileName(device, env);
    }

    if (g_Prefs.m_pieceStyle == 1)
    {
        const wchar_t* whitePieces[] = {L"WhitePawn", L"WhiteKnight", L"WhiteBishop",
                                        L"WhiteRook", L"WhiteQueen",  L"WhiteKing"};
        for (int i = 0; i < 6; ++i)
        {
            Str file(L"Media\\GlassLight.dds");
            Str name(whitePieces[i]);
            g_MeshMgr.ChangeTextureFile(device, name, file);
        }
        const wchar_t* blackPieces[] = {L"BlackPawn", L"BlackKnight", L"BlackBishop",
                                        L"BlackRook", L"BlackQueen",  L"BlackKing"};
        for (int i = 0; i < 6; ++i)
        {
            Str file(L"Media\\GlassDark.dds");
            Str name(blackPieces[i]);
            g_MeshMgr.ChangeTextureFile(device, name, file);
        }
    }
    else if (g_Prefs.m_pieceStyle == 2)
    {
        const wchar_t* whitePieces[] = {L"WhitePawn", L"WhiteKnight", L"WhiteBishop",
                                        L"WhiteRook", L"WhiteQueen",  L"WhiteKing"};
        for (int i = 0; i < 6; ++i)
        {
            Str file(L"Media\\WoodLight.dds");
            Str name(whitePieces[i]);
            g_MeshMgr.ChangeTextureFile(device, name, file);
        }
        const wchar_t* blackPieces[] = {L"BlackPawn", L"BlackKnight", L"BlackBishop",
                                        L"BlackRook", L"BlackQueen",  L"BlackKing"};
        for (int i = 0; i < 6; ++i)
        {
            Str file(L"Media\\WoodDark.dds");
            Str name(blackPieces[i]);
            g_MeshMgr.ChangeTextureFile(device, name, file);
        }
    }

    if (g_Prefs.m_boardStyle == 0)
    {
        Str file(L"Media\\BoardPorcelain.dds");
        Str name(L"ChessBoard");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 1)
    {
        Str file(L"Media\\BoardMarble.dds");
        Str name(L"ChessBoard");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 2)
    {
        Str file(L"Media\\BoardWood.dds");
        Str name(L"ChessBoard");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }

    if (g_Prefs.m_boardStyle == 0)
    {
        Str file(L"Media\\TablePorcelain.dds");
        Str name(L"ChessTable");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 1)
    {
        Str file(L"Media\\TableMarble.dds");
        Str name(L"ChessTable");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 2)
    {
        Str file(L"Media\\TableWood.dds");
        Str name(L"ChessTable");
        g_MeshMgr.ChangeTextureFile(device, name, file);
    }

    if (g_Prefs.m_boardStyle == 0)
    {
        Str file(L"Media\\BackPorcelain.dds");
        Str name(L"Background");
        g_DecalMgr.ChangeSheetFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 1)
    {
        Str file(L"Media\\BackMarble.dds");
        Str name(L"Background");
        g_DecalMgr.ChangeSheetFile(device, name, file);
    }
    else if (g_Prefs.m_boardStyle == 2)
    {
        Str file(L"Media\\BackWood.dds");
        Str name(L"Background");
        g_DecalMgr.ChangeSheetFile(device, name, file);
    }

    SetupMatrices(device, flat);
    g_Game->OnFramePreRender(device);

    if (reflection)
    {
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
        IDirect3DSurface9* surface = 0;
        if (g_ReflTexture->GetSurfaceLevel(0, &surface) >= 0)
        {
            HRESULT hr = device->SetRenderTarget(0, useAA ? g_RenderTargetAA : surface);
            if (hr >= 0)
            {
                device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
                if (device->BeginScene() >= 0)
                {
                    for (int i = 0; i < 2; ++i)
                    {
                        g_Game->RenderPieces(device, g_MeshMgr, g_AnimationMgr, g_DecalMgr, g_EnvTexturePieces,
                                             g_ViewMatrix, g_ProjectionMatrix, false, true, envPieces, false, i != 0,
                                             false);
                    }
                    if (device->EndScene() >= 0 && useAA)
                        device->StretchRect(g_RenderTargetAA, 0, surface, 0, D3DTEXF_NONE);
                }
            }
            if (surface)
                surface->Release();
        }
    }

    device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    IDirect3DSurface9* backBuffer = 0;
    if (device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer) >= 0)
    {
        if (device->SetRenderTarget(0, backBuffer) >= 0)
        {
            device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
            if (device->BeginScene() >= 0)
            {
                DecalVertex vertices[4] = {{-1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f},
                                           {1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f},
                                           {-1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f},
                                           {1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
                Str background(L"Background");
                g_DecalMgr.AddQuad(background, vertices[0], vertices[1], vertices[2], vertices[3]);
                g_DecalMgr.OnFrameRender(device, g_ViewMatrix, g_ProjectionMatrix, true);
                g_Game->OnFrameRenderDecal(g_DecalMgr);
                g_Game->RenderPieces(device, g_MeshMgr, g_AnimationMgr, g_DecalMgr, g_EnvTexturePieces, g_ViewMatrix,
                                     g_ProjectionMatrix, true, false, envPieces, flat, false, false);
                g_Game->RenderBoard(device, g_MeshMgr, g_AnimationMgr, g_DecalMgr, g_EnvTextureTrim, g_ReflTexture,
                                    g_ViewMatrix, g_ProjectionMatrix, envTrim, reflection, flat);
                g_DecalMgr.OnFrameRender(device, g_ViewMatrix, g_ProjectionMatrix, false);
                if (flat)
                {
                    g_Game->RenderPieces(device, g_MeshMgr, g_AnimationMgr, g_DecalMgr, g_EnvTexturePieces,
                                         g_ViewMatrix, g_ProjectionMatrix, true, false, envPieces, flat, false, true);
                    g_DecalMgr.OnFrameRender(device, g_ViewMatrix, g_ProjectionMatrix, false);
                }
                for (int i = 0; i < 2; ++i)
                {
                    g_Game->RenderPieces(device, g_MeshMgr, g_AnimationMgr, g_DecalMgr, g_EnvTexturePieces,
                                         g_ViewMatrix, g_ProjectionMatrix, false, false, envPieces, flat, i != 0,
                                         false);
                }
                g_DecalMgr.OnFrameRender(device, g_ViewMatrix, g_ProjectionMatrix, true);
                g_Game->OnFrameRenderText(device, g_DecalMgr);
                device->EndScene();
            }
        }
        if (backBuffer)
            backBuffer->Release();
    }
}

// FUNCTION: CHESS 0x01035650
void __stdcall KeyboardProc(unsigned int key, bool down, bool alt, void* context)
{
    (void)context;
    if (down && key == 93)
    {
        RECT rect;
        GetClientRect(DXUTGetHWND(), &rect);
        POINT point;
        point.x = (rect.right + rect.left) / 2;
        point.y = (rect.bottom + rect.top) / 2;
        ClientToScreen(DXUTGetHWND(), &point);
        ShowPopupMenu(0x1414, point.x, point.y);
    }
    bool flat;
    if (g_Prefs.m_rendering < 1 || DXUTGetDeviceSettings().DeviceType == D3DDEVTYPE_SW)
        flat = g_Game->IsFlatFlipped();
    else
        flat = !g_Game->m_camera.m_whiteSide;
    g_Game->KeyboardProc(key, down, alt, flat);
}

static int s_mouseX;
static int s_mouseY;
static POINT s_mouseCenter;
static int s_mouseAccumX;
static int s_mouseAccumY;
static int s_mousePreviousX;
static int s_mousePreviousY;
static int s_mouseDeltaX;
static int s_mouseDeltaY;
static bool s_mouseWasDown;

// FUNCTION: CHESS 0x01035723
void __stdcall MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y, void* context)
{
    (void)context;
    if (DXUTGetOverrideMediaCenter() && right)
        return;
    if (g_IgnoreNextMouse > 0)
    {
        --g_IgnoreNextMouse;
        return;
    }
    bool moved = false;
    bool absolute = DXUTGetIsPointingDeviceAbsolute();
    if (g_CursorHidden)
    {
        if (!middle && !right && !absolute)
        {
            POINT point;
            point.x = s_mouseX;
            point.y = s_mouseY;
            if (IsRTL())
            {
                int width = 0;
                RECT rect;
                if (GetClientRect(DXUTGetHWND(), &rect))
                    width = rect.right - rect.left;
                point.x = width - point.x;
            }
            MapWindowPoints(DXUTGetHWND(), 0, &point, 1);
            SetCursorPos(point.x, point.y);
            ShowCursor(TRUE);
            g_CursorHidden = false;
        }
    }
    else
    {
        g_Game->MouseProc(left, right, middle, x1, x2, unused, x, y, g_ViewMatrix, g_ProjectionMatrix);
        bool highQuality = true;
        if (g_Prefs.m_rendering >= 1)
        {
            DXUTDeviceSettings settings = DXUTGetDeviceSettings();
            if (settings.DeviceType != D3DDEVTYPE_SW)
                highQuality = false;
        }
        if ((middle || right) && !highQuality && !absolute)
        {
            ShowCursor(FALSE);
            s_mouseX = x;
            s_mouseY = y;
            g_CursorHidden = true;
            RECT rect;
            GetClientRect(DXUTGetHWND(), &rect);
            s_mouseCenter.y = (rect.bottom - rect.top) / 2;
            s_mouseCenter.x = (rect.right - rect.left) / 2;
            POINT point = s_mouseCenter;
            ClientToScreen(DXUTGetHWND(), &point);
            ++g_IgnoreNextMouse;
            SetCursorPos(point.x, point.y);
            s_mouseAccumX = 0;
            s_mouseAccumY = 0;
            moved = true;
        }
    }
    bool visible = !g_CursorHidden;
    if (g_CursorHidden)
    {
        if (!absolute)
        {
            s_mouseAccumX += x - s_mouseCenter.x;
            s_mouseAccumY += y - s_mouseCenter.y;
            x = s_mouseCenter.x + s_mouseAccumX;
            y = s_mouseCenter.y + s_mouseAccumY;
            POINT point = s_mouseCenter;
            ClientToScreen(DXUTGetHWND(), &point);
            ++g_IgnoreNextMouse;
            SetCursorPos(point.x, point.y);
        }
        visible = !g_CursorHidden;
    }
    g_Game->SetSelectionIndicatorVisible(visible);
    int prevX = moved ? x : s_mousePreviousX;
    int prevY = moved ? y : s_mousePreviousY;
    int dx = x - prevX;
    int dy = y - prevY;
    if (x != prevX && s_mouseDeltaX)
        dx = (x - prevX + s_mouseDeltaX) / 2;
    if (dy && s_mouseDeltaY)
        dy = (dy + s_mouseDeltaY) / 2;
    s_mousePreviousX = x;
    s_mouseDeltaX = x - prevX;
    s_mouseDeltaY = y - prevY;
    s_mousePreviousY = y;
    if (right)
    {
        float fdx = static_cast<float>(dx);
        g_CameraAzimuth = g_Game->m_camera.ClampAzimuth(g_CameraAzimuth - fdx * 0.004f);
        float fdy = static_cast<float>(dy);
        g_CameraAltitude = g_Game->m_camera.ClampAltitude(fdy * 0.004f + g_CameraAltitude);
        g_Game->m_camera.SetCameraDecayVelocity(fdx * 0.002f, fdy * 0.002f, g_CameraAzimuth, g_CameraAltitude);
        g_Game->m_camera.SetCurrentCameraPosition(g_CameraAzimuth, g_CameraAltitude);
        g_ForceSceneChange = true;
        g_Game->m_camera.SetReturnToNeutral(false);
        g_Game->m_camera.CancelCameraAnimation();
    }
    else if (s_mouseWasDown)
    {
        if (!g_Prefs.m_returnToNeutral || g_Game->m_camera.IsAtNeutral())
            g_Game->m_camera.StartCameraSlide();
        else
            g_Game->m_camera.StartCameraAnimation(0.8f, 0.7f);
    }
    s_mouseWasDown = right;
}
