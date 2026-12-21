#pragma once

#include <windows.h>
#include <wmistr.h>
#include <evntrace.h>

#include "tpc_ink.h"

#include <new>
#include <new.h>

enum EInkBallStringId
{
    StringAppName = 0x3A98,
    StringGameOver = 0x3A99,
    StringOutOfTime = 0x3A9A,
    StringWrongHoleColor = 0x3A9B,
    StringErrorCaption = 0x3AA3,
    StringBoardLoadError = 0x3AA4,
    StringDirectDrawError = 0x3AA5,
    StringNoFilesError = 0x3AA6,
    StringBadCommandLine = 0x3AA7,
    StringPolicyBlocked = 0x3AA8,
    StringHelpFailed = 0x3AA9,
    StringInitializationFailed = 0x3AAA,
    StringTerminalServicesError = 0x3AAB,
    StringCustom = 0x3AAC
};

enum EInkBallResourceId
{
    IconApp = 101,
    MenuMain = 102,
    AcceleratorsMain = 103,
    BitmapGamePieces = 501,
    ResourceBoardData = 20001
};

enum EInkBallCommandId
{
    CommandExit = 40000,
    CommandNewGame = 40001,
    CommandDifficultyBeginner = 40002,
    CommandDifficultyNovice = 40003,
    CommandDifficultyIntermediate = 40004,
    CommandDifficultyAdvanced = 40005,
    CommandDifficultyExpert = 40006,
    CommandPause = 40010,
    CommandHelpTopics = 40040,
    CommandAbout = 40041,
    CommandClearInk = 40042
};

const unsigned int kGamePiecesWidth = 381;
const unsigned int kGamePiecesHeight = 400;
const unsigned int kPenCursorResource = 32631;
const long kDderrInvalidRect = 0x88760096L;
const long kDderrSurfaceLost = 0x887601C2L;
const long kDderrWasStillDrawing = 0x8876021CL;
const long kDderrExclusiveModeAlreadySet = 0x88760245L;
const long kDderrWrongMode = 0x8876024BL;
const unsigned int kDdscapsPrimarySurface = 0x200;
const unsigned int kDdscapsOffscreenPlain = 0x40;
const unsigned int kDdscapsSystemMemory = 0x800;
const unsigned int kDdbltColorFill = 0x400;
const unsigned int kDdbltKeySrc = 0x8000;
const unsigned int kDdbltWait = 0x1000000;
const unsigned int kDdckeyDestBlt = 2;
const unsigned int kDdckeySrcBlt = 8;

struct IDirectDraw7;
struct IDirectDrawPalette;

struct DDBLTFX
{
    DWORD dwSize;
    DWORD dwDDFX;
    DWORD dwROP;
    DWORD dwDDROP;
    DWORD dwRotationAngle;
    DWORD dwZBufferOpCode;
    DWORD dwZBufferLow;
    DWORD dwZBufferHigh;
    DWORD dwZBufferBaseDest;
    DWORD dwZDestConstBitDepth;
    union
    {
        DWORD dwZDestConst;
        void* lpDDSZBufferDest;
    };
    DWORD dwZSrcConstBitDepth;
    union
    {
        DWORD dwZSrcConst;
        void* lpDDSZBufferSrc;
    };
    DWORD dwAlphaEdgeBlendBitDepth;
    DWORD dwAlphaEdgeBlend;
    DWORD dwReserved;
    DWORD dwAlphaDestConstBitDepth;
    union
    {
        DWORD dwAlphaDestConst;
        void* lpDDSAlphaDest;
    };
    DWORD dwAlphaSrcConstBitDepth;
    union
    {
        DWORD dwAlphaSrcConst;
        void* lpDDSAlphaSrc;
    };
    union
    {
        DWORD dwFillColor;
        DWORD dwFillDepth;
        DWORD dwFillPixel;
        void* lpDDSPattern;
    };
    DWORD ddckDestColorkeyLow;
    DWORD ddckDestColorkeyHigh;
    DWORD ddckSrcColorkeyLow;
    DWORD ddckSrcColorkeyHigh;
};

struct DDCOLORKEY
{
    DWORD dwColorSpaceLowValue;
    DWORD dwColorSpaceHighValue;
};

struct DDPIXELFORMAT
{
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwFourCC;
    DWORD dwBitCount;
    DWORD dwRBitMask;
    DWORD dwGBitMask;
    DWORD dwBBitMask;
    DWORD dwAlphaBitMask;
};

