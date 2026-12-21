#include "dxutstate.h"

void __stdcall DXUTShutdown(int exitCode);

CRITICAL_SECTION g_DXUTCritSection;
bool g_bDXUTStateCritInitialized;

// FUNCTION: CHESS 0x0103949d
DXUTLock::DXUTLock()
{
    if (g_bDXUTStateCritInitialized)
        EnterCriticalSection(&g_DXUTCritSection);
}

// FUNCTION: CHESS 0x010394cd
void DXUTState::Create()
{
    g_bDXUTStateCritInitialized = true;
    InitializeCriticalSection(&g_DXUTCritSection);
    m_state.m_nOverrideStartX = -1;
    m_state.m_nOverrideStartY = -1;
    m_state.m_nOverrideAdapterOrdinal = -1;
    m_state.m_bAutoChangeAdapter = 1;
    m_state.m_bShowMsgBoxOnError = 1;
    m_state.m_bActive = 1;
    m_state.m_bCallDefWindowProc = 1;
    m_state.m_nOverrideRandomSeed = -1;
    m_state.m_bOverrideForceFallback = 0;
    m_state.m_bOverrideNoExitConfirmation = 0;
    m_state.m_bOverrideMediaCenter = 0;
    m_state.m_OverrideLoadGame = L"";
    m_state.m_nLastBorderGripped = -1;
    HMODULE hModule = GetModuleHandleW(L"USER32");
    if (hModule)
    {
        OSVERSIONINFOA versionInfo = {};
        versionInfo.dwOSVersionInfoSize = sizeof versionInfo;
        GetVersionExA(&versionInfo);
        bool isNT = versionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT;
        m_state.m_pFnGetSystemMetrics =
            reinterpret_cast<int(__stdcall*)(int)>(GetProcAddress(hModule, "GetSystemMetrics"));
        m_state.m_pFnMonitorFromWindow =
            reinterpret_cast<HMONITOR(__stdcall*)(HWND, unsigned long)>(GetProcAddress(hModule, "MonitorFromWindow"));
        if (isNT)
            m_state.m_pFnGetMonitorInfo =
                reinterpret_cast<int(__stdcall*)(HMONITOR, LPMONITORINFO)>(GetProcAddress(hModule, "GetMonitorInfoW"));
        else
            m_state.m_pFnGetMonitorInfo =
                reinterpret_cast<int(__stdcall*)(HMONITOR, LPMONITORINFO)>(GetProcAddress(hModule, "GetMonitorInfoA"));
    }
}

// FUNCTION: CHESS 0x01039619
void DXUTState::SetD3D(IDirect3D9* value)
{
    DXUTLock lock;
    m_state.m_pD3D = value;
}

// FUNCTION: CHESS 0x01039647
IDirect3D9* DXUTState::GetD3D()
{
    DXUTLock lock;
    return m_state.m_pD3D;
}

// FUNCTION: CHESS 0x01039673
void DXUTState::SetD3DDevice(IDirect3DDevice9* value)
{
    DXUTLock lock;
    m_state.m_pD3DDevice = value;
}

// FUNCTION: CHESS 0x010396a2
IDirect3DDevice9* DXUTState::GetD3DDevice()
{
    DXUTLock lock;
    return m_state.m_pD3DDevice;
}

// FUNCTION: CHESS 0x010396cf
void DXUTState::SetD3DEnumeration(CD3DEnumeration* value)
{
    DXUTLock lock;
    m_state.m_pD3DEnumeration = value;
}

// FUNCTION: CHESS 0x010396fe
CD3DEnumeration* DXUTState::GetD3DEnumeration()
{
    DXUTLock lock;
    return m_state.m_pD3DEnumeration;
}

// FUNCTION: CHESS 0x0103972b
void DXUTState::SetCurrentDeviceSettings(DXUTDeviceSettings* value)
{
    DXUTLock lock;
    m_state.m_pCurrentDeviceSettings = value;
}

// FUNCTION: CHESS 0x0103975a
DXUTDeviceSettings* DXUTState::GetCurrentDeviceSettings()
{
    DXUTLock lock;
    return m_state.m_pCurrentDeviceSettings;
}

// FUNCTION: CHESS 0x01039787
D3DSURFACE_DESC* DXUTState::GetBackBufferSurfaceDesc()
{
    DXUTLock lock;
    return &m_state.m_backBufferSurfaceDesc;
}

// FUNCTION: CHESS 0x010397b4
D3DCAPS9* DXUTState::GetCaps()
{
    DXUTLock lock;
    return &m_state.m_caps;
}

// FUNCTION: CHESS 0x010397e1
void DXUTState::SetHWND(HWND value)
{
    DXUTLock lock;
    m_state.m_hWnd = value;
}

// FUNCTION: CHESS 0x01039813
HWND DXUTState::GetHWND()
{
    DXUTLock lock;
    return m_state.m_hWnd;
}

