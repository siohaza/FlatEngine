#pragma once

#include <windows.h>
#include <d3d9.h>
#include <d3dx9math.h>
#include "str.h"
#include "dxut.h"

class Game;
class Button;

extern Game* g_Game;
extern Game* g_pGame;
extern IDirect3DTexture9* g_ReflTexture;
extern IDirect3DSurface9* g_RenderTargetAA;
extern bool g_ForceSceneChange;
extern bool g_CursorHidden;
extern bool g_bContextMenuVisible;
extern int g_IgnoreNextMouse;
extern Button* g_pMediaCenterNewGameComp;
extern Button* g_pMediaCenterNewGameHuman;
extern Button* g_pMediaCenterExitGame;
extern Str g_GameName;
extern Str g_GameClass;
extern UINT g_uiMCEGameMenu;
extern bool g_pendingReferenceDeviceError;
extern bool g_pendingReferenceDeviceWarning;
extern float g_CameraAzimuth;
extern float g_CameraAltitude;
extern float g_CameraDistance;
extern float g_FOV;
extern D3DXMATRIX g_ViewMatrix;
extern D3DXMATRIX g_ProjectionMatrix;
extern bool g_bPendingIntroductionTip;
class IControllerInterface;

class CommonControllerThread : public Thread
{
  public:
    CommonControllerThread(HWND hwnd, bool mediaCenter, IControllerInterface* controller);
    virtual ~CommonControllerThread();
    virtual unsigned long ThreadProc();

    HWND m_window;
    bool m_mediaCenter;
    IControllerInterface* m_controller;
    bool m_contextMenuVisible;
};
extern CommonControllerThread* g_CommonControllerThread;

void __cdecl DebugLog(const wchar_t* format, ...);