struct DDSCAPS2
{
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

struct DDSURFACEDESC2
{
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwHeight;
    DWORD dwWidth;
    union
    {
        LONG lPitch;
        DWORD dwLinearSize;
    };
    union
    {
        DWORD dwBackBufferCount;
        DWORD dwDepth;
    };
    union
    {
        DWORD dwMipMapCount;
        DWORD dwRefreshRate;
        DWORD dwSrcVBHandle;
    };
    DWORD dwAlphaBitDepth;
    DWORD dwReserved;
    void* lpSurface;
    DDCOLORKEY ddckCKDestOverlay;
    DDCOLORKEY ddckCKDestBlt;
    DDCOLORKEY ddckCKSrcOverlay;
    DDCOLORKEY ddckCKSrcBlt;
    DDPIXELFORMAT ddpfPixelFormat;
    DDSCAPS2 ddsCaps;
    DWORD dwTextureStage;
};

struct IDirectDrawSurface7
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall AddAttachedSurface(IDirectDrawSurface7* surface) = 0;
    virtual long __stdcall AddOverlayDirtyRect(const RECT* rect) = 0;
    virtual long __stdcall Blt(const RECT* destRect, IDirectDrawSurface7* src, const RECT* srcRect, unsigned long flags,
                               void* fx) = 0;
    virtual long __stdcall BltBatch(void* batch, unsigned long count, unsigned long flags) = 0;
    virtual long __stdcall BltFast(unsigned long x, unsigned long y, IDirectDrawSurface7* src, const RECT* srcRect,
                                   unsigned long flags) = 0;
    virtual long __stdcall DeleteAttachedSurface(unsigned long flags, IDirectDrawSurface7* surface) = 0;
    virtual long __stdcall EnumAttachedSurfaces(void* context, void* callback) = 0;
    virtual long __stdcall EnumOverlayZOrders(unsigned long flags, void* context, void* callback) = 0;
    virtual long __stdcall Flip(IDirectDrawSurface7* target, unsigned long flags) = 0;
    virtual long __stdcall GetAttachedSurface(void* caps, IDirectDrawSurface7** surface) = 0;
    virtual long __stdcall GetBltStatus(unsigned long flags) = 0;
    virtual long __stdcall GetCaps(void* caps) = 0;
    virtual long __stdcall GetClipper(void** clipper) = 0;
    virtual long __stdcall GetColorKey(unsigned long flags, void* key) = 0;
    virtual long __stdcall GetDC(HDC* hdc) = 0;
    virtual long __stdcall GetFlipStatus(unsigned long flags) = 0;
    virtual long __stdcall GetOverlayPosition(long* x, long* y) = 0;
    virtual long __stdcall GetPalette(IDirectDrawPalette** palette) = 0;
    virtual long __stdcall GetPixelFormat(void* format) = 0;
    virtual long __stdcall GetSurfaceDesc(DDSURFACEDESC2* desc) = 0;
    virtual long __stdcall Initialize(void* device, void* desc) = 0;
    virtual long __stdcall IsLost() = 0;
    virtual long __stdcall Lock(void* rect, void* desc, unsigned long flags, void* event) = 0;
    virtual long __stdcall ReleaseDC(HDC hdc) = 0;
    virtual long __stdcall Restore() = 0;
    virtual long __stdcall SetClipper(void* clipper) = 0;
    virtual long __stdcall SetColorKey(unsigned long flags, void* key) = 0;
    virtual long __stdcall SetOverlayPosition(long x, long y) = 0;
    virtual long __stdcall SetPalette(IDirectDrawPalette* palette) = 0;
    virtual long __stdcall Unlock(void* rect) = 0;
};
struct IDirectDrawPalette
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirectDrawClipper
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetClipList(void* rect, void* clipList, unsigned long* size) = 0;
    virtual long __stdcall GetHWnd(HWND* hwnd) = 0;
    virtual long __stdcall Initialize(void* ddraw, unsigned long flags) = 0;
    virtual long __stdcall IsClipListChanged(int* changed) = 0;
    virtual long __stdcall SetClipList(void* clipList, unsigned long flags) = 0;
    virtual long __stdcall SetHWnd(unsigned long flags, HWND hwnd) = 0;
};

struct IDirectDraw7
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Compact() = 0;
    virtual long __stdcall CreateClipper(unsigned long flags, IDirectDrawClipper** clipper, void* outer) = 0;
    virtual long __stdcall CreatePalette(unsigned long flags, PALETTEENTRY* entries, IDirectDrawPalette** palette,
                                         void* outer) = 0;
    virtual long __stdcall CreateSurface(DDSURFACEDESC2* desc, IDirectDrawSurface7** surface, void* outer) = 0;
    virtual long __stdcall DuplicateSurface(IDirectDrawSurface7* surface, IDirectDrawSurface7** duplicate) = 0;
    virtual long __stdcall EnumDisplayModes(unsigned long flags, DDSURFACEDESC2* desc, void* context,
                                            void* callback) = 0;
    virtual long __stdcall EnumSurfaces(unsigned long flags, DDSURFACEDESC2* desc, void* context, void* callback) = 0;
    virtual long __stdcall FlipToGDISurface() = 0;
    virtual long __stdcall GetCaps(void* driverCaps, void* helCaps) = 0;
    virtual long __stdcall GetDisplayMode(DDSURFACEDESC2* desc) = 0;
    virtual long __stdcall GetFourCCCodes(unsigned long* count, unsigned long* codes) = 0;
    virtual long __stdcall GetGDISurface(IDirectDrawSurface7** surface) = 0;
    virtual long __stdcall GetMonitorFrequency(unsigned long* frequency) = 0;
    virtual long __stdcall GetScanLine(unsigned long* line) = 0;
    virtual long __stdcall GetVerticalBlankStatus(int* status) = 0;
    virtual long __stdcall Initialize(GUID* guid) = 0;
    virtual long __stdcall RestoreDisplayMode() = 0;
    virtual long __stdcall SetCooperativeLevel(HWND hwnd, unsigned long flags) = 0;
    virtual long __stdcall SetDisplayMode(unsigned long width, unsigned long height, unsigned long bpp,
                                          unsigned long refresh, unsigned long flags) = 0;
    virtual long __stdcall WaitForVerticalBlank(unsigned long flags, void* event) = 0;
    virtual long __stdcall GetAvailableVidMem(void* caps, unsigned long* total, unsigned long* free) = 0;
    virtual long __stdcall GetSurfaceFromDC(HDC dc, IDirectDrawSurface7** surface) = 0;
    virtual long __stdcall RestoreAllSurfaces() = 0;
    virtual long __stdcall TestCooperativeLevel() = 0;
    virtual long __stdcall GetDeviceIdentifier(void* id, unsigned long flags) = 0;
    virtual long __stdcall StartModeTest(void* sizes, unsigned long count, unsigned long flags) = 0;
    virtual long __stdcall EvaluateMode(unsigned long flags, unsigned long* timeout) = 0;
};