// FUNCTION: CHESS 0x01039843
void DXUTState::SetAdapterMonitor(HMONITOR value)
{
    DXUTLock lock;
    m_state.m_hAdapterMonitor = value;
}

// FUNCTION: CHESS 0x01039875
HMONITOR DXUTState::GetAdapterMonitor()
{
    DXUTLock lock;
    return m_state.m_hAdapterMonitor;
}

// FUNCTION: CHESS 0x010398a5
void DXUTState::SetMenu(HMENU value)
{
    DXUTLock lock;
    m_state.m_hMenu = value;
}

// FUNCTION: CHESS 0x010398d7
HMENU DXUTState::GetMenu()
{
    DXUTLock lock;
    return m_state.m_hMenu;
}

// FUNCTION: CHESS 0x01039907
void DXUTState::SetMinimized(bool value)
{
    DXUTLock lock;
    m_state.m_bMinimized = value;
}

// FUNCTION: CHESS 0x01039939
bool DXUTState::GetMinimized()
{
    DXUTLock lock;
    return m_state.m_bMinimized;
}

// FUNCTION: CHESS 0x0103996b
void DXUTState::SetMaximized(bool value)
{
    DXUTLock lock;
    m_state.m_bMaximized = value;
}

// FUNCTION: CHESS 0x0103999d
bool DXUTState::GetMaximized()
{
    DXUTLock lock;
    return m_state.m_bMaximized;
}

// FUNCTION: CHESS 0x010399cf
void DXUTState::SetIgnoreSizeChange(bool value)
{
    DXUTLock lock;
    m_state.m_bIgnoreSizeChange = value;
}

// FUNCTION: CHESS 0x01039a01
bool DXUTState::GetIgnoreSizeChange()
{
    DXUTLock lock;
    return m_state.m_bIgnoreSizeChange;
}

// FUNCTION: CHESS 0x01039a33
void DXUTState::SetTime(double value)
{
    DXUTLock lock;
    m_state.m_Time = value;
}

// FUNCTION: CHESS 0x01039a65
double DXUTState::GetTime()
{
    DXUTLock lock;
    return m_state.m_Time;
}

// FUNCTION: CHESS 0x01039a9b
void DXUTState::SetElapsedTime(float value)
{
    DXUTLock lock;
    m_state.m_ElapsedTime = value;
}

// FUNCTION: CHESS 0x01039acd
float DXUTState::GetElapsedTime()
{
    DXUTLock lock;
    return m_state.m_ElapsedTime;
}

// FUNCTION: CHESS 0x01039b02
void DXUTState::SetHInstance(HINSTANCE value)
{
    DXUTLock lock;
    m_state.m_hInstance = value;
}

// FUNCTION: CHESS 0x01039b34
HINSTANCE DXUTState::GetHInstance()
{
    DXUTLock lock;
    return m_state.m_hInstance;
}

// FUNCTION: CHESS 0x01039b64
void DXUTState::SetLastStatsUpdateTime(double value)
{
    DXUTLock lock;
    m_state.m_LastStatsUpdateTime = value;
}

// FUNCTION: CHESS 0x01039b96
double DXUTState::GetLastStatsUpdateTime()
{
    DXUTLock lock;
    return m_state.m_LastStatsUpdateTime;
}

// FUNCTION: CHESS 0x01039bcc
void DXUTState::SetLastStatsUpdateFrames(unsigned long value)
{
    DXUTLock lock;
    m_state.m_LastStatsUpdateFrames = value;
}

// FUNCTION: CHESS 0x01039bfe
unsigned long DXUTState::GetLastStatsUpdateFrames()
{
    DXUTLock lock;
    return m_state.m_LastStatsUpdateFrames;
}

// FUNCTION: CHESS 0x01039c2e
void DXUTState::SetFPS(float value)
{
    DXUTLock lock;
    m_state.m_fFPS = value;
}

// FUNCTION: CHESS 0x01039c60
void DXUTState::SetCurrentFrameNumber(int value)
{
    DXUTLock lock;
    m_state.m_nCurrentFrame = value;
}

// FUNCTION: CHESS 0x01039c92
int DXUTState::GetCurrentFrameNumber()
{
    DXUTLock lock;
    return m_state.m_nCurrentFrame;
}

// FUNCTION: CHESS 0x01039cc2
bool DXUTState::GetCallDefWindowProc()
{
    DXUTLock lock;
    return m_state.m_bCallDefWindowProc;
}

// FUNCTION: CHESS 0x01039cf4
void DXUTState::SetStartupStickyKeys(STICKYKEYS value)
{
    DXUTLock lock;
    m_state.m_StartupStickyKeys = value;
}

// FUNCTION: CHESS 0x01039d2f
void DXUTState::SetStartupToggleKeys(TOGGLEKEYS value)
{
    DXUTLock lock;
    m_state.m_StartupToggleKeys = value;
}

