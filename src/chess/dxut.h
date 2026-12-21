#pragma once

#include <windows.h>
#include <d3d9.h>

class CDXUTTimer
{
  public:
    CDXUTTimer();
    void Reset();
    void Start();
    void Stop();
    double GetAbsoluteTime();
    double GetAbsoluteTimeIgnoreStop();
    double GetTime();
    double GetElapsedTime();

  private:
    bool m_bUsingQPF;
    bool m_bTimerStopped;
    LARGE_INTEGER m_llQPFTicksPerSec;
    LARGE_INTEGER m_llStopTime;
    LARGE_INTEGER m_llLastElapsedTime;
    LARGE_INTEGER m_llBaseTime;
};

struct HWND__;

struct DXUTDeviceSettings
{
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    DWORD VertexProcessing;
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    UINT MultiSampleQuality;
    D3DSWAPEFFECT SwapEffect;
    HWND__* hDeviceWindow;
    BOOL Windowed;
    BOOL DepthStencil;
    D3DFORMAT DepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT PresentInterval;
};

struct DXUTMatchOptions
{
    UINT eAdapterOrdinal;
    UINT eDeviceType;
    UINT eAdapterFormat;
    UINT eVertexProcessing;
    UINT eResolution;
    UINT eBackBufferCount;
    UINT eMultiSample;
    UINT eSwapEffect;
    UINT eDepthFormat;
    UINT eStencilFormat;
    UINT eFlags;
    UINT ePresentInterval;
};

class Thread
{
  public:
    Thread();
    virtual ~Thread();
    void Begin();
    void End();
    bool IsRunning() const;
    virtual unsigned long ThreadProc();

  private:
    HANDLE m_hThread;
    DWORD m_threadId;
    bool m_running;
};

class RandomThread : public Thread
{
  public:
    RandomThread(int seed);
    virtual ~RandomThread();
    virtual unsigned long ThreadProc();
    int GetRandom();
    void Abort();

  private:
    HANDLE m_abortEvent;
    HANDLE m_threadEvent;
    HANDLE m_resultEvent;
    CRITICAL_SECTION m_criticalSection;
    int m_value;
    int m_seed;
};

extern RandomThread* g_RandomThread;
extern CDXUTTimer g_DXUTTimer;

CDXUTTimer* __stdcall DXUTGetGlobalTimer();
DXUTDeviceSettings __stdcall DXUTGetDeviceSettings();
extern DXUTDeviceSettings g_DeviceSettings;
long __stdcall DXUTCreateDeviceFromSettings(DXUTDeviceSettings* settings, bool preserveWindow, bool clipWindow);
const wchar_t* __stdcall DXUTD3DFormatToString(D3DFORMAT format, bool bWithPrefix);
HWND__* __stdcall DXUTGetHWND();
const D3DSURFACE_DESC* __stdcall DXUTGetBackBufferSurfaceDesc();
int __stdcall DXUTGetRandom();
float __stdcall DXUTGetRandomFloat();
void __stdcall DXUTExitRandom();
bool __stdcall DXUTGetOverrideMediaCenter();

struct CD3DEnumDeviceSettingsCombo;
struct CD3DEnumDeviceInfo;
void __stdcall DXUTBuildOptimalDeviceSettings(DXUTDeviceSettings* pOptimal, DXUTDeviceSettings* pSettings,
                                              DXUTMatchOptions* pMatchOptions);
bool __stdcall DXUTDoesDeviceComboMatchPreserveOptions(CD3DEnumDeviceSettingsCombo* pCombo,
                                                       DXUTDeviceSettings* pSettings, DXUTMatchOptions* pMatchOptions);
float __stdcall DXUTRankDeviceCombo(CD3DEnumDeviceSettingsCombo* pCombo, DXUTDeviceSettings* pSettings,
                                    D3DDISPLAYMODE* pDisplayMode);
void __stdcall DXUTBuildValidDeviceSettings(DXUTDeviceSettings* pSettings, CD3DEnumDeviceSettingsCombo* pCombo,
                                            DXUTDeviceSettings* pInputSettings, DXUTMatchOptions* pMatchOptions);
void __stdcall DXUTCheckIsPointingDeviceAbsolute();
long __stdcall DXUTFindValidDeviceSettings(DXUTDeviceSettings* pOut, DXUTDeviceSettings* pIn,
                                           DXUTMatchOptions* pMatchOptions);
void __stdcall DXUTUpdateDeviceSettingsWithOverrides(DXUTDeviceSettings* pSettings);
void __stdcall DXUTUpdateDeviceStats(D3DDEVTYPE deviceType, DWORD flags, D3DADAPTER_IDENTIFIER9* adapterIdentifier);
void __stdcall DXUTUpdateFrameStats();
void __stdcall DXUTUpdateStaticFrameStats();
void __stdcall DXUTAdjustRectToMonitor(int& left, int& top, int& width, int& height);

long __stdcall DXUTCreateWindow(const wchar_t* strWindowTitle, HINSTANCE hInstance, HICON hIcon, HMENU hMenu, int width,
                                int height, int x, int y);
long __stdcall DXUTCreateDevice(UINT adapterOrdinal, int width, int height,
                                bool(__stdcall* isDeviceAcceptable)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*),
                                bool(__stdcall* modifyDeviceSettings)(DXUTDeviceSettings*, const D3DCAPS9*, void*),
                                void* userContext);
long __stdcall DXUTMainLoop(HACCEL hAccTable);
long __stdcall DXUTInit(bool bParseCommandLine, bool bShowMsgBoxOnError);
LRESULT CALLBACK DXUTStaticWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
void __stdcall DXUTRender3DEnvironment();
void __stdcall DXUTCheckForWindowSizeChange();
void __stdcall DXUTAttemptDeviceReset();
void __stdcall DXUTCheckForWindowChangingMonitors();
long __stdcall DXUTChangeDevice(DXUTDeviceSettings* pNewDeviceSettings, IDirect3DDevice9* pNewDevice,
                                bool bForceCreateNewDevice);
long __stdcall DXUTCreate3DEnvironment(IDirect3DDevice9* pNewDevice);
long __stdcall DXUTReset3DEnvironment();
void __stdcall DXUTParseCommandLine();