enum BOARD_SIZE
{
    BOARD_SIZE_SMALL = 0,
    BOARD_SIZE_LARGE = 1
};

class CBall;
class CBallManager;
class CBoardTile;
class CBoardTileRLColored;
class CGameObject;
struct ITabletArea;
class CSink;

struct CTabletContextInfo
{
    CSink* m_eventSink;
    ITabletArea* m_tabletArea;
    unsigned int m_tabletId;
    int m_contextData;
    int m_packetStatusIndex;
    int m_barrelDownMask;

    void Clear()
    {
        m_eventSink = 0;
        m_tabletArea = 0;
        m_tabletId = 0;
        m_contextData = 0;
        m_packetStatusIndex = 0;
        m_barrelDownMask = 0;
    }
};

template <class TYPE, class ARG_TYPE> class CMFCArray
{
  public:
    long SetSize(int nNewSize, int nGrowBy = -1);
    long SetAtGrow(int nIndex, ARG_TYPE newElement);

    TYPE* m_pData;
    int m_nSize;
    int m_nMaxSize;
    int m_nGrowBy;
};

class CInk;
class CScoreManager;
class CTileManager;
class CTimeManager;
class CSurface;

enum BOARD_COLOR
{
    BOARD_COLOR_ZERO = 0
};

enum BITMAP_RECT
{
    BITMAP_RECT_ZERO = 0
};

struct BOARDHIST
{
    int history[10];
    int count;
};

class CTabLicense
{
  public:
    static int __stdcall CanRunInkball();
};

namespace TabUtils
{
long __stdcall TabQueryPolicyValue(const wchar_t* name, int flags, int* value, int* result);
}

namespace Helpers
{
class CLogBlock
{
  public:
    CLogBlock(const char* name, long* value);
    ~CLogBlock();

  private:
};

int __stdcall GetSystemMetrics(int nIndex, long* result);
int __stdcall GetClientRect(HWND hwnd, tagRECT* rect, long* result);
HINSTANCE __stdcall GetLocalizedResourceModule();
int __stdcall LoadStringW(HINSTANCE hInstance, unsigned int id, wchar_t* buffer, int maxCount, long* result);
HACCEL __stdcall LoadAcceleratorsW(HINSTANCE hInstance, const wchar_t* name);
HMENU __stdcall LoadMenuW(HINSTANCE hInstance, const wchar_t* name);
long __stdcall RegOpenKeyExW(HKEY hKey, const wchar_t* subKey, DWORD options, DWORD desired, HKEY* resultKey,
                             long* result);
long __stdcall RegCreateKeyExW(HKEY hKey, const wchar_t* subKey, DWORD reserved, wchar_t* className, DWORD options,
                               DWORD desired, LPSECURITY_ATTRIBUTES security, HKEY* resultKey, LPDWORD disposition,
                               long* result);
long __stdcall RegSetValueExW(HKEY hKey, const wchar_t* valueName, DWORD reserved, DWORD type, BYTE* data,
                              DWORD dataSize, long* result);
long __stdcall RegQueryValueExW(HKEY hKey, const wchar_t* valueName, LPDWORD reserved, LPDWORD type, BYTE* data,
                                LPDWORD dataSize, long* result);
long __stdcall RegCloseKey(HKEY hKey, long* result);
HRSRC __stdcall FindResourceW(HINSTANCE hModule, const wchar_t* name, const wchar_t* type, long* result);
void* __stdcall LoadResource(HINSTANCE hModule, HRSRC resource, long* result);
HGDIOBJ __stdcall SelectObject(HDC hdc, HGDIOBJ object, long* result);
int __stdcall DeleteObject(HGDIOBJ object, long* result);
int __stdcall DeleteDC(HDC hdc, long* result);
int __stdcall GetObjectW(HGDIOBJ object, int size, void* buffer, long* result);
HDC __stdcall CreateCompatibleDC(HDC hdc, long* result);
int __stdcall GetWindowRect(HWND hwnd, tagRECT* rect, long* result);
HICON __stdcall LoadIconW(HINSTANCE hInstance, const wchar_t* name, long* result);
HANDLE __stdcall LoadImageW(HINSTANCE hInstance, const wchar_t* name, UINT type, int cx, int cy, UINT flags,
                            long* result);
HICON __stdcall LoadCursorW(HINSTANCE hInstance, const wchar_t* name, long* result);
int __stdcall PostMessageW(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, long* result);
int __stdcall CloseHandle(HANDLE handle, long* result);
int __stdcall SystemParametersInfoW(UINT action, UINT param, void* data, UINT winIni, long* result);
int __stdcall UpdateWindow(HWND hwnd, long* result);
int __stdcall SetWindowPos(HWND hwnd, HWND insertAfter, int x, int y, int cx, int cy, UINT flags, long* result);
HWND __stdcall CreateWindowExW(DWORD exStyle, const wchar_t* className, const wchar_t* windowName, DWORD style, int x,
                               int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, void* param,
                               long* result);
}

struct WPP_TRACE_CONTROL_BLOCK;

struct WPP_TRACE_HANDLE_BLOCK
{
    unsigned __int64 m_loggerHandle;
    unsigned long m_traceEnableFlags;
    unsigned long m_level;
};

struct WPP_TRACE_CONTROL_BLOCK
{
    WPP_TRACE_CONTROL_BLOCK* m_next;
    unsigned long m_controlProvider;
    unsigned __int64 m_registrationHandle;
    union
    {
        unsigned __int64 m_loggerHandle;
        struct
        {
            unsigned long m_loggerLow;
            unsigned long m_loggerHigh;
        };
        WPP_TRACE_HANDLE_BLOCK* m_handleBlock;
        WPP_TRACE_CONTROL_BLOCK* m_alternate;
    };
    unsigned char m_initialized;
    unsigned char m_traceLevel;
    unsigned short m_controlFlags;
    unsigned long m_traceEnableFlags;
};
extern "C" unsigned long __stdcall WPP_SF_(unsigned __int64 loggerHandle, unsigned short messageNumber,
                                           GUID* messageGuid);