// FUNCTION: CHESS 0x01039d6a
void DXUTState::SetStartupFilterKeys(FILTERKEYS value)
{
    DXUTLock lock;
    m_state.m_StartupFilterKeys = value;
}

// FUNCTION: CHESS 0x01039da3
void DXUTState::SetShowMsgBoxOnError(bool value)
{
    DXUTLock lock;
    m_state.m_bShowMsgBoxOnError = value;
}

// FUNCTION: CHESS 0x01039dd5
bool DXUTState::GetShowMsgBoxOnError()
{
    DXUTLock lock;
    return m_state.m_bShowMsgBoxOnError;
}

// FUNCTION: CHESS 0x01039e07
void DXUTState::SetConstantFrameTime(bool value)
{
    DXUTLock lock;
    m_state.m_bConstantFrameTime = value;
}

// FUNCTION: CHESS 0x01039e39
bool DXUTState::GetConstantFrameTime()
{
    DXUTLock lock;
    return m_state.m_bConstantFrameTime;
}

// FUNCTION: CHESS 0x01039e6b
void DXUTState::SetTimePerFrame(float value)
{
    DXUTLock lock;
    m_state.m_TimePerFrame = value;
}

// FUNCTION: CHESS 0x01039e9d
float DXUTState::GetTimePerFrame()
{
    DXUTLock lock;
    return m_state.m_TimePerFrame;
}

// FUNCTION: CHESS 0x01039ed2
void DXUTState::SetAutoChangeAdapter(bool value)
{
    DXUTLock lock;
    m_state.m_bAutoChangeAdapter = value;
}

// FUNCTION: CHESS 0x01039f04
bool DXUTState::GetAutoChangeAdapter()
{
    DXUTLock lock;
    return m_state.m_bAutoChangeAdapter;
}

// FUNCTION: CHESS 0x01039f36
void DXUTState::SetWindowCreatedWithDefaultPositions(bool value)
{
    DXUTLock lock;
    m_state.m_bWindowCreatedWithDefaultPositions = value;
}

// FUNCTION: CHESS 0x01039f68
void DXUTState::SetExitCode(int value)
{
    DXUTLock lock;
    m_state.m_nExitCode = value;
}

// FUNCTION: CHESS 0x01039f9a
int DXUTState::GetExitCode()
{
    DXUTLock lock;
    return m_state.m_nExitCode;
}

// FUNCTION: CHESS 0x01039fca
void DXUTState::SetDXUTInited(bool value)
{
    DXUTLock lock;
    m_state.m_bDXUTInited = value;
}

// FUNCTION: CHESS 0x01039ffc
bool DXUTState::GetDXUTInited()
{
    DXUTLock lock;
    return m_state.m_bDXUTInited;
}

// FUNCTION: CHESS 0x0103a02e
void DXUTState::SetWindowCreated(bool value)
{
    DXUTLock lock;
    m_state.m_bWindowCreated = value;
}

// FUNCTION: CHESS 0x0103a060
bool DXUTState::GetWindowCreated()
{
    DXUTLock lock;
    return m_state.m_bWindowCreated;
}

// FUNCTION: CHESS 0x0103a092
void DXUTState::SetDeviceCreated(bool value)
{
    DXUTLock lock;
    m_state.m_bDeviceCreated = value;
}

// FUNCTION: CHESS 0x0103a0c4
bool DXUTState::GetDeviceCreated()
{
    DXUTLock lock;
    return m_state.m_bDeviceCreated;
}

// FUNCTION: CHESS 0x0103a0f6
void DXUTState::SetDXUTInitCalled(bool value)
{
    DXUTLock lock;
    m_state.m_bDXUTInitCalled = value;
}

// FUNCTION: CHESS 0x0103a128
bool DXUTState::GetDXUTInitCalled()
{
    DXUTLock lock;
    return m_state.m_bDXUTInitCalled;
}

// FUNCTION: CHESS 0x0103a15a
void DXUTState::SetWindowCreateCalled(bool value)
{
    DXUTLock lock;
    m_state.m_bWindowCreateCalled = value;
}

// FUNCTION: CHESS 0x0103a18c
bool DXUTState::GetWindowCreateCalled()
{
    DXUTLock lock;
    return m_state.m_bWindowCreateCalled;
}

// FUNCTION: CHESS 0x0103a1be
void DXUTState::SetDeviceCreateCalled(bool value)
{
    DXUTLock lock;
    m_state.m_bDeviceCreateCalled = value;
}

// FUNCTION: CHESS 0x0103a1f0
bool DXUTState::GetDeviceCreateCalled()
{
    DXUTLock lock;
    return m_state.m_bDeviceCreateCalled;
}

