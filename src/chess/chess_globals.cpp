#include "chess_globals.h"
#include "managers.h"
#include "animationmgr.h"
#include "tip.h"
#include "texture.h"
#include "dxut_ui.h"
#include "button.h"

Game* g_Game;
Game* g_pGame;
IDirect3DTexture9* g_ReflTexture;
IDirect3DSurface9* g_RenderTargetAA;
bool g_ForceSceneChange;
bool g_CursorHidden;
bool g_bContextMenuVisible;
int g_IgnoreNextMouse;
Button* g_pMediaCenterNewGameComp;
Button* g_pMediaCenterNewGameHuman;
Button* g_pMediaCenterExitGame;
Str g_GameName(0xAA);
Str g_GameClass(0xAB);
const wchar_t* GAME_NAME = g_GameName.text;
const wchar_t* GAME_CLASS = g_GameClass.text;
UINT g_uiMCEGameMenu;
bool g_pendingReferenceDeviceError;
bool g_pendingReferenceDeviceWarning;
float g_CameraAzimuth = 4.712389f;
float g_CameraAltitude = 0.94247788f;
float g_CameraDistance = 95.0f;
float g_FOV = 30.0f;
D3DXMATRIX g_ViewMatrix;
D3DXMATRIX g_ProjectionMatrix;
bool g_bPendingIntroductionTip;

void __cdecl DebugLog(const wchar_t*, ...) {}

CDXUTDialog g_HUD;

MeshMgr g_MeshMgr(Str(L"Media\\MeshesLow"), Str(L"Media\\Shaders\\MeshPorcelain.fx"));
AnimationMgr g_AnimationMgr;
DecalMgr g_DecalMgr;
Tip g_Tip;
Texture g_EnvTexturePieces(Str(L"Media\\Environments\\Checker.dds"), true);
Texture g_EnvTextureTrim(Str(L"Media\\Environments\\Checker.dds"), true);

extern const int CHESS_MULTISAMPLE_QUALITY = 2;
extern const int DEFAULT_WIDTH = 800;
extern const int DEFAULT_HEIGHT = 496;
extern const int FALLBACK_WIDTH = 640;
extern const int FALLBACK_HEIGHT = 480;

CommonControllerThread* g_CommonControllerThread;
bool g_bThreadSafe;