extern "C" unsigned long __stdcall WPP_SF_d(unsigned __int64 loggerHandle, unsigned short messageNumber,
                                            GUID* messageGuid, long value);
extern "C" WPP_TRACE_CONTROL_BLOCK* WPP_GLOBAL_Control;
extern "C" WPP_TRACE_CONTROL_BLOCK WPP_MAIN_CB[2];
extern "C" const GUID* WPP_REGISTRATION_GUIDS[2];
extern "C" GUID g_wppGuidLog;
extern "C" GUID g_wppGuidInk;
extern "C" GUID g_wppGuidAlloc;
extern "C" GUID g_wppGuidCtor;
extern "C" GUID g_wppGuidBoard;
extern "C" GUID g_wppGuidGame;
extern "C" GUID g_wppGuidMain;
extern int g_fBoardNeedsRedraw;

extern "C" BOOL __stdcall WinSqmIsOptedIn();
extern "C" GUID g_winSqmGuidDefault;
struct _EVENT_DESCRIPTOR;
extern "C" int __stdcall WinSqmEventEnabled(const _EVENT_DESCRIPTOR* desc, const GUID* guid);
extern "C" unsigned long __stdcall WinSqmEventWrite(const _EVENT_DESCRIPTOR* desc, unsigned long flags, void* data);

struct IClassicWisp
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetEnablingFunction(void* out) = 0;
};

extern GUID CLSID_ClassicW;
extern GUID CLSID_EnablingKey;
extern "C" unsigned long __stdcall WppControlCallback(WMIDPREQUESTCODE requestCode, void* requestContext,
                                                      unsigned long* bufferSize, void* buffer);
extern "C" WPP_TRACE_CONTROL_BLOCK* __stdcall WPP_INIT_CONTROL_ARRAY(WPP_TRACE_CONTROL_BLOCK* block);
extern "C" void __stdcall WppInitUm(const wchar_t* provider);
extern "C" void __stdcall WppCleanupUm();

class CGameObject
{
  public:
    virtual void UpdateObject(unsigned int time);
};

class CGameManager
{
  public:
    CGameManager(HWND hWnd);
    ~CGameManager();
    long Init();
    void DropWallTile(unsigned long x, unsigned long y);
    void PerformGameUpdate();
    void UpdateTime();
    void LoadBoard(const unsigned char* data, int size);

    unsigned int m_time;
    int m_boardActive;
    int m_menuPaused;
    int m_completedLevels;
    int m_gameState;
};

class CBoardObject : public CGameObject
{
  public:
    CBoardObject();
    void GetCenterPoint(tagPOINT* point);
    void GetBoundingRect(tagRECT* rect);

  public:
    double m_x;
    double m_y;
    int m_width;
    int m_height;
    tagRECT* m_bitmapRect;
    int m_bitmapIndex;
    int m_boardColor;
    double m_restitution;
    double m_mass;
};

enum TILE_CARE_COLLIDE
{
    TILE_CARE_NONE = 0
};

enum DEATH_REASON
{
    DEATH_REASON_TIME_EXPIRED = 0,
    DEATH_REASON_WRONG_COLOR = 1,
    DEATH_REASON_RESTART = 2
};

enum BOARD_DIFFICULTY
{
    BOARD_DIFFICULTY_BEGINNER = 0,
    BOARD_DIFFICULTY_NOVICE = 1,
    BOARD_DIFFICULTY_INTERMEDIATE = 2,
    BOARD_DIFFICULTY_ADVANCED = 3,
    BOARD_DIFFICULTY_EXPERT = 4
};

enum TILE_TYPE
{
    TILE_TYPE_EMPTY = 0
};

enum TILE_DIRECTION
{
    TILE_DIRECTION_ZERO = 0
};

class CMovingObject : public CBoardObject
{
  public:
    CMovingObject();
    void PrepareToMove();
    void GetMovementRect(tagRECT* rect);

  public:
    double m_velocityX;
    double m_velocityY;
    double m_previousX;
    double m_previousY;
    double m_lastX;
    double m_lastY;
    int m_previousWidth;
    int m_previousHeight;
};

class CBallManager : public CGameObject
{
  public:
    CBallManager();
    ~CBallManager();
    virtual void UpdateObject(unsigned int time);
    virtual void DrawToSurface();
    void Restore();
    void Init(int nextBallIndex, int remainingBalls, unsigned int spawnInterval, int minSpeed, int maxSpeed);
    void AddBallGenerator(CBoardTile* tile);
    CBoardTile* GetRandomBallLauncher();
    void SetBallOnLauncher(CBall* ball, CBoardTile* tile);
    void SetBallSpeed(CBall* ball, double angle);
    long InitSurface();

    void UpdateBallList();
    void InitBallPositions();
    void UpdateBallPositions(unsigned int time);
    int m_screenX;
    int m_screenY;
    int m_width;
    int m_height;
    tagRECT m_displayRect;
    int m_nextBallIndex;
    int m_remainingBalls;
    int m_spawnInterval;
    unsigned int m_previewBlinkTimer;
    int m_previewBlinkPhase;
    CBall* m_balls[6];
    int m_generatorCount;
    CBoardTile* m_generators[300];
    int m_previewDirty;
    int m_spawnCountdown;
    int m_timerStartRequested;
    int m_minSpeed;
    int m_maxSpeed;
};