// FUNCTION: CHESS 0x0103a222
void DXUTState::SetInsideDeviceCallback(bool value)
{
    DXUTLock lock;
    m_state.m_bInsideDeviceCallback = value;
}

// FUNCTION: CHESS 0x0103a254
bool DXUTState::GetInsideDeviceCallback()
{
    DXUTLock lock;
    return m_state.m_bInsideDeviceCallback;
}

// FUNCTION: CHESS 0x0103a286
void DXUTState::SetInsideMainloop(bool value)
{
    DXUTLock lock;
    m_state.m_bInsideMainloop = value;
}

// FUNCTION: CHESS 0x0103a2b8
bool DXUTState::GetInsideMainloop()
{
    DXUTLock lock;
    return m_state.m_bInsideMainloop;
}

// FUNCTION: CHESS 0x0103a2ea
void DXUTState::SetDeviceObjectsCreated(bool value)
{
    DXUTLock lock;
    m_state.m_bDeviceObjectsCreated = value;
}

// FUNCTION: CHESS 0x0103a31c
bool DXUTState::GetDeviceObjectsCreated()
{
    DXUTLock lock;
    return m_state.m_bDeviceObjectsCreated;
}

// FUNCTION: CHESS 0x0103a34e
void DXUTState::SetDeviceObjectsReset(bool value)
{
    DXUTLock lock;
    m_state.m_bDeviceObjectsReset = value;
}

// FUNCTION: CHESS 0x0103a380
bool DXUTState::GetDeviceObjectsReset()
{
    DXUTLock lock;
    return m_state.m_bDeviceObjectsReset;
}

// FUNCTION: CHESS 0x0103a3b2
void DXUTState::SetActive(bool value)
{
    DXUTLock lock;
    m_state.m_bActive = value;
}

// FUNCTION: CHESS 0x0103a3e4
bool DXUTState::GetActive()
{
    DXUTLock lock;
    return m_state.m_bActive;
}

// FUNCTION: CHESS 0x0103a416
void DXUTState::SetRenderingPaused(bool value)
{
    DXUTLock lock;
    m_state.m_bRenderingPaused = value;
}

// FUNCTION: CHESS 0x0103a448
bool DXUTState::GetRenderingPaused()
{
    DXUTLock lock;
    return m_state.m_bRenderingPaused;
}

// FUNCTION: CHESS 0x0103a47a
void DXUTState::SetTimePaused(bool value)
{
    DXUTLock lock;
    m_state.m_bTimePaused = value;
}

// FUNCTION: CHESS 0x0103a4ac
void DXUTState::SetPauseRenderingCount(int value)
{
    DXUTLock lock;
    m_state.m_nPauseRenderingCount = value;
}

// FUNCTION: CHESS 0x0103a4de
int DXUTState::GetPauseRenderingCount()
{
    DXUTLock lock;
    return m_state.m_nPauseRenderingCount;
}

// FUNCTION: CHESS 0x0103a50e
void DXUTState::SetPauseTimeCount(int value)
{
    DXUTLock lock;
    m_state.m_nPauseTimeCount = value;
}

// FUNCTION: CHESS 0x0103a540
int DXUTState::GetPauseTimeCount()
{
    DXUTLock lock;
    return m_state.m_nPauseTimeCount;
}

// FUNCTION: CHESS 0x0103a570
void DXUTState::SetDeviceLost(bool value)
{
    DXUTLock lock;
    m_state.m_bDeviceLost = value;
}

// FUNCTION: CHESS 0x0103a5a2
bool DXUTState::GetDeviceLost()
{
    DXUTLock lock;
    return m_state.m_bDeviceLost;
}

// FUNCTION: CHESS 0x0103a5d4
void DXUTState::SetNotifyOnMouseMove(bool value)
{
    DXUTLock lock;
    m_state.m_bNotifyOnMouseMove = value;
}

// FUNCTION: CHESS 0x0103a606
bool DXUTState::GetNotifyOnMouseMove()
{
    DXUTLock lock;
    return m_state.m_bNotifyOnMouseMove;
}

// FUNCTION: CHESS 0x0103a638
void DXUTState::SetAutomation(bool value)
{
    DXUTLock lock;
    m_state.m_bAutomation = value;
}

// FUNCTION: CHESS 0x0103a66a
bool DXUTState::GetAutomation()
{
    DXUTLock lock;
    return m_state.m_bAutomation;
}

// FUNCTION: CHESS 0x0103a69c
void DXUTState::SetInSizeMove(bool value)
{
    DXUTLock lock;
    m_state.m_bInSizeMove = value;
}

// FUNCTION: CHESS 0x0103a6ce
bool DXUTState::GetInSizeMove()
{
    DXUTLock lock;
    return m_state.m_bInSizeMove;
}

// FUNCTION: CHESS 0x0103a700
void DXUTState::SetLastBorderGripped(int value)
{
    DXUTLock lock;
    m_state.m_nLastBorderGripped = value;
}