class CRegistryManager
{
  public:
    void WriteHiScore(unsigned long data);
    void WriteDifficulty(unsigned long data);
    unsigned long ReadHiScore();
    unsigned long ReadDifficulty();
};

class CGameBoard
{
  public:
    CGameBoard(HWND hWnd, BOARD_SIZE boardSize);
    ~CGameBoard();
    long Init();
    long CreateNewSurfaces();
    long RestoreSurfaces();
    long PerformUpdate(unsigned long time, int fullFrame);
    void Paint();
    tagRECT* GetPlayingAreaRect();
    int NumBallsOnBoard();
    CBall* GetBall(int index);
    int GetRandomNumber(int max);
    int BallOnTile(CBoardTile* tile);
    tagRECT* GetBitmapRect(BITMAP_RECT type);
    CBoardTile* GetTileByIndices(int column, int row);
    CBoardTile* GetTile(int x, int y);
    void AddGameObjectToUpdateList(CGameObject* object);
    void AddBallToUpdateList(CBall* ball);
    void AddRLColoredWallToList(CBoardTileRLColored* wall);
    void AddBall(CBall* ball);
    void AddDisplayUpdateRect(tagRECT* rect);
    void ToggleRLWalls(BOARD_COLOR color);
    long BltBoardToInk(tagRECT* rect, int flags);
    long BltBall(CBall* ball, IDirectDrawSurface7* surface);
    long ShadowizeTile(CBoardTile* tile, int shadow);
    long Shadowize(int colStart, int colEnd, int rowStart, int rowEnd);
    long RedrawBoardBuffer();
    void QueryNewPallete();
    void UpdateBounds();
    void FreeDirectDraw();
    BOOL PointIntersectsWithTile(const tagPOINT& point, const CBall* ball, int deflect);
    void SetTile(CBoardTile* tile);
    void RandomizeBallOrder();
    void ResetBoard();

    int m_updateObjectCount;
    CGameObject* m_updateObjects[300];
    int m_updateBallCount;
    CBall* m_updateBalls[64];
    int m_rlColoredWallCount;
    CBoardTileRLColored* m_rlColoredWalls[289];
    int m_numBalls;
    CBall* m_balls[64];
    CBoardTile* m_tiles[289];
    tagRECT m_playingAreaRect;
    tagRECT m_topBarRect;
    int m_updateRectCount;
    tagRECT m_updateRects[289];
    int m_boardRight;
    int m_boardBottom;
    int m_tileOriginX;
    int m_tileOriginY;
    int m_gridColumns;
    int m_gridRows;
    int m_ballDiameter;
    int m_tileSize;
    int m_ballsRemaining;
    int m_boardSize;
    CBallManager* m_ballManager;
    CScoreManager* m_scoreManager;
    CTileManager* m_tileManager;
    CTimeManager* m_timeManager;
    HWND m_hWnd;
    CInk* m_ink;

  private:
    int IsRemoteSession();
    long DisplayFrame(int fullFrame, int forceDraw);
    long InitDirectDraw();
};

class CDisplay
{
  public:
    CDisplay();
    ~CDisplay();
    virtual long DestroyObjects();
    long Present(tagRECT* lprcSrc);
    IDirectDraw7* GetDirectDraw();
    int SetPalette(IDirectDrawPalette* palette);
    long ClearInk(tagRECT* rect, int flags);
    long Clear(unsigned long color);
    long Blt(unsigned long x, unsigned long y, IDirectDrawSurface7* surface, tagRECT* rect, unsigned long flags);
    long Blt(unsigned long x, unsigned long y, CSurface* surface, tagRECT* rect);
    long BltToBoard(unsigned long x, unsigned long y, CSurface* surface, tagRECT* rect);
    long BltInk(tagRECT* rect);
    long UpdateBounds();
    long CreateSurface(CSurface** surface, unsigned long width, unsigned long height);
    long CreateSurfaceFromBitmap(CSurface** surface, wchar_t* name, unsigned long width, unsigned long height);
    long CreatePaletteFromBitmap(IDirectDrawPalette** palette, const wchar_t* name);
    long CreateWindowedDisplay(HWND hWnd, unsigned long right, unsigned long bottom);
    unsigned long ConvertGDIColor(unsigned long color);
    IDirectDrawSurface7* GetFrontBuffer();
    IDirectDrawSurface7* GetBackBuffer();
    IDirectDrawSurface7* GetInkBuffer();
    IDirectDrawSurface7* GetBoardBuffer();

  private:
    IDirectDraw7* m_directDraw;
    IDirectDrawSurface7* m_frontBuffer;
    IDirectDrawSurface7* m_backBuffer;
    IDirectDrawSurface7* m_extraBuffer;
    IDirectDrawSurface7* m_inkBuffer;
    IDirectDrawSurface7* m_boardBuffer;
    HWND m_hWnd;
    tagRECT m_windowRect;
    int m_windowed;
};

class CSurface
{
  public:
    CSurface();
    ~CSurface();
    IDirectDrawSurface7* GetDDrawSurface();
    int IsColorKeyed();
    long Create(IDirectDraw7* directDraw, DDSURFACEDESC2* desc);
    long Clear(unsigned long color);
    long SetColorKey(unsigned long color);
    long DrawBitmap(HBITMAP h, unsigned long xSrc, unsigned long ySrc, unsigned long wSrc, unsigned long hSrc);
    unsigned long ConvertGDIColor(unsigned long color);

  private:
    IDirectDrawSurface7* m_surface;
    DDSURFACEDESC2 m_desc;
    int m_colorKeyed;
};

struct tagSYSTEM_EVENT_DATA
{
    int m_data[5];
};

class CSink
{
  public:
    CSink() : m_refCount(0), m_capturingStroke(0) {}
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) throw();
    virtual unsigned long __stdcall AddRef() throw();
    virtual unsigned long __stdcall Release() throw();
    virtual long __stdcall ContextCreate(unsigned long flags);
    virtual long __stdcall ContextDestroy(unsigned long flags);
    virtual long __stdcall CursorInRange(unsigned long cursorId, unsigned long flags);
    virtual long __stdcall CursorNew(unsigned long cursorId, unsigned long flags);
    virtual long __stdcall CursorOutOfRange(unsigned long cursorId, unsigned long flags);
    virtual long __stdcall CursorDown(unsigned long context, unsigned long cursorId, unsigned long reservedFlags,
                                      unsigned long packetCount, unsigned char* packets) throw();
    virtual long __stdcall CursorUp(unsigned long context, unsigned long cursorId, unsigned long reservedFlags,
                                    unsigned long packetCount, unsigned char* packets) throw();
    virtual long __stdcall Packets(unsigned long context, unsigned long reservedFlags, unsigned long packetCount,
                                   unsigned char* packets, unsigned long* outputCount, unsigned long cursorId) throw();
    virtual long __stdcall SystemEvent(unsigned long context, unsigned long cursorId, unsigned short eventCode,
                                       tagSYSTEM_EVENT_DATA data) throw();
    virtual long __stdcall CursorMove(unsigned long cursorId, unsigned long x, HWND hWnd, long y,
                                      long pressure) throw();

    unsigned int m_refCount;
    int m_capturingStroke;
};

class CScoreManager : public CGameObject
{
  public:
    CScoreManager();
    ~CScoreManager();
    virtual void DrawToSurface();
    void Restore();
    unsigned int GetScore();
    void ResetScore();
    void IncrementScore(int amount);
    long InitSurface();

    int m_screenX;
    int m_screenY;
    int m_width;
    int m_height;
    tagRECT m_displayRect;
    unsigned int m_highScore;
    unsigned int m_score;
};

class CInk : public CGameObject
{
  public:
    CInk(HWND hWnd);
    ~CInk();
    __declspec(noinline) long Init();
    void OnDisplayChange();
    void SetInkModifiedFlag();
    void SetInkRedrawFlag();
    void DrawInkToSurface(tagRECT* rect);
    int GetInkUpdateRect(tagRECT* rect);
    void ClearInk();
    int HitCircleTest(tagPOINT* point, int radius, int flags);

  private:
    void Cleanup();

  public:
    int m_modifiedFlag;
    int m_redrawFlag;
    int m_acceptInput;
};

class CTimeManager : public CGameObject
{
  public:
    CTimeManager();
    virtual void UpdateObject(unsigned int time);
    virtual void DrawToSurface();
    unsigned int GetTime();
    void InitTime(unsigned int value);
    void SetTime(unsigned int value);
    void Restore();
    long InitSurface();

    int m_screenX;
    int m_screenY;
    int m_width;
    int m_height;
    tagRECT m_displayRect;
    unsigned int m_time;
    unsigned int m_blinkElapsed;
    unsigned int m_secondElapsed;
    int m_showDigits;
    int m_timeExpired;
    int m_timerRunning;
};

class CTileManager : public CGameObject
{
  public:
    CTileManager();
    virtual void DrawToSurface();
    void Restore();
    void ResetTileCount();
    int GetTileCount();
    void SetTiles(unsigned int value);
    long InitSurface();

    int m_screenX;
    int m_screenY;
    int m_width;
    int m_height;
    tagRECT m_displayRect;
    unsigned int m_tileCount;
    unsigned int m_awardedScore;
    unsigned int m_pointsPerTile;
};

struct BallPoint
{
    int x;
    int y;
};

class BallPoints
{
  public:
    BallPoints(int diameter);
    ~BallPoints();

    BallPoint* m_points;
};

class CBall : public CMovingObject
{
  public:
    CBall(tagRECT* bitmapRect, BOARD_COLOR color, int addToList, int diameter);
    unsigned int AddRef();
    int GetCurrBallPoint();
    int GetPrevBallPoint();
    int GetDrainPoints();
    int GetBreakWallPoints();
    void SetXVel(double velocity);
    void SetYVel(double velocity);
    BallPoint* GetPoint(int index);
    BallPoint* GetNextPoint();
    void InitBallPoints();
    void SetTallness(int tallness);
    virtual void UpdateObject(unsigned int time);
    unsigned int Release();
    int VerifyCollision(tagRECT& rect, tagPOINT& point);
    int CheckBoardBounds();
    int MovingTowards(CBall* other);
    int BallsIntersect(const CBall* other);
    void Deflect(double x, double y);
    int Collide(int(__stdcall* callback)(const tagRECT&));
    int Collide(int(__stdcall* callback)(const tagPOINT&, const CBall*));
    int Collide(CBall& other);

  private:
    ~CBall();

  public:
    BallPoints* m_ballPoints;
    int m_basePointIndex;
    int m_pointOffset;
    int m_pointCount;
    unsigned int m_refCount;
    int m_tallness;
    int m_active;
    int m_needsRedraw;
    int m_ballIndex;
    int m_collisionResults[64];
};

class CBoardTile : public CBoardObject
{
  public:
    CBoardTile();
    CBoardTile(TILE_TYPE tileType, int column, int row, tagRECT* bitmapRect);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
    void SetClosestSide(tagPOINT* point);

  public:
    int m_tileType;
    int m_frame;
    int m_column;
    int m_row;
};