// FUNCTION: CHESS 0x0103a732
int DXUTState::GetLastBorderGripped()
{
    DXUTLock lock;
    return m_state.m_nLastBorderGripped;
}

// FUNCTION: CHESS 0x0103a762
void DXUTState::SetPointingDeviceIsAbsolute(bool value)
{
    DXUTLock lock;
    m_state.m_bPointingDeviceIsAbsolute = value;
}

// FUNCTION: CHESS 0x0103a794
bool DXUTState::GetPointingDeviceIsAbsolute()
{
    DXUTLock lock;
    return m_state.m_bPointingDeviceIsAbsolute;
}

// FUNCTION: CHESS 0x0103a7c6
void DXUTState::SetOverrideAdapterOrdinal(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideAdapterOrdinal = value;
}

// FUNCTION: CHESS 0x0103a7f8
int DXUTState::GetOverrideAdapterOrdinal()
{
    DXUTLock lock;
    return m_state.m_nOverrideAdapterOrdinal;
}

// FUNCTION: CHESS 0x0103a828
void DXUTState::SetOverrideStartX(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideStartX = value;
}

// FUNCTION: CHESS 0x0103a85a
int DXUTState::GetOverrideStartX()
{
    DXUTLock lock;
    return m_state.m_nOverrideStartX;
}

// FUNCTION: CHESS 0x0103a88a
void DXUTState::SetOverrideStartY(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideStartY = value;
}

// FUNCTION: CHESS 0x0103a8bc
int DXUTState::GetOverrideStartY()
{
    DXUTLock lock;
    return m_state.m_nOverrideStartY;
}

// FUNCTION: CHESS 0x0103a8ec
void DXUTState::SetOverrideWidth(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideWidth = value;
}

// FUNCTION: CHESS 0x0103a91e
int DXUTState::GetOverrideWidth()
{
    DXUTLock lock;
    return m_state.m_nOverrideWidth;
}

// FUNCTION: CHESS 0x0103a94e
void DXUTState::SetOverrideHeight(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideHeight = value;
}

// FUNCTION: CHESS 0x0103a980
int DXUTState::GetOverrideHeight()
{
    DXUTLock lock;
    return m_state.m_nOverrideHeight;
}

// FUNCTION: CHESS 0x0103a9b0
void DXUTState::SetOverrideForceHAL(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForceHAL = value;
}

// FUNCTION: CHESS 0x0103a9e2
bool DXUTState::GetOverrideForceHAL()
{
    DXUTLock lock;
    return m_state.m_bOverrideForceHAL;
}

// FUNCTION: CHESS 0x0103aa14
void DXUTState::SetOverrideForceREF(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForceREF = value;
}

// FUNCTION: CHESS 0x0103aa46
bool DXUTState::GetOverrideForceREF()
{
    DXUTLock lock;
    return m_state.m_bOverrideForceREF;
}

// FUNCTION: CHESS 0x0103aa78
void DXUTState::SetOverrideForcePureHWVP(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForcePureHWVP = value;
}

// FUNCTION: CHESS 0x0103aaaa
bool DXUTState::GetOverrideForcePureHWVP()
{
    DXUTLock lock;
    return m_state.m_bOverrideForcePureHWVP;
}

// FUNCTION: CHESS 0x0103aadc
void DXUTState::SetOverrideForceHWVP(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForceHWVP = value;
}

// FUNCTION: CHESS 0x0103ab0e
bool DXUTState::GetOverrideForceHWVP()
{
    DXUTLock lock;
    return m_state.m_bOverrideForceHWVP;
}

// FUNCTION: CHESS 0x0103ab40
void DXUTState::SetOverrideForceSWVP(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForceSWVP = value;
}

// FUNCTION: CHESS 0x0103ab72
bool DXUTState::GetOverrideForceSWVP()
{
    DXUTLock lock;
    return m_state.m_bOverrideForceSWVP;
}

// FUNCTION: CHESS 0x0103aba4
void DXUTState::SetOverrideConstantFrameTime(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideConstantFrameTime = value;
}

// FUNCTION: CHESS 0x0103abd6
bool DXUTState::GetOverrideConstantFrameTime()
{
    DXUTLock lock;
    return m_state.m_bOverrideConstantFrameTime;
}

// FUNCTION: CHESS 0x0103ac08
void DXUTState::SetOverrideConstantTimePerFrame(float value)
{
    DXUTLock lock;
    m_state.m_fOverrideConstantTimePerFrame = value;
}

// FUNCTION: CHESS 0x0103ac3a
float DXUTState::GetOverrideConstantTimePerFrame()
{
    DXUTLock lock;
    return m_state.m_fOverrideConstantTimePerFrame;
}

// FUNCTION: CHESS 0x0103ac6f
void DXUTState::SetOverrideQuitAfterFrame(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideQuitAfterFrame = value;
}

// FUNCTION: CHESS 0x0103aca1
int DXUTState::GetOverrideQuitAfterFrame()
{
    DXUTLock lock;
    return m_state.m_nOverrideQuitAfterFrame;
}

// FUNCTION: CHESS 0x0103acd1
void DXUTState::SetOverrideRandomSeed(int value)
{
    DXUTLock lock;
    m_state.m_nOverrideRandomSeed = value;
}

// FUNCTION: CHESS 0x0103ad03
int DXUTState::GetOverrideRandomSeed()
{
    DXUTLock lock;
    return m_state.m_nOverrideRandomSeed;
}

// FUNCTION: CHESS 0x0103ad33
void DXUTState::SetOverrideForceFallback(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideForceFallback = value;
}

// FUNCTION: CHESS 0x0103ad65
bool DXUTState::GetOverrideForceFallback()
{
    DXUTLock lock;
    return m_state.m_bOverrideForceFallback;
}

// FUNCTION: CHESS 0x0103ad97
void DXUTState::SetOverrideNoExitConfirmation(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideNoExitConfirmation = value;
}

// FUNCTION: CHESS 0x0103adc9
bool DXUTState::GetOverrideNoExitConfirmation()
{
    DXUTLock lock;
    return m_state.m_bOverrideNoExitConfirmation;
}

// FUNCTION: CHESS 0x0103adfb
void DXUTState::SetOverrideMediaCenter(bool value)
{
    DXUTLock lock;
    m_state.m_bOverrideMediaCenter = value;
}

// FUNCTION: CHESS 0x0103ae2d
bool DXUTState::GetOverrideMediaCenter()
{
    DXUTLock lock;
    return m_state.m_bOverrideMediaCenter;
}

// FUNCTION: CHESS 0x0103ae5f
void DXUTState::SetOverrideLoadGame(Str value)
{
    DXUTLock lock;
    m_state.m_OverrideLoadGame = value;
}

// FUNCTION: CHESS 0x0103aeb4
Str DXUTState::GetOverrideLoadGame()
{
    DXUTLock lock;
    return m_state.m_OverrideLoadGame;
}

// FUNCTION: CHESS 0x0103af00
void DXUTState::SetIsDeviceAcceptableFunc(bool(__stdcall* func)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*))
{
    DXUTLock lock;
    m_state.m_pfnIsDeviceAcceptableFunc = func;
}

// FUNCTION: CHESS 0x0103af32
bool(__stdcall* DXUTState::GetIsDeviceAcceptableFunc())(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*)
{
    DXUTLock lock;
    return m_state.m_pfnIsDeviceAcceptableFunc;
}

// FUNCTION: CHESS 0x0103af62
void DXUTState::SetModifyDeviceSettingsFunc(bool(__stdcall* func)(DXUTDeviceSettings*, const D3DCAPS9*, void*))
{
    DXUTLock lock;
    m_state.m_pfnModifyDeviceSettingsFunc = func;
}

// FUNCTION: CHESS 0x0103af94
bool(__stdcall* DXUTState::GetModifyDeviceSettingsFunc())(DXUTDeviceSettings*, const D3DCAPS9*, void*)
{
    DXUTLock lock;
    return m_state.m_pfnModifyDeviceSettingsFunc;
}

// FUNCTION: CHESS 0x0103afc4
void DXUTState::SetDeviceCreatedFunc(long(__stdcall* func)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*))
{
    DXUTLock lock;
    m_state.m_pfnDeviceCreatedFunc = func;
}

// FUNCTION: CHESS 0x0103aff6
long(__stdcall* DXUTState::GetDeviceCreatedFunc())(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*)
{
    DXUTLock lock;
    return m_state.m_pfnDeviceCreatedFunc;
}

// FUNCTION: CHESS 0x0103b026
void DXUTState::SetDeviceResetFunc(long(__stdcall* func)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*))
{
    DXUTLock lock;
    m_state.m_pfnDeviceResetFunc = func;
}

// FUNCTION: CHESS 0x0103b058
long(__stdcall* DXUTState::GetDeviceResetFunc())(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*)
{
    DXUTLock lock;
    return m_state.m_pfnDeviceResetFunc;
}

// FUNCTION: CHESS 0x0103b088
void DXUTState::SetDeviceLostFunc(void(__stdcall* func)(void*))
{
    DXUTLock lock;
    m_state.m_pfnDeviceLostFunc = func;
}

// FUNCTION: CHESS 0x0103b0ba
void(__stdcall* DXUTState::GetDeviceLostFunc())(void*)
{
    DXUTLock lock;
    return m_state.m_pfnDeviceLostFunc;
}