class CBoardTileBreakWall : public CBoardTile
{
  public:
    CBoardTileBreakWall(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
    CBoardTile* m_floorTile;
};

class CBoardTileDrain : public CBoardTile
{
  public:
    CBoardTileDrain(TILE_TYPE tileType, int column, int row, tagRECT* bitmapRect, BOARD_COLOR color);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
};

class CBoardTileWall : public CBoardTile
{
  public:
    CBoardTileWall(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
};

class CBoardTileChevron : public CBoardTile
{
  public:
    CBoardTileChevron(int column, int row, tagRECT* bitmapRect, TILE_DIRECTION direction);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
    int m_direction;
};

class CBoardTileOWF : public CBoardTile
{
  public:
    CBoardTileOWF(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, TILE_DIRECTION direction);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
    int m_direction;
};

class CBoardTileBumper : public CBoardTile
{
  public:
    CBoardTileBumper(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, TILE_DIRECTION direction);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);
    int m_direction;
};

class CBoardTileRLColored : public CBoardTile
{
  public:
    CBoardTileRLColored(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, int frame);
    void ToggleState();
    virtual void UpdateObject(unsigned int time);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);

    unsigned int m_animationElapsed;
    int m_state;
};

class CBoardTileRLGray : public CBoardTile
{
  public:
    CBoardTileRLGray(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, int frame, unsigned long time1,
                     unsigned long time2);
    virtual void UpdateObject(unsigned int time);
    virtual void DeflectBall(CBall& ball);
    virtual TILE_CARE_COLLIDE CareAboutCollisions(const CBall* ball, const tagPOINT* point);

    unsigned int m_stateElapsed;
    unsigned int m_frameElapsed;
    int m_state;
    unsigned int m_activeDuration;
    unsigned int m_idleDuration;
};

class CUIBarObject
{
  public:
    void GetBoundingRect(tagRECT* rect);

  private:
    tagRECT m_rect;
};

struct BoardCollection
{
    unsigned int offset;
    wchar_t name[256];
};

class CBoardManager
{
  public:
    CBoardManager();
    ~CBoardManager();
    const unsigned char* GetLastLoadedBoardData();
    int LoadBoardFromResources(const wchar_t* name, unsigned char* out, int& result);
    void LoadRandomBoardFromResources(unsigned char* out, int& result);
    void LoadRandomBonusBoardFromResources(unsigned char* out, int& result);
    void SetDifficulty(BOARD_DIFFICULTY difficulty);

    unsigned int m_difficulty;
};

class CBitmapRects
{
  public:
    CBitmapRects();
    tagRECT* GetBitmapRect(BITMAP_RECT type);

  private:
    tagRECT m_bitmapRects[159];
};

void __stdcall NormalizeRect(tagRECT* rect);
int __stdcall PointInRect(int x, int y, tagRECT* rect);
void __stdcall ExpandRect(tagRECT* rect, long amount);
DWORD __stdcall InkBallRecovery(PVOID parameter);
BITMAP_RECT __stdcall GetGoldVersionOfTile(BITMAP_RECT tile);
BOOL __stdcall fPortraitMode();
unsigned int __stdcall Round(double value);
void __stdcall ConvertInkRectToDisplayRect(tagRECT* rect, tagXFORM* xform);
void __stdcall ShadowizeTile(CBoardTile* tile);
void __stdcall ScoreBreak(CBall* ball);
void __stdcall ScoreBall(CBall* ball, BOARD_COLOR color);
void __stdcall SetBallColor(CBall* ball, BOARD_COLOR color);
void __stdcall PerformStandardWallDeflection(CBoardTile* tile, CBall* ball);
long __stdcall BltBoardToInk(tagRECT* rect);
long __stdcall UpdateBoardTile(CBoardTile* tile);
void __stdcall ConvertTileToFloor(CBoardTileBreakWall* tile);
int __stdcall SearchBoardList(const wchar_t* name, unsigned char* out, int count, BoardCollection* boards, int& result);
BOOL __stdcall PointIntersectsWithTileDeflect(const tagPOINT& point, const CBall* ball);
int __stdcall InkHitTest(const tagRECT& rect);
int __stdcall CheckForBallCollisionWithBall(CBall* ball);
int __stdcall CheckForBallCollisionWithInk(CBall* ball);
CBoardTile* __stdcall CheckForBallCollisionWithTile(CBall* ball);
CBoardTile* __stdcall CheckForBallCollisionWithNonDeflectingTile(CBall* ball);
BOOL __stdcall WriteRegValueDWORD(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, DWORD data);
BOOL __stdcall ReadRegValueDWORD(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, DWORD& data);
int __stdcall CreateInkballKey();
int __stdcall fPrevSeen(int value, BOARDHIST* history, int maxCount);
double __stdcall sind(double angle);
double __stdcall cosd(double angle);
int __stdcall CalcUnsqrtDistance(tagPOINT* first, tagPOINT* second);
CBall* __stdcall GetBall(int index);
int __stdcall GetRandomNumber(int max);
int __stdcall BallOnTile(CBoardTile* tile);
int __stdcall RectIntersectsRect(tagRECT* first, tagRECT* second);
void __stdcall AddGameObjectToUpdateList(CGameObject* object);
void __stdcall AddBallToUpdateList(CBall* ball);
void __stdcall AddRLColoredWallToList(CBoardTileRLColored* wall);
tagRECT* __stdcall GetBitmapRect(BITMAP_RECT type);
HWND __stdcall GetMainWindowHwnd();
void __stdcall StartTimer();
int __stdcall AcceptInkInput();
int __stdcall BoardIsActive();
void __stdcall SetBoardActiveState(int active);
void __stdcall GetBoardRect(tagRECT* rect);
void __stdcall AddDisplayUpdateRect(tagRECT* rect);
void __stdcall ToggleRLWalls(BOARD_COLOR color);
void __stdcall KillPlayer(DEATH_REASON reason);
__declspec(noreturn) void __stdcall DisplayBoardLoadMsg();
void __stdcall LoadNextLevel();
int __stdcall CanRunInkball(int* reason);
int __stdcall SetCursorAttributes(unsigned long id);
long __cdecl StringCchPrintfExW(wchar_t* buffer, unsigned int cchDest, wchar_t** destEnd, unsigned int* remaining,
                                unsigned long flags, const wchar_t* format, ...);
int __stdcall AddBallToBoard(int color);
int __stdcall AddAliveBallToBoard(int color, CBoardTile* tile, double angle);
CBoardTile* __stdcall BuildTileObject(int tileData, int column, int row);
void __stdcall CleanupTabletContexts();
template <class T> void __stdcall ConstructElements(T* elements, int count);
CTabletContextInfo* __stdcall GetTabletContextInfo(unsigned int id);
void __stdcall GetInkBufferHDC(HDC* hdc);
void __stdcall ReleaseInkBufferHDC(HDC hdc);
int __stdcall FreeCursorStroke();
int __stdcall SetCursorStroke(unsigned int id, IInkStroke* stroke);

extern unsigned char g_lastLoadedLevel[0x1000];
extern int g_lastLoadedLevelSize;
extern unsigned char Src[0x1000];
extern int DrainPoints[];
extern int BreakPoints[];
extern CGameBoard* g_pCGameBoard;
extern CGameManager* g_pCGameManager;
extern CBitmapRects g_CBitmapRects;
extern CSurface* g_pScoreManagerSurface;
extern CSurface* g_pTileManagerSurface;
extern CSurface* g_pBallManagerSurface;
extern CSurface* g_pTimeManagerSurface;
extern CSurface* g_pGamePiecesSurface;
extern CDisplay* g_pDisplay;
extern IInkStroke* g_pIStroke;
extern HWND g_hWnd;
extern unsigned int g_tcid;
extern unsigned int g_cid;
extern tagRECT g_rcTabletInInk;
extern CMFCArray<CTabletContextInfo, CTabletContextInfo&> g_arrTCI;
extern int g_inkWidth;
extern int g_inkHeight;
extern ITabletManager* g_pTabletManager;
extern IInkManager* g_pIInkManager;
extern IInkCollect* g_pIInkCollect;
extern IInkObject* g_pIInkObject;
extern IRenderingContext* g_pIRenderingContext;
extern IRenderInk* g_pIRenderInk;
extern tagRECT g_rcInkSpace;
extern tagRECT g_rcClient;
extern CRegistryManager g_CRegistryManager;
extern CBoardManager g_CBoardManager;
extern int g_menuDifficulty;
extern int iLastChecked;
extern const char* g_badAllocMessage;
extern unsigned int dwLeftDrawDif;
extern unsigned int dwTopDrawLoc;
extern unsigned int dwTimeDigitWidth;
extern int g_aTimeDigits[3];
extern unsigned int g_dwLastTime;
extern double dSizeFactor;
extern BoardCollection g_aBeginnerBoards[];
extern BoardCollection g_aBeginnerBonusBoards[];
extern BoardCollection g_aNoviceBoards[];
extern BoardCollection g_aNoviceBonusBoards[];
extern BoardCollection g_aIntermediateBoards[];
extern BoardCollection g_aIntermediateBonusBoards[];
extern BoardCollection g_aAdvancedBoards[];
extern BoardCollection g_aAdvancedBonusBoards[];
extern BoardCollection g_aExpertBoards[];
extern BoardCollection g_aExpertBonusBoards[];
extern int iBeginnerBoardsCount;
extern int iBeginnerBonusBoardsCount;
extern int iNoviceBoardsCount;
extern int iNoviceBonusBoardsCount;
extern int iIntermediateBoardsCount;
extern int iIntermediateBonusBoardsCount;
extern int iAdvancedBoardsCount;
extern int iAdvancedBonusBoardsCount;
extern int iExpertBoardsCount;
extern int iExpertBonusBoardsCount;
extern int iBoardCollectionsCount;
extern BoardCollection* pBoardCollections[];
extern int iBoardListCount;
extern int iBonusBoardListCount;
extern BoardCollection* paBoardList;
extern BoardCollection* paBonusBoardList;
extern int iBoardCounts[];
extern BOARDHIST g_bhPrevBoards;
extern BOARDHIST g_bhPrevBonusBoards;
extern unsigned char g_BoardData[0x51C84];
extern wchar_t g_szAppName[];
extern HINSTANCE g_hInst;
extern unsigned char BoardData[0x1000];
extern int iBoardSizeBytes;
extern int g_fMouseInside;
extern int g_fLastPauseFromMenu;
extern "C" GUID WPP_ThisDir_CTLGUID_ControlGuid;
extern "C" GUID WPP_ThisDir_CTLGUID_MobTabPerfTraceProvider;
extern "C" const GUID _GUID_8cec58e7_07a1_11d9_b15e_000d56bfe6ee;
extern "C" const GUID _IID_IDirectDraw7;
extern "C" const GUID _CLSID_TpcPlatformManager;
extern "C" const GUID _IID_IUnknown;
extern "C" const GUID _IID_ITabletEventSink;
extern "C" const GUID _IID_IInkManager;
extern "C" const GUID _IID_IRenderInk;
extern "C" const GUID _IID_IInkCollect;
extern "C" const GUID _IID_ITabletManager;
extern "C" const GUID* _GUID_BARRELDOWN;
extern "C" const tagXFORM g_identityTransform;
extern "C" long __stdcall DirectDrawCreateEx(GUID* guid, void** directDraw, const GUID& iid, IUnknown* outer);
extern "C" const GUID _GUID_8cec5884_07a1_11d9_b15e_000d56bfe6ee;