// FUNCTION: CHESS 0x0103b0ea
void DXUTState::SetDeviceDestroyedFunc(void(__stdcall* func)(void*))
{
    DXUTLock lock;
    m_state.m_pfnDeviceDestroyedFunc = func;
}

// FUNCTION: CHESS 0x0103b11c
void(__stdcall* DXUTState::GetDeviceDestroyedFunc())(void*)
{
    DXUTLock lock;
    return m_state.m_pfnDeviceDestroyedFunc;
}

// FUNCTION: CHESS 0x0103b14c
void DXUTState::SetFrameMoveFunc(void(__stdcall* func)(double, float, void*))
{
    DXUTLock lock;
    m_state.m_pfnFrameMoveFunc = func;
}

// FUNCTION: CHESS 0x0103b17e
void(__stdcall* DXUTState::GetFrameMoveFunc())(double, float, void*)
{
    DXUTLock lock;
    return m_state.m_pfnFrameMoveFunc;
}

// FUNCTION: CHESS 0x0103b1ae
void DXUTState::SetFrameRenderFunc(void(__stdcall* func)(IDirect3DDevice9*, double, float, void*))
{
    DXUTLock lock;
    m_state.m_pfnFrameRenderFunc = func;
}

// FUNCTION: CHESS 0x0103b1e0
void(__stdcall* DXUTState::GetFrameRenderFunc())(IDirect3DDevice9*, double, float, void*)
{
    DXUTLock lock;
    return m_state.m_pfnFrameRenderFunc;
}

// FUNCTION: CHESS 0x0103b210
void DXUTState::SetKeyboardFunc(void(__stdcall* func)(unsigned int, bool, bool, void*))
{
    DXUTLock lock;
    m_state.m_pfnKeyboardFunc = func;
}

// FUNCTION: CHESS 0x0103b242
void(__stdcall* DXUTState::GetKeyboardFunc())(unsigned int, bool, bool, void*)
{
    DXUTLock lock;
    return m_state.m_pfnKeyboardFunc;
}

// FUNCTION: CHESS 0x0103b272
void DXUTState::SetMouseFunc(void(__stdcall* func)(bool, bool, bool, bool, bool, int, int, int, void*))
{
    DXUTLock lock;
    m_state.m_pfnMouseFunc = func;
}

// FUNCTION: CHESS 0x0103b2a4
void(__stdcall* DXUTState::GetMouseFunc())(bool, bool, bool, bool, bool, int, int, int, void*)
{
    DXUTLock lock;
    return m_state.m_pfnMouseFunc;
}

// FUNCTION: CHESS 0x0103b2d4
void DXUTState::SetWindowMsgFunc(LRESULT(__stdcall* func)(HWND, UINT, WPARAM, LPARAM, bool*, void*))
{
    DXUTLock lock;
    m_state.m_pfnWindowMsgFunc = func;
}

// FUNCTION: CHESS 0x0103b306
LRESULT(__stdcall* DXUTState::GetWindowMsgFunc())(HWND, UINT, WPARAM, LPARAM, bool*, void*)
{
    DXUTLock lock;
    return m_state.m_pfnWindowMsgFunc;
}

// FUNCTION: CHESS 0x0103b336
void DXUTState::SetSceneChangedFunc(bool(__stdcall* func)(void*))
{
    DXUTLock lock;
    m_state.m_pfnSceneChangedFunc = func;
}

// FUNCTION: CHESS 0x0103b368
bool(__stdcall* DXUTState::GetSceneChangedFunc())(void*)
{
    DXUTLock lock;
    return m_state.m_pfnSceneChangedFunc;
}

// FUNCTION: CHESS 0x0103b398
HMONITOR(__stdcall* DXUTState::GetFnMonitorFromWindow())(HWND, unsigned long)
{
    DXUTLock lock;
    return m_state.m_pFnMonitorFromWindow;
}

// FUNCTION: CHESS 0x0103b3c8
void DXUTState::SetIsDeviceAcceptableFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_IsDeviceAcceptableFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b3fa
void* DXUTState::GetIsDeviceAcceptableFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_IsDeviceAcceptableFuncUserContext;
}

// FUNCTION: CHESS 0x0103b42a
void DXUTState::SetModifyDeviceSettingsFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_ModifyDeviceSettingsFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b45c
void* DXUTState::GetModifyDeviceSettingsFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_ModifyDeviceSettingsFuncUserContext;
}

// FUNCTION: CHESS 0x0103b48c
void DXUTState::SetDeviceCreatedFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_DeviceCreatedFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b4be
void* DXUTState::GetDeviceCreatedFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_DeviceCreatedFuncUserContext;
}

// FUNCTION: CHESS 0x0103b4ee
void DXUTState::SetDeviceResetFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_DeviceResetFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b520
void* DXUTState::GetDeviceResetFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_DeviceResetFuncUserContext;
}

// FUNCTION: CHESS 0x0103b550
void DXUTState::SetDeviceLostFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_DeviceLostFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b582
void* DXUTState::GetDeviceLostFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_DeviceLostFuncUserContext;
}

// FUNCTION: CHESS 0x0103b5b2
void DXUTState::SetDeviceDestroyedFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_DeviceDestroyedFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b5e4
void* DXUTState::GetDeviceDestroyedFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_DeviceDestroyedFuncUserContext;
}

// FUNCTION: CHESS 0x0103b614
void DXUTState::SetFrameMoveFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_FrameMoveFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b646
void* DXUTState::GetFrameMoveFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_FrameMoveFuncUserContext;
}

// FUNCTION: CHESS 0x0103b676
void DXUTState::SetFrameRenderFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_FrameRenderFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b6a8
void* DXUTState::GetFrameRenderFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_FrameRenderFuncUserContext;
}

// FUNCTION: CHESS 0x0103b6d8
void DXUTState::SetKeyboardFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_KeyboardFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b70a
void* DXUTState::GetKeyboardFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_KeyboardFuncUserContext;
}

// FUNCTION: CHESS 0x0103b73a
void DXUTState::SetMouseFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_MouseFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b76c
void* DXUTState::GetMouseFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_MouseFuncUserContext;
}

// FUNCTION: CHESS 0x0103b79c
void DXUTState::SetWindowMsgFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_WindowMsgFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b7ce
void* DXUTState::GetWindowMsgFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_WindowMsgFuncUserContext;
}

// FUNCTION: CHESS 0x0103b7fe
void DXUTState::SetSceneChangedFuncUserContext(void* value)
{
    DXUTLock lock;
    m_state.m_SceneChangedFuncUserContext = value;
}

// FUNCTION: CHESS 0x0103b830
void* DXUTState::GetSceneChangedFuncUserContext()
{
    DXUTLock lock;
    return m_state.m_SceneChangedFuncUserContext;
}

// FUNCTION: CHESS 0x0103b860
CGrowableArray<DXUT_TIMER>* DXUTState::GetTimerList()
{
    DXUTLock lock;
    return m_state.m_pTimerList;
}

// FUNCTION: CHESS 0x0103b890
bool* DXUTState::GetKeys()
{
    DXUTLock lock;
    return m_state.m_keys;
}

// FUNCTION: CHESS 0x0103b8c0
bool* DXUTState::GetMouseButtons()
{
    DXUTLock lock;
    return m_state.m_mouseButtons;
}

// FUNCTION: CHESS 0x0103b8f0
WCHAR* DXUTState::GetStaticFrameStats()
{
    DXUTLock lock;
    return m_state.m_szStaticFrameStats;
}

// FUNCTION: CHESS 0x0103b920
WCHAR* DXUTState::GetFrameStats()
{
    DXUTLock lock;
    return m_state.m_szFrameStats;
}

// FUNCTION: CHESS 0x0103b950
WCHAR* DXUTState::GetDeviceStats()
{
    DXUTLock lock;
    return m_state.m_szDeviceStats;
}

// FUNCTION: CHESS 0x0103b980
WCHAR* DXUTState::GetWindowTitle()
{
    DXUTLock lock;
    return m_state.m_szWindowTitle;
}

// FUNCTION: CHESS 0x0103b9b0
void DXUTState::SetFirstFrameRendered(bool value)
{
    DXUTLock lock;
    m_state.m_bFirstFrameRendered = value;
}

// FUNCTION: CHESS 0x0103b9e2
bool DXUTState::GetFirstFrameRendered()
{
    DXUTLock lock;
    return m_state.m_bFirstFrameRendered;
}

// FUNCTION: CHESS 0x0103ba14
void DXUTState::SetEatMouseClicks(bool value)
{
    DXUTLock lock;
    m_state.m_bEatMouseClicks = value;
}

// FUNCTION: CHESS 0x0103ba46
bool DXUTState::GetEatMouseClicks()
{
    DXUTLock lock;
    return m_state.m_bEatMouseClicks;
}

// FUNCTION: CHESS 0x0103ba78

// FUNCTION: CHESS 0x0103ba8c
DXUTState::STATE::~STATE() {}

// FUNCTION: CHESS 0x0103bed0
DXUTState::DXUTState() : m_state()
{
    Create();
}

// FUNCTION: CHESS 0x0103cbc3
void DXUTState::Destroy()
{
    DXUTShutdown(0);
    DeleteCriticalSection(&g_DXUTCritSection);
}

// FUNCTION: CHESS 0x0103d012
DXUTState::~DXUTState()
{
    Destroy();
}

// FUNCTION: CHESS 0x0103d041
DXUTState& __stdcall GetDXUTState()
{
#ifdef __MINGW32__
    static DXUTState* state = new DXUTState();
    return *state;
#else
    static DXUTState state;
    return state;
#endif
}
