#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include "dxut.h"
#include "dxutstate.h"
#include "dxut_enum.h"
#include "chess_globals.h"
#include "dialog.h"
#include "prefs.h"
#include <d3d9.h>
#include <d3dx9.h>
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <string.h>
#include <wchar.h>

#ifndef WM_XBUTTONDOWN
#define WM_XBUTTONDOWN 0x020B
#define WM_XBUTTONUP 0x020C
#define WM_MOUSEWHEEL 0x020A
#define MK_XBUTTON1 0x0020
#define MK_XBUTTON2 0x0040
#endif
#ifndef ICC_STANDARD_CLASSES
#define ICC_STANDARD_CLASSES 0x4000
#endif

extern bool g_bMouseHidden;
extern POINT g_LastCursorPos;
extern bool g_bThreadSafe;
extern HMENU g_MediaCenterMenu;
extern GamePrefs g_Prefs;
HMONITOR__* __stdcall DXUT_MonitorFromWindow(HWND__* hWnd, unsigned long flags);
long __stdcall DXUTGetAdapterOrdinalFromMonitor(HMONITOR monitor, UINT* adapterOrdinal);
void __stdcall DXUTSetConstantFrameTime(bool bConstantFrameTime, float fTimePerFrame);

extern UINT g_uiMCEGameMenu;

IDirect3D9* __stdcall DXUTGetD3DObject();
IDirect3DDevice9* __stdcall DXUTGetD3DDevice();
HWND__* __stdcall DXUTGetHWND();
const D3DSURFACE_DESC* __stdcall DXUTGetBackBufferSurfaceDesc();
const WCHAR* __stdcall DXUTGetWindowTitle();
bool __stdcall DXUTGetShowMsgBoxOnError();
bool __stdcall DXUTIsActive();
bool __stdcall DXUTGetOverrideMediaCenter();
bool __stdcall DXUTIsRenderingPaused();
bool __stdcall DXUTIsFirstFrameRendered();
bool __stdcall DXUTIsPointingDeviceAbsolute();
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
void __stdcall DXUTShutdown(int exitCode);
void __stdcall DXUTExitRandom();
void __stdcall DXUTUpdateBackBufferDesc();
void __stdcall DXUTUpdateFrameStats();
void __stdcall DXUTUpdateStaticFrameStats();
void __stdcall DXUTUpdateDeviceStats(D3DDEVTYPE deviceType, DWORD flags, D3DADAPTER_IDENTIFIER9* adapterIdentifier);
void __stdcall DXUTUpdateDeviceSettingsWithOverrides(DXUTDeviceSettings* settings);
void __stdcall DXUTHandleTimers();
void __stdcall DXUTCheckForWindowSizeChange();
void __stdcall DXUTCheckForWindowChangingMonitors();
void __stdcall DXUTAdjustRectToMonitor(int& left, int& top, int& width, int& height);
void __stdcall DXUTMCE_MouseMove();
double __stdcall DXUTGetTime();
void __stdcall UpdateWindowPreferences();
bool __stdcall QueryExitGame();
void __stdcall FakeKeyPress(HWND hWnd, unsigned short key, bool alt, bool ctrl, bool shift, int extraInfo);
bool __stdcall HandleWM_WINDOWPOSCHANGING(WINDOWPOS* pos, HWND hwnd, int lastBorderGripped, bool overrideMediaCenter,
                                          unsigned int snapTolerance, unsigned int minimumWindowWidth,
                                          unsigned int minimumWindowHeight, bool useCurrentContentMinimum,
                                          unsigned int currentContentWidth, unsigned int currentContentHeight);
bool __stdcall IsRTL();
long __stdcall DXUTFindValidDeviceSettings(DXUTDeviceSettings* pOut, DXUTDeviceSettings* pIn,
                                           DXUTMatchOptions* pMatchOptions);
CD3DEnumeration* __stdcall DXUTPrepareEnumerationObject(bool bEnumerate);
void __stdcall DXUTCleanup3DEnvironment(bool releaseSettings);
void __stdcall DXUTDisplayErrorMessage(int hr);
void __stdcall DXUTBindToPath(const wchar_t* path);
IDirect3D9* __stdcall DXUT_Dynamic_Direct3DCreate9(UINT sdkVersion);

#include <d3dx9core.h>

static D3DPRESENT_PARAMETERS MakePresentParameters(const DXUTDeviceSettings& settings)
{
    D3DPRESENT_PARAMETERS parameters = {};
    parameters.BackBufferWidth = settings.BackBufferWidth;
    parameters.BackBufferHeight = settings.BackBufferHeight;
    parameters.BackBufferFormat = settings.BackBufferFormat;
    parameters.BackBufferCount = settings.BackBufferCount;
    parameters.MultiSampleType = settings.MultiSampleType;
    parameters.MultiSampleQuality = settings.MultiSampleQuality;
    parameters.SwapEffect = settings.SwapEffect;
    parameters.hDeviceWindow = settings.hDeviceWindow;
    parameters.Windowed = settings.Windowed;
    parameters.EnableAutoDepthStencil = settings.DepthStencil;
    parameters.AutoDepthStencilFormat = settings.DepthStencilFormat;
    parameters.Flags = settings.Flags;
    parameters.FullScreen_RefreshRateInHz = settings.FullScreen_RefreshRateInHz;
    parameters.PresentationInterval = settings.PresentInterval;
    return parameters;
}

// FUNCTION: CHESS 0x0103decf
void __stdcall DXUTParseCommandLine()
{
    LPWSTR commandLine = GetCommandLineW();
    if (!commandLine)
        return;
    while (*commandLine && *commandLine != L' ' && *commandLine != L'\t')
        ++commandLine;
    while (*commandLine)
    {
        while (*commandLine && *commandLine <= L' ')
            ++commandLine;
        if (!*commandLine)
            break;
        bool isFlag = (*commandLine == L'/' || *commandLine == L'-');
        wchar_t destination[520];
        int i = 0;
        if (isFlag)
        {
            ++commandLine;
            while (*commandLine && *commandLine != L':' && *commandLine > L' ' && i < 511)
                destination[i++] = *commandLine++;
            destination[i] = 0;
        }
        else if (*commandLine == L'"')
        {
            ++commandLine;
            while (*commandLine && *commandLine != L'"' && i < 511)
                destination[i++] = *commandLine++;
            destination[i] = 0;
            if (*commandLine == L'"')
                ++commandLine;
        }
        else
        {
            while (*commandLine && *commandLine > L' ' && i < 511)
                destination[i++] = *commandLine++;
            destination[i] = 0;
        }
        wchar_t value[520];
        value[0] = 0;
        if (*commandLine == L':')
        {
            ++commandLine;
            int j = 0;
            if (*commandLine == L'"')
            {
                ++commandLine;
                while (*commandLine && *commandLine != L'"' && j < 511)
                    value[j++] = *commandLine++;
                if (*commandLine == L'"')
                    ++commandLine;
            }
            else
            {
                while (*commandLine && *commandLine > L' ' && j < 511)
                    value[j++] = *commandLine++;
            }
            value[j] = 0;
        }
        if (!isFlag)
        {
            Str loadGame(destination);
            GetDXUTState().SetOverrideLoadGame(loadGame);
            continue;
        }
        if (_wcsicmp(destination, L"adapter") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideAdapterOrdinal(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"forcehal") == 0)
        {
            GetDXUTState().SetOverrideForceHAL(true);
        }
        else if (_wcsicmp(destination, L"forceref") == 0)
        {
            GetDXUTState().SetOverrideForceREF(true);
        }
        else if (_wcsicmp(destination, L"forcepurehwvp") == 0)
        {
            GetDXUTState().SetOverrideForcePureHWVP(true);
        }
        else if (_wcsicmp(destination, L"forcehwvp") == 0)
        {
            GetDXUTState().SetOverrideForceHWVP(true);
        }
        else if (_wcsicmp(destination, L"forceswvp") == 0)
        {
            GetDXUTState().SetOverrideForceSWVP(true);
        }
        else if (_wcsicmp(destination, L"forcefallback") == 0)
        {
            GetDXUTState().SetOverrideForceFallback(true);
        }
        else if (_wcsicmp(destination, L"width") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideWidth(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"height") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideHeight(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"startx") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideStartX(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"starty") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideStartY(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"constantframetime") == 0)
        {
            float time = value[0] ? static_cast<float>(_wtof(value)) : 0.033300001f;
            GetDXUTState().SetOverrideConstantFrameTime(true);
            GetDXUTState().SetOverrideConstantTimePerFrame(time);
            DXUTSetConstantFrameTime(true, time);
        }
        else if (_wcsicmp(destination, L"quitafterframe") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideQuitAfterFrame(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"noerrormsgboxes") == 0)
        {
            GetDXUTState().SetShowMsgBoxOnError(false);
        }
        else if (_wcsicmp(destination, L"automation") == 0)
        {
            GetDXUTState().SetAutomation(true);
        }
        else if (_wcsicmp(destination, L"seed") == 0)
        {
            if (value[0])
                GetDXUTState().SetOverrideRandomSeed(_wtoi(value));
        }
        else if (_wcsicmp(destination, L"mce") == 0)
        {
            GetDXUTState().SetOverrideMediaCenter(true);
        }
        else
        {
            Str loadGame(destination);
            GetDXUTState().SetOverrideLoadGame(loadGame);
        }
    }
}

// FUNCTION: CHESS 0x0103e865
long __stdcall DXUTCreate3DEnvironment(IDirect3DDevice9* newDevice)
{
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    if (newDevice)
    {
        newDevice->AddRef();
    }
    else
    {
        IDirect3D9* d3d = DXUTGetD3DObject();
        DWORD quality = 0;
        if (d3d->CheckDeviceMultiSampleType(settings->AdapterOrdinal, settings->DeviceType, settings->BackBufferFormat,
                                            settings->Windowed, settings->MultiSampleType, &quality) < 0)
        {
            settings->MultiSampleType = D3DMULTISAMPLE_NONE;
            settings->MultiSampleQuality = 0;
        }
        else if (settings->MultiSampleType)
        {
            if (quality)
                settings->MultiSampleQuality = min(settings->MultiSampleQuality, quality - 1);
            else
                settings->MultiSampleQuality = 0;
        }
        D3DPRESENT_PARAMETERS parameters = MakePresentParameters(*settings);
        HRESULT hr = d3d->CreateDevice(settings->AdapterOrdinal, settings->DeviceType, DXUTGetHWND(),
                                       settings->VertexProcessing, &parameters, &newDevice);
        if (hr < 0)
        {
            if (hr == D3DERR_DEVICELOST)
            {
                GetDXUTState().SetDeviceLost(true);
                return 0;
            }
            if (hr == D3DERR_NOTAVAILABLE)
                return D3DERR_NOTAVAILABLE;
            return -2147219195;
        }
    }
    GetDXUTState().SetD3DDevice(newDevice);
    if (settings->DeviceType == D3DDEVTYPE_REF)
    {
        if (!GetDXUTState().GetExitCode())
            GetDXUTState().SetExitCode(11);
    }
    else if (settings->DeviceType == D3DDEVTYPE_HAL)
    {
        if (GetDXUTState().GetExitCode() == 11)
            GetDXUTState().SetExitCode(0);
    }
    DXUTUpdateBackBufferDesc();
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    device->GetDeviceCaps(GetDXUTState().GetCaps());
    CD3DEnumeration* enumeration = DXUTPrepareEnumerationObject(false);
    CD3DEnumAdapterInfo* adapterInfo = enumeration->GetAdapterInfo(settings->AdapterOrdinal);
    DXUTUpdateDeviceStats(settings->DeviceType, settings->VertexProcessing,
                          adapterInfo ? &adapterInfo->m_adapterIdentifier : 0);
    const D3DSURFACE_DESC* surfaceDesc = DXUTGetBackBufferSurfaceDesc();
    GetDXUTState().SetInsideDeviceCallback(true);
    long hr = 0;
    if (GetDXUTState().GetDeviceCreatedFunc())
    {
        long(__stdcall * callback)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*) =
            GetDXUTState().GetDeviceCreatedFunc();
        hr = callback(DXUTGetD3DDevice(), surfaceDesc, GetDXUTState().GetDeviceCreatedFuncUserContext());
    }
    GetDXUTState().SetInsideDeviceCallback(false);
    if (!DXUTGetD3DDevice())
        return E_FAIL;
    if (hr < 0)
        return -2147219193;
    GetDXUTState().SetDeviceObjectsCreated(true);
    GetDXUTState().SetInsideDeviceCallback(true);
    long resetResult = 0;
    if (GetDXUTState().GetDeviceResetFunc())
    {
        long(__stdcall * callback)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*) =
            GetDXUTState().GetDeviceResetFunc();
        resetResult = callback(DXUTGetD3DDevice(), surfaceDesc, GetDXUTState().GetDeviceResetFuncUserContext());
    }
    GetDXUTState().SetInsideDeviceCallback(false);
    if (!DXUTGetD3DDevice())
        return E_FAIL;
    if (resetResult < 0)
    {
        if (resetResult != D3DERR_NOTAVAILABLE)
            return -2147219192;
        return D3DERR_NOTAVAILABLE;
    }
    GetDXUTState().SetDeviceObjectsReset(true);
    return 0;
}

// FUNCTION: CHESS 0x0103eac7
long __stdcall DXUTReset3DEnvironment()
{
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    if (!device)
        return -2147219194;
    if (GetDXUTState().GetDeviceObjectsReset() == true)
    {
        GetDXUTState().SetInsideDeviceCallback(true);
        if (GetDXUTState().GetDeviceLostFunc())
        {
            void(__stdcall * callback)(void*) = GetDXUTState().GetDeviceLostFunc();
            callback(GetDXUTState().GetDeviceLostFuncUserContext());
        }
        GetDXUTState().SetDeviceObjectsReset(false);
        GetDXUTState().SetInsideDeviceCallback(false);
    }
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    HRESULT hr = E_FAIL;
    if (settings)
    {
        D3DPRESENT_PARAMETERS parameters = MakePresentParameters(*settings);
        hr = device->Reset(&parameters);
    }
    if (hr < 0)
        return hr == D3DERR_DEVICELOST ? D3DERR_DEVICELOST : -2147219194;
    DXUTUpdateBackBufferDesc();
    GetDXUTState().SetInsideDeviceCallback(true);
    const D3DSURFACE_DESC* surfaceDesc = DXUTGetBackBufferSurfaceDesc();
    long callbackResult = 0;
    if (GetDXUTState().GetDeviceResetFunc())
    {
        long(__stdcall * callback)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*) =
            GetDXUTState().GetDeviceResetFunc();
        callbackResult = callback(device, surfaceDesc, GetDXUTState().GetDeviceResetFuncUserContext());
    }
    GetDXUTState().SetInsideDeviceCallback(false);
    if (callbackResult >= 0)
    {
        GetDXUTState().SetDeviceObjectsReset(true);
        return 0;
    }
    if (callbackResult != D3DERR_NOTAVAILABLE)
        callbackResult = -2147219192;
    GetDXUTState().SetInsideDeviceCallback(true);
    if (GetDXUTState().GetDeviceLostFunc())
    {
        void(__stdcall * callback)(void*) = GetDXUTState().GetDeviceLostFunc();
        callback(GetDXUTState().GetDeviceLostFuncUserContext());
    }
    GetDXUTState().SetInsideDeviceCallback(false);
    return callbackResult;
}

// FUNCTION: CHESS 0x0103ed82
long __stdcall DXUTInit(bool parseCommandLine, bool showMsgBoxOnError)
{
    GetDXUTState().SetDXUTInitCalled(true);
    INITCOMMONCONTROLSEX controls;
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&controls);

    STICKYKEYS sticky;
    memset(&sticky, 0, sizeof(sticky));
    sticky.cbSize = sizeof(sticky);
    SystemParametersInfoW(SPI_GETSTICKYKEYS, sizeof(sticky), &sticky, 0);
    GetDXUTState().SetStartupStickyKeys(sticky);
    TOGGLEKEYS toggle;
    memset(&toggle, 0, sizeof(toggle));
    toggle.cbSize = sizeof(toggle);
    SystemParametersInfoW(SPI_GETTOGGLEKEYS, sizeof(toggle), &toggle, 0);
    GetDXUTState().SetStartupToggleKeys(toggle);
    FILTERKEYS filter;
    memset(&filter, 0, sizeof(filter));
    filter.cbSize = sizeof(filter);
    SystemParametersInfoW(SPI_GETFILTERKEYS, sizeof(filter), &filter, 0);
    GetDXUTState().SetStartupFilterKeys(filter);

    wchar_t filename[260];
    wchar_t destination[260];
    memset(filename, 0, sizeof(filename));
    memset(destination, 0, sizeof(destination));
    GetModuleFileNameW(0, filename, 260);
    filename[259] = 0;
    wchar_t* slash = wcsrchr(filename, L'\\');
    if (slash)
    {
        wcscpy_s(destination, 260, slash + 1);
        *slash = 0;
        wchar_t* dot = wcsrchr(destination, L'.');
        if (dot)
            *dot = 0;
    }
    SetCurrentDirectoryW(filename);

    wchar_t systemDir[262];
    if (GetSystemDirectoryW(systemDir, 260))
    {
        systemDir[260] = 0;
        wcscat_s(systemDir, 262, L"\\winmm.dll");
        HMODULE winmm = LoadLibraryW(systemDir);
        if (winmm)
        {
            typedef UINT(__stdcall * TimeBeginPeriodFn)(UINT);
            TimeBeginPeriodFn begin = reinterpret_cast<TimeBeginPeriodFn>(GetProcAddress(winmm, "timeBeginPeriod"));
            if (begin)
                begin(1);
            FreeLibrary(winmm);
        }
    }
    GetDXUTState().SetShowMsgBoxOnError(showMsgBoxOnError);
    if (parseCommandLine)
        DXUTParseCommandLine();
    if (!D3DXCheckVersion(32, D3DX_SDK_VERSION))
    {
        DXUTDisplayErrorMessage(-2147219191);
        return -2147219191;
    }
    if (!DXUTGetD3DObject())
    {
        IDirect3D9* d3d = DXUT_Dynamic_Direct3DCreate9(32);
        GetDXUTState().SetD3D(d3d);
        if (!d3d)
        {
            DXUTDisplayErrorMessage(-2147219199);
            return -2147219199;
        }
    }
    if (!GetSystemDirectoryW(systemDir, 260))
        return E_FAIL;
    systemDir[260] = 0;
    wcscat_s(systemDir, 262, L"\\rgb9rast.dll");
    HMODULE rasterizer = LoadLibraryW(systemDir);
    if (rasterizer)
    {
        FARPROC getSWInfo = GetProcAddress(rasterizer, "D3D9GetSWInfo");
        if (getSWInfo)
        {
            IDirect3D9* d3d = DXUTGetD3DObject();
            if (d3d->RegisterSoftwareDevice(reinterpret_cast<void*>(getSWInfo)) < 0)
                DebugLog(L"Software device failed to register.\n");
            else
                DebugLog(L"Software device successfully loaded.\n");
        }
        else
        {
            DebugLog(L"Software device failed finding initialization function.\n");
        }
    }
    else
    {
        DebugLog(L"Software device not found. [%s]\n", systemDir);
    }
    DXUTGetGlobalTimer()->Reset();
    GetDXUTState().SetDXUTInited(true);
    return 0;
}

// FUNCTION: CHESS 0x0103f0ba
long __stdcall DXUTChangeDevice(DXUTDeviceSettings* pNewDeviceSettings, IDirect3DDevice9* pNewDevice,
                                bool bForceCreateNewDevice)
{
    DXUTDeviceSettings* oldSettings = GetDXUTState().GetCurrentDeviceSettings();
    if (!DXUTGetD3DObject())
        return 1;
    DXUTDeviceSettings* newSettings = new DXUTDeviceSettings;
    if (!newSettings)
        return E_OUTOFMEMORY;
    *newSettings = *pNewDeviceSettings;
    if (GetDXUTState().GetModifyDeviceSettingsFunc())
    {
        D3DCAPS9 caps;
        DXUTGetD3DObject()->GetDeviceCaps(newSettings->AdapterOrdinal, newSettings->DeviceType, &caps);
        if (!GetDXUTState().GetModifyDeviceSettingsFunc()(newSettings, &caps,
                                                          GetDXUTState().GetModifyDeviceSettingsFuncUserContext()))
        {
            if (!oldSettings)
                DXUTDisplayErrorMessage(-2147219198);
            delete newSettings;
            return -2147467260;
        }
        if (!GetDXUTState().GetD3D())
        {
            delete newSettings;
            return 1;
        }
    }
    GetDXUTState().SetCurrentDeviceSettings(newSettings);
    DXUTPause(true, true);
    GetDXUTState().SetIgnoreSizeChange(true);
    g_bThreadSafe = (newSettings->Flags & 4) != 0;
    if (!pNewDevice && !oldSettings)
        DXUTUpdateDeviceSettingsWithOverrides(newSettings);
    bool windowedZero = !newSettings->BackBufferWidth && !newSettings->BackBufferHeight;
    bool reuse = !bForceCreateNewDevice && (!pNewDevice || pNewDevice == DXUTGetD3DDevice()) && oldSettings &&
                 oldSettings->AdapterOrdinal == newSettings->AdapterOrdinal &&
                 oldSettings->DeviceType == newSettings->DeviceType &&
                 oldSettings->VertexProcessing == newSettings->VertexProcessing;
    bool createNew = !reuse;
    if (reuse)
    {
        long hr = DXUTReset3DEnvironment();
        if (hr < 0)
        {
            if (hr == D3DERR_DEVICELOST)
                GetDXUTState().SetDeviceLost(true);
            else
                createNew = true;
        }
    }
    if (createNew)
    {
        if (oldSettings)
            DXUTCleanup3DEnvironment(false);
        long hr = DXUTCreate3DEnvironment(pNewDevice);
        if (hr < 0)
        {
            delete oldSettings;
            DXUTCleanup3DEnvironment(true);
            DXUTDisplayErrorMessage(hr);
            DXUTPause(false, false);
            GetDXUTState().SetIgnoreSizeChange(false);
            return hr;
        }
    }
    IDirect3D9* d3d = DXUTGetD3DObject();
    GetDXUTState().SetAdapterMonitor(d3d->GetAdapterMonitor(newSettings->AdapterOrdinal));
    DXUTUpdateStaticFrameStats();
    if (newSettings->Windowed && !windowedZero)
    {
        HWND hwnd = DXUTGetHWND();
        int clientWidth = 0;
        int clientHeight = 0;
        if (IsIconic(hwnd))
        {
            WINDOWPLACEMENT placement;
            memset(&placement, 0, sizeof(placement));
            placement.length = sizeof(placement);
            GetWindowPlacement(hwnd, &placement);
            if ((placement.flags & 2) && placement.showCmd == 2)
            {
                ShowWindow(hwnd, SW_RESTORE);
                RECT rect;
                GetClientRect(hwnd, &rect);
                clientWidth = rect.right - rect.left;
                clientHeight = rect.bottom - rect.top;
                ShowWindow(hwnd, SW_MINIMIZE);
            }
            else
            {
                RECT rect = {0, 0, 0, 0};
                AdjustWindowRect(&rect, GetWindowLongW(hwnd, GWL_STYLE), GetDXUTState().GetMenu() != 0);
                clientWidth =
                    rect.left + placement.rcNormalPosition.right - placement.rcNormalPosition.left - rect.right;
                clientHeight =
                    rect.top + placement.rcNormalPosition.bottom - placement.rcNormalPosition.top - rect.bottom;
            }
        }
        else
        {
            RECT rect;
            GetClientRect(hwnd, &rect);
            clientWidth = rect.right - rect.left;
            clientHeight = rect.bottom - rect.top;
        }
        if (clientWidth != static_cast<int>(newSettings->BackBufferWidth) ||
            clientHeight != static_cast<int>(newSettings->BackBufferHeight))
        {
            if (IsIconic(hwnd))
                ShowWindow(hwnd, SW_RESTORE);
            if (!IsZoomed(hwnd))
            {
                RECT rect = {0, 0, static_cast<LONG>(newSettings->BackBufferWidth),
                             static_cast<LONG>(newSettings->BackBufferHeight)};
                AdjustWindowRect(&rect, GetWindowLongW(hwnd, GWL_STYLE), GetDXUTState().GetMenu() != 0);
                SetWindowPos(hwnd, 0, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER | SWP_NOMOVE);
            }
            RECT clientRect;
            GetClientRect(hwnd, &clientRect);
            if (clientRect.right - clientRect.left != static_cast<int>(newSettings->BackBufferWidth) ||
                clientRect.bottom - clientRect.top != static_cast<int>(newSettings->BackBufferHeight))
            {
                DXUTDeviceSettings settings = DXUTGetDeviceSettings();
                settings.BackBufferWidth = 0;
                settings.BackBufferHeight = 0;
                long hr = DXUTChangeDevice(&settings, 0, false);
                if (hr < 0)
                {
                    delete oldSettings;
                    DXUTCleanup3DEnvironment(true);
                    DXUTPause(false, false);
                    GetDXUTState().SetIgnoreSizeChange(false);
                    return hr;
                }
            }
        }
    }
    if (!IsWindowVisible(DXUTGetHWND()))
        ShowWindow(DXUTGetHWND(), SW_SHOW);
    delete oldSettings;
    GetDXUTState().SetIgnoreSizeChange(false);
    DXUTPause(false, false);
    GetDXUTState().SetDeviceCreated(true);
    return 0;
}

// FUNCTION: CHESS 0x0103f500
void __stdcall DXUTCheckForWindowSizeChange()
{
    if (GetDXUTState().GetIgnoreSizeChange())
        return;
    if (!GetDXUTState().GetDeviceCreated())
        return;
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    if (!settings->Windowed)
        return;
    RECT rect;
    GetClientRect(DXUTGetHWND(), &rect);
    if (rect.right == static_cast<LONG>(settings->BackBufferWidth) &&
        rect.bottom == static_cast<LONG>(settings->BackBufferHeight))
        return;
    DXUTDeviceSettings newSettings = DXUTGetDeviceSettings();
    newSettings.BackBufferWidth = 0;
    newSettings.BackBufferHeight = 0;
    bool resized = newSettings.Windowed != 0;
    HCURSOR cursor = 0;
    if (resized)
        cursor = SetCursor(LoadCursorW(0, MAKEINTRESOURCEW(32642)));
    long hr = DXUTChangeDevice(&newSettings, 0, resized);
    if (hr < 0 && hr != D3DERR_DEVICELOST)
    {
        if (DXUTGetShowMsgBoxOnError())
        {
            DialogHelper::ShowMessageBox(0, 0xFB, 1, MAKEINTRESOURCEW(0xFFFE), DXUTGetWindowTitle(), 0, true);
        }
        ShowWindow(DXUTGetHWND(), SW_SHOWNORMAL);
        newSettings = DXUTGetDeviceSettings();
        newSettings.BackBufferWidth = 640;
        newSettings.BackBufferHeight = 480;
        hr = DXUTChangeDevice(&newSettings, 0, true);
        if (hr < 0 && hr != D3DERR_DEVICELOST)
        {
            if (g_Prefs.m_rendering >= 1)
                g_Prefs.m_rendering = 1;
            DXUTChangeDevice(&newSettings, 0, true);
        }
    }
    if (resized)
        SetCursor(cursor);
}

// FUNCTION: CHESS 0x0103f685
void __stdcall DXUTAttemptDeviceReset()
{
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    if (!device)
        return;
    HRESULT hr = device->TestCooperativeLevel();
    if (hr >= 0)
    {
        GetDXUTState().SetDeviceLost(false);
        return;
    }
    if (hr == D3DERR_DEVICELOST)
        return;
    IDirect3D9* d3d = DXUTGetD3DObject();
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    D3DDISPLAYMODE mode;
    d3d->GetAdapterDisplayMode(settings->AdapterOrdinal, &mode);
    if (settings->AdapterFormat == mode.Format)
    {
        hr = DXUTReset3DEnvironment();
        if (hr < 0)
        {
            if (hr == D3DERR_DEVICELOST)
                return;
            if (DXUTChangeDevice(settings, 0, true) < 0)
            {
                DXUTShutdown(0);
                return;
            }
        }
        GetDXUTState().SetDeviceLost(false);
        return;
    }
    DXUTMatchOptions options = {1, 1, 1, 2, 2, 2, 0, 2, 0, 0, 0, 0};
    DXUTDeviceSettings newSettings = DXUTGetDeviceSettings();
    newSettings.AdapterFormat = mode.Format;
    if (DXUTFindValidDeviceSettings(&newSettings, &newSettings, &options) < 0)
    {
        DXUTDisplayErrorMessage(-2147219198);
        DXUTShutdown(0);
        return;
    }
    if (DXUTChangeDevice(&newSettings, 0, false) < 0)
        DXUTShutdown(0);
}

// FUNCTION: CHESS 0x0103f7b1
void __stdcall DXUTRender3DEnvironment()
{
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    if (!device)
        return;
    bool deviceLost = GetDXUTState().GetDeviceLost();
    bool renderingPaused = DXUTIsRenderingPaused();
    bool active = DXUTIsActive();
    if (deviceLost || renderingPaused || !active)
    {
        Sleep(50);
        if (deviceLost && !renderingPaused)
            DXUTAttemptDeviceReset();
    }
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    double time = timer->GetTime();
    float elapsed = timer->GetElapsedTime();
    if (GetDXUTState().GetConstantFrameTime())
    {
        elapsed = GetDXUTState().GetTimePerFrame();
        time = DXUTGetTime() + elapsed;
    }
    GetDXUTState().SetTime(time);
    GetDXUTState().SetElapsedTime(elapsed);
    DXUTUpdateFrameStats();
    DXUTHandleTimers();
    void(__stdcall * frameMove)(double, float, void*) = GetDXUTState().GetFrameMoveFunc();
    if (frameMove)
        frameMove(time, elapsed, GetDXUTState().GetFrameMoveFuncUserContext());
    device = DXUTGetD3DDevice();
    if (!device)
        return;
    bool(__stdcall * sceneChanged)(void*) = GetDXUTState().GetSceneChangedFunc();
    if (sceneChanged && !sceneChanged(GetDXUTState().GetSceneChangedFuncUserContext()))
    {
        Sleep(15);
        return;
    }
    if (!GetDXUTState().GetRenderingPaused())
    {
        GetDXUTState().SetFirstFrameRendered(true);
        void(__stdcall * frameRender)(IDirect3DDevice9*, double, float, void*) = GetDXUTState().GetFrameRenderFunc();
        if (frameRender)
            frameRender(device, time, elapsed, GetDXUTState().GetFrameRenderFuncUserContext());
        device = DXUTGetD3DDevice();
        if (!device)
            return;
        HRESULT hr = device->Present(0, 0, 0, 0);
        if (hr < 0 && (hr == D3DERR_DEVICELOST || hr == D3DERR_DEVICENOTRESET))
            GetDXUTState().SetDeviceLost(true);
    }
    int frame = GetDXUTState().GetCurrentFrameNumber() + 1;
    GetDXUTState().SetCurrentFrameNumber(frame);
    if (GetDXUTState().GetOverrideQuitAfterFrame() && frame > GetDXUTState().GetOverrideQuitAfterFrame())
        DXUTShutdown(0);
}

// FUNCTION: CHESS 0x0103f9c3
void __stdcall DXUTCheckForWindowChangingMonitors()
{
    if (!GetDXUTState().GetAutoChangeAdapter() || GetDXUTState().GetIgnoreSizeChange() ||
        !GetDXUTState().GetDeviceCreated())
        return;
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    if (!settings->Windowed)
        return;
    HMONITOR monitor = DXUT_MonitorFromWindow(DXUTGetHWND(), MONITOR_DEFAULTTONEAREST);
    if (monitor == GetDXUTState().GetAdapterMonitor())
        return;
    UINT ordinal;
    if (DXUTGetAdapterOrdinalFromMonitor(monitor, &ordinal) < 0)
        return;
    DXUTDeviceSettings newSettings = DXUTGetDeviceSettings();
    newSettings.AdapterOrdinal = ordinal;
    DXUTMatchOptions options = {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
    if (DXUTFindValidDeviceSettings(&newSettings, &newSettings, &options) >= 0)
    {
        long hr = DXUTChangeDevice(&newSettings, 0, false);
        if (hr == E_ABORT)
            GetDXUTState().SetAutoChangeAdapter(false);
        else if (hr < 0)
        {
            DXUTShutdown(0);
            DXUTPause(false, false);
        }
    }
}

static LRESULT CALLBACK DXUTDefaultWindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (GetDXUTState().GetCallDefWindowProc())
    {
        if (GetDXUTState().GetMenu() || (Msg != WM_SYSCHAR && Msg != WM_SYSKEYDOWN))
            return DefWindowProcW(hWnd, Msg, wParam, lParam);
        if (wParam != 121)
            return DefWindowProcW(hWnd, Msg, wParam, lParam);
    }
    return 0;
}

// FUNCTION: CHESS 0x0103faf1
LRESULT CALLBACK DXUTStaticWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == WM_KEYDOWN || Msg == WM_SYSKEYDOWN || Msg == WM_KEYUP || Msg == WM_SYSKEYUP)
    {
        bool down = (Msg == WM_KEYDOWN || Msg == WM_SYSKEYDOWN);
        bool alt = (lParam & (1 << 29)) != 0;
        bool* keys = GetDXUTState().GetKeys();
        keys[static_cast<unsigned int>(static_cast<unsigned char>(wParam))] = down;
        if (GetDXUTState().GetKeyboardFunc())
            GetDXUTState().GetKeyboardFunc()(static_cast<unsigned int>(wParam), down, alt,
                                             GetDXUTState().GetKeyboardFuncUserContext());
    }
    if (DXUTIsActive() && !GetDXUTState().GetEatMouseClicks())
    {
        if (Msg == WM_LBUTTONDOWN || Msg == WM_LBUTTONUP || Msg == WM_RBUTTONDOWN || Msg == WM_RBUTTONUP ||
            Msg == WM_MBUTTONDOWN || Msg == WM_MBUTTONUP || Msg == WM_XBUTTONDOWN || Msg == WM_XBUTTONUP ||
            Msg == WM_MOUSEWHEEL || (GetDXUTState().GetNotifyOnMouseMove() && Msg == WM_MOUSEMOVE))
        {
            POINT point;
            if (GetCursorPos(&point))
            {
                MapWindowPoints(0, hWnd, &point, 1);
                int wheel = (Msg == WM_MOUSEWHEEL) ? static_cast<short> HIWORD(wParam) : 0;
                bool left = (wParam & MK_LBUTTON) != 0;
                bool right = (wParam & MK_RBUTTON) != 0;
                bool middle = (wParam & MK_MBUTTON) != 0;
                bool x1 = (wParam & MK_XBUTTON1) != 0;
                bool x2 = (wParam & MK_XBUTTON2) != 0;
                bool* buttons = GetDXUTState().GetMouseButtons();
                buttons[0] = left;
                buttons[1] = right;
                buttons[2] = middle;
                buttons[3] = x1;
                buttons[4] = x2;
                if (GetDXUTState().GetMouseFunc())
                    GetDXUTState().GetMouseFunc()(left, right, middle, x1, x2, wheel, point.x, point.y,
                                                  GetDXUTState().GetMouseFuncUserContext());
            }
        }
    }
    if (GetDXUTState().GetWindowMsgFunc())
    {
        bool handled = false;
        LRESULT result = GetDXUTState().GetWindowMsgFunc()(hWnd, Msg, wParam, lParam, &handled,
                                                           GetDXUTState().GetWindowMsgFuncUserContext());
        if (handled)
            return result;
    }
    if (Msg == g_uiMCEGameMenu)
    {
        if (g_bContextMenuVisible)
            FakeKeyPress(hWnd, VK_ESCAPE, false, false, false, 0);
        else
            FakeKeyPress(hWnd, 0x5D, false, false, false, 0);
        return 0;
    }
    if (Msg > WM_KEYDOWN)
    {
        if (Msg <= WM_EXITMENULOOP)
        {
            switch (Msg)
            {
            case WM_ENTERMENULOOP:
                g_bContextMenuVisible = true;
                if (g_CommonControllerThread)
                    g_CommonControllerThread->m_contextMenuVisible = true;
                DXUTPause(true, true);
                break;
            case WM_EXITMENULOOP:
                g_bContextMenuVisible = false;
                if (g_CommonControllerThread)
                    g_CommonControllerThread->m_contextMenuVisible = false;
                DXUTPause(false, false);
                break;
            case WM_TIMER:
                if (DXUTGetOverrideMediaCenter())
                {
                    if (!g_bMouseHidden)
                    {
                        GetCursorPos(&g_LastCursorPos);
                        GetDXUTState().SetEatMouseClicks(true);
                        g_bMouseHidden = true;
                        ShowCursor(FALSE);
                    }
                    KillTimer(DXUTGetHWND(), 0x41A);
                }
                break;
            case 0x120:
                return 0x10000;
            case WM_MOUSEMOVE:
                if (DXUTGetOverrideMediaCenter())
                    DXUTMCE_MouseMove();
                break;
            default:
                break;
            }
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_SIZING)
        {
            GetDXUTState().SetLastBorderGripped(static_cast<int>(wParam));
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_POWERBROADCAST)
        {
            if (wParam == PBT_APMRESUMEAUTOMATIC)
            {
                DXUTGetGlobalTimer()->Reset();
                GetDXUTState().SetLastStatsUpdateTime(0.0);
            }
            return 1;
        }
        if (Msg == WM_ENTERSIZEMOVE)
        {
            DXUTPause(true, true);
            GetDXUTState().SetInSizeMove(true);
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_EXITSIZEMOVE)
        {
            UpdateWindowPreferences();
            GetDXUTState().SetLastBorderGripped(-1);
            DXUTPause(false, false);
            DXUTCheckForWindowSizeChange();
            DXUTCheckForWindowChangingMonitors();
            GetDXUTState().SetInSizeMove(false);
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
    }
    if (Msg == WM_KEYDOWN)
    {
        if (wParam == 166)
            PostMessageW(hWnd, WM_COMMAND, 0x8007, GetMessageExtraInfo());
        return 1;
    }
    if (Msg > 0x14)
    {
        switch (Msg)
        {
        case WM_ACTIVATEAPP:
            if (wParam == TRUE)
            {
                if (!DXUTIsActive())
                {
                    GetDXUTState().SetActive(true);
                    GetDXUTState().SetEatMouseClicks(true);
                }
            }
            else if (wParam == FALSE && DXUTIsActive())
            {
                GetDXUTState().SetActive(false);
                if (DXUTGetOverrideMediaCenter())
                    ShowWindow(DXUTGetHWND(), SW_MINIMIZE);
            }
            break;
        case WM_GETMINMAXINFO:
        {
            MINMAXINFO* info = reinterpret_cast<MINMAXINFO*>(lParam);
            info->ptMinTrackSize.x = 100;
            info->ptMinTrackSize.y = 100;
            break;
        }
        case WM_WINDOWPOSCHANGING:
        {
            const D3DSURFACE_DESC* surface = DXUTGetBackBufferSurfaceDesc();
            unsigned int contentWidth = surface ? surface->Width : 0;
            unsigned int contentHeight = surface ? surface->Height : 0;
            if (HandleWM_WINDOWPOSCHANGING(reinterpret_cast<WINDOWPOS*>(lParam), 0,
                                           GetDXUTState().GetLastBorderGripped(), DXUTGetOverrideMediaCenter(), 0, 100,
                                           100, false, contentWidth, contentHeight))
                return 0;
            break;
        }
        case WM_DISPLAYCHANGE:
            if (GetDXUTState().GetMinimized())
            {
                RECT rect;
                GetClientRect(DXUTGetHWND(), &rect);
                int left = rect.left;
                int top = rect.top;
                int width = rect.right - rect.left;
                int height = rect.bottom - rect.top;
                DXUTAdjustRectToMonitor(left, top, width, height);
                rect.left = left;
                rect.top = top;
                rect.bottom = height + rect.top;
                rect.right = width + rect.left;
                bool hasMenu = GetClassLongW(DXUTGetHWND(), GCL_STYLE) != 0;
                AdjustWindowRect(&rect, GetWindowLongW(DXUTGetHWND(), GWL_STYLE), hasMenu);
                SetWindowPos(DXUTGetHWND(), 0, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                             SWP_NOZORDER);
            }
            else
            {
                DXUTCheckForWindowSizeChange();
                DXUTCheckForWindowChangingMonitors();
            }
            break;
        default:
            break;
        }
        return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
    }
    if (Msg != WM_ERASEBKGND)
    {
        if (Msg == WM_DESTROY)
        {
            PostQuitMessage(0);
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_MOVE)
        {
            UpdateWindowPreferences();
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_SIZE)
        {
            if (wParam == SIZE_MINIMIZED)
            {
                DXUTPause(true, true);
                GetDXUTState().SetMinimized(true);
                GetDXUTState().SetMaximized(false);
                UpdateWindowPreferences();
                InvalidateRect(DXUTGetHWND(), 0, TRUE);
                return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
            }
            RECT rect;
            GetClientRect(DXUTGetHWND(), &rect);
            if (!rect.top && !rect.bottom)
            {
                UpdateWindowPreferences();
                InvalidateRect(DXUTGetHWND(), 0, TRUE);
                return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
            }
            if (wParam == SIZE_MAXIMIZED)
            {
                if (GetDXUTState().GetMinimized())
                    DXUTPause(false, false);
                GetDXUTState().SetMinimized(false);
                GetDXUTState().SetMaximized(true);
            }
            else if (wParam == SIZE_RESTORED)
            {
                if (!GetDXUTState().GetMaximized())
                {
                    if (GetDXUTState().GetMinimized())
                    {
                        DXUTPause(false, false);
                        GetDXUTState().SetMinimized(false);
                    }
                    else if (GetDXUTState().GetInSizeMove())
                    {
                        UpdateWindowPreferences();
                        InvalidateRect(DXUTGetHWND(), 0, TRUE);
                        return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
                    }
                }
                GetDXUTState().SetMaximized(false);
            }
            DXUTCheckForWindowSizeChange();
            DXUTCheckForWindowChangingMonitors();
            UpdateWindowPreferences();
            InvalidateRect(DXUTGetHWND(), 0, TRUE);
            return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
        }
        if (Msg == WM_CLOSE)
        {
            if (QueryExitGame())
            {
                HMENU menu = GetMenu(hWnd);
                if (menu)
                    DestroyMenu(menu);
                DestroyWindow(hWnd);
                UnregisterClassW(L"DXUTWindow", GetDXUTState().GetHInstance());
                GetDXUTState().SetHWND(0);
            }
            return 0;
        }
        return DXUTDefaultWindowProc(hWnd, Msg, wParam, lParam);
    }
    return 1;
}

// FUNCTION: CHESS 0x01040573
long __stdcall DXUTCreateWindow(const wchar_t* strWindowTitle, HINSTANCE hInstance, HICON hIcon, HMENU hMenu, int width,
                                int height, int x, int y)
{
    GetDXUTState().SetMenu(hMenu);
    if (GetDXUTState().GetInsideDeviceCallback())
        return E_FAIL;
    GetDXUTState().SetWindowCreateCalled(true);
    if (!GetDXUTState().GetDXUTInited())
    {
        if (GetDXUTState().GetDXUTInitCalled())
            return E_FAIL;
        long hr = DXUTInit(true, true);
        if (hr < 0)
            return hr;
    }
    if (DXUTGetHWND() != 0)
        return 0;
    if (!hInstance)
        hInstance = GetModuleHandleW(0);
    GetDXUTState().SetHInstance(hInstance);
    wchar_t executablePath[MAX_PATH];
    GetModuleFileNameW(0, executablePath, MAX_PATH);
    if (!hIcon)
        hIcon = ExtractIconW(hInstance, executablePath, 0);
    WNDCLASSW wc;
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = DXUTStaticWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = hIcon;
    wc.hCursor = LoadCursorW(0, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszMenuName = 0;
    wc.lpszClassName = L"DXUTWindow";
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
    {
        DWORD error = GetLastError();
        if (static_cast<int>(error) > 0)
            return HRESULT_FROM_WIN32(error);
        return static_cast<long>(error);
    }
    int overrideX = GetDXUTState().GetOverrideStartX();
    if (overrideX != -1)
        x = overrideX;
    int overrideY = GetDXUTState().GetOverrideStartY();
    if (overrideY != -1)
        y = overrideY;
    GetDXUTState().SetWindowCreatedWithDefaultPositions(false);
    if (x == CW_USEDEFAULT && y == CW_USEDEFAULT)
        GetDXUTState().SetWindowCreatedWithDefaultPositions(true);
    int overrideWidth = GetDXUTState().GetOverrideWidth();
    if (overrideWidth)
        width = overrideWidth;
    int overrideHeight = GetDXUTState().GetOverrideHeight();
    if (overrideHeight)
        height = overrideHeight;
    RECT rect;
    SetRect(&rect, 0, 0, width, height);
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, hMenu != 0);
    wcscpy_s(reinterpret_cast<wchar_t*>(GetDXUTState().GetWindowTitle()), 256, strWindowTitle);
    if (DXUTGetOverrideMediaCenter())
    {
        g_bMouseHidden = ShowCursor(1) <= 0;
        ShowCursor(0);
        GetCursorPos(&g_LastCursorPos);
    }
    DWORD style = DXUTGetOverrideMediaCenter() ? WS_POPUP : WS_OVERLAPPEDWINDOW;
    HWND hwnd = CreateWindowExW(0, L"DXUTWindow", strWindowTitle, style, x, y, rect.right - rect.left,
                                rect.bottom - rect.top, 0, hMenu, hInstance, 0);
    if (!hwnd)
    {
        DWORD error = GetLastError();
        if (static_cast<int>(error) > 0)
            return HRESULT_FROM_WIN32(error);
        return static_cast<long>(error);
    }
    GetDXUTState().SetWindowCreated(true);
    GetDXUTState().SetHWND(hwnd);
    return 0;
}

// FUNCTION: CHESS 0x010407cb
long __stdcall DXUTCreateDevice(UINT adapterOrdinal, int width, int height,
                                bool(__stdcall* isDeviceAcceptable)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*),
                                bool(__stdcall* modifyDeviceSettings)(DXUTDeviceSettings*, const D3DCAPS9*, void*),
                                void* userContext)
{
    IDirect3D9* d3d = DXUTGetD3DObject();
    if (!d3d)
        return E_FAIL;
    UINT count = d3d->GetAdapterCount();
    for (UINT i = 0; i < count; ++i)
    {
        D3DADAPTER_IDENTIFIER9 identifier;
        if (d3d->GetAdapterIdentifier(i, 0, &identifier) >= 0 &&
            strcmp(identifier.Description, "NVIDIA NVPerfHUD") == 0)
        {
            adapterOrdinal = i;
            GetDXUTState().SetOverrideForceREF(true);
            break;
        }
    }
    if (GetDXUTState().GetInsideDeviceCallback())
        return E_FAIL;
    GetDXUTState().SetIsDeviceAcceptableFunc(isDeviceAcceptable);
    GetDXUTState().SetModifyDeviceSettingsFunc(modifyDeviceSettings);
    GetDXUTState().SetIsDeviceAcceptableFuncUserContext(userContext);
    GetDXUTState().SetModifyDeviceSettingsFuncUserContext(userContext);
    GetDXUTState().SetDeviceCreateCalled(true);
    if (!GetDXUTState().GetWindowCreated())
    {
        if (GetDXUTState().GetWindowCreateCalled())
            return E_FAIL;
        long hr = DXUTCreateWindow(L"Direct3D Window", 0, 0, 0, 640, 480, CW_USEDEFAULT, CW_USEDEFAULT);
        if (hr < 0)
            return hr;
    }
    DXUTPrepareEnumerationObject(true);
    DXUTMatchOptions options;
    memset(&options, 0, sizeof(options));
    options.eAdapterOrdinal = 1;
    options.eResolution = 2;
    DXUTDeviceSettings settings;
    memset(&settings, 0, sizeof(settings));
    settings.AdapterOrdinal = adapterOrdinal;
    settings.BackBufferWidth = width;
    settings.BackBufferHeight = height;
    settings.Windowed = TRUE;
    if (GetDXUTState().GetOverrideWidth())
        settings.BackBufferWidth = GetDXUTState().GetOverrideWidth();
    if (GetDXUTState().GetOverrideHeight())
        settings.BackBufferHeight = GetDXUTState().GetOverrideHeight();
    if (GetDXUTState().GetOverrideAdapterOrdinal() != -1)
        settings.AdapterOrdinal = GetDXUTState().GetOverrideAdapterOrdinal();
    if (GetDXUTState().GetOverrideForceHAL())
    {
        settings.DeviceType = D3DDEVTYPE_HAL;
        options.eDeviceType = 1;
    }
    if (GetDXUTState().GetOverrideForceREF())
    {
        settings.DeviceType = D3DDEVTYPE_REF;
        options.eDeviceType = 1;
    }
    if (GetDXUTState().GetOverrideForcePureHWVP())
    {
        settings.VertexProcessing = 0x50;
        options.eVertexProcessing = 1;
    }
    else if (GetDXUTState().GetOverrideForceHWVP())
    {
        settings.VertexProcessing = 0x40;
        options.eVertexProcessing = 1;
    }
    else if (GetDXUTState().GetOverrideForceSWVP())
    {
        settings.VertexProcessing = 0x20;
        options.eVertexProcessing = 1;
    }
    long hr = DXUTFindValidDeviceSettings(&settings, &settings, &options);
    if (hr < 0)
    {
        DXUTDisplayErrorMessage(static_cast<int>(hr));
        return hr;
    }
    hr = DXUTChangeDevice(&settings, 0, false);
    if (hr < 0)
    {
        DXUTDeviceSettings* current = GetDXUTState().GetCurrentDeviceSettings();
        delete current;
        GetDXUTState().SetCurrentDeviceSettings(0);
        return hr;
    }
    return 0;
}

// FUNCTION: CHESS 0x01040bc4
long __stdcall DXUTMainLoop(HACCEL hAccTable)
{
    if (GetDXUTState().GetInsideDeviceCallback() || GetDXUTState().GetInsideMainloop())
    {
        if (!GetDXUTState().GetExitCode() || GetDXUTState().GetExitCode() == 11)
            GetDXUTState().SetExitCode(1);
        return E_FAIL;
    }
    GetDXUTState().SetInsideMainloop(true);
    if (!GetDXUTState().GetDeviceCreated())
    {
        if (!GetDXUTState().GetDeviceCreateCalled())
        {
            long hr = DXUTCreateDevice(0, 640, 480, 0, 0, 0);
            if (hr < 0)
            {
                if (!GetDXUTState().GetExitCode() || GetDXUTState().GetExitCode() == 11)
                    GetDXUTState().SetExitCode(1);
                return hr;
            }
        }
    }
    if (!GetDXUTState().GetDXUTInited() || !GetDXUTState().GetWindowCreated() || !GetDXUTState().GetDeviceCreated())
    {
        if (!GetDXUTState().GetExitCode() || GetDXUTState().GetExitCode() == 11)
            GetDXUTState().SetExitCode(1);
        return E_FAIL;
    }
    HWND hWnd = DXUTGetHWND();
    MSG msg;
    msg.message = 0;
    PeekMessageW(&msg, 0, 0, 0, PM_NOREMOVE);
    while (msg.message != WM_QUIT)
    {
        if (PeekMessageW(&msg, 0, 0, 0, PM_REMOVE))
        {
            if (!hAccTable || !hWnd || !TranslateAcceleratorW(hWnd, hAccTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        else
        {
            DXUTRender3DEnvironment();
            GetDXUTState().SetEatMouseClicks(false);
        }
    }
    if (hAccTable)
        DestroyAcceleratorTable(hAccTable);
    GetDXUTState().SetInsideMainloop(false);
    return 0;
}

namespace
{
int AbsDifference(int left, int right)
{
    int difference = left - right;
    return difference < 0 ? -difference : difference;
}

void GetWindowRectFromContentAreaRect(const RECT* content, RECT* windowRect, HWND window, HWND overlappedWindow)
{
    RECT adjusted = *content;
    LONG style = GetWindowLongW(window, GWL_STYLE);
    AdjustWindowRect(&adjusted, static_cast<DWORD>(style), GetMenu(window) != 0);
    SetRect(windowRect, 0, 0, adjusted.right - adjusted.left, adjusted.bottom - adjusted.top);
    if (overlappedWindow)
    {
        RECT overlapped;
        GetWindowRect(overlappedWindow, &overlapped);
        windowRect->bottom += overlapped.top - overlapped.bottom;
    }
}

void GetWindowDimensionsFromContentAreaDimensions(unsigned int width, unsigned int height, unsigned int* windowWidth,
                                                  unsigned int* windowHeight, HWND window, HWND overlappedWindow)
{
    RECT content;
    RECT windowRect;
    SetRect(&content, 0, 0, static_cast<int>(width), static_cast<int>(height));
    GetWindowRectFromContentAreaRect(&content, &windowRect, window, overlappedWindow);
    *windowWidth = static_cast<unsigned int>(windowRect.right - windowRect.left);
    *windowHeight = static_cast<unsigned int>(windowRect.bottom - windowRect.top);
}

void GetContentAreaRectTheoretical(const RECT* windowRect, RECT* contentRect, HWND window, HWND overlappedWindow)
{
    RECT emptyRect;
    RECT frameRect;
    SetRect(&emptyRect, 0, 0, 0, 0);
    GetWindowRectFromContentAreaRect(&emptyRect, &frameRect, window, overlappedWindow);
    int width = (windowRect->right - windowRect->left) - (frameRect.right - frameRect.left);
    int height = (windowRect->bottom - windowRect->top) - (frameRect.bottom - frameRect.top);
    SetRect(contentRect, 0, 0, width, height);
}

void GetContentAreaDimensionsTheoretical(unsigned int width, unsigned int height, unsigned int* contentWidth,
                                         unsigned int* contentHeight, HWND window, HWND overlappedWindow)
{
    RECT windowRect;
    RECT contentRect;
    SetRect(&windowRect, 0, 0, static_cast<int>(width), static_cast<int>(height));
    GetContentAreaRectTheoretical(&windowRect, &contentRect, window, overlappedWindow);
    *contentWidth = static_cast<unsigned int>(contentRect.right - contentRect.left);
    *contentHeight = static_cast<unsigned int>(contentRect.bottom - contentRect.top);
}

bool SnapWindowPos(WINDOWPOS* pos, int grip, unsigned int tolerance, unsigned int targetWidth,
                   unsigned int targetHeight)
{
    int widthDifference = AbsDifference(pos->cx, static_cast<int>(targetWidth));
    int heightDifference = AbsDifference(pos->cy, static_cast<int>(targetHeight));
    if (grip == 8 || grip == 5 || grip == 7 || grip == 4)
    {
        if (widthDifference >= static_cast<int>(tolerance) && heightDifference >= static_cast<int>(tolerance))
            return false;
    }
    else if (grip == 6 || grip == 3 || grip == 1 || grip == 2)
    {
        if (widthDifference >= static_cast<int>(tolerance) || heightDifference >= static_cast<int>(tolerance))
            return false;
    }
    else
    {
        return false;
    }

    int right = pos->x + pos->cx;
    int bottom = pos->y + pos->cy;
    switch (grip)
    {
    case 1:
    case 7:
        pos->x = right - static_cast<int>(targetWidth);
        break;
    case 3:
    case 5:
        pos->y = bottom - static_cast<int>(targetHeight);
        break;
    case 4:
        pos->x = right - static_cast<int>(targetWidth);
        pos->y = bottom - static_cast<int>(targetHeight);
        break;
    default:
        break;
    }
    pos->cx = static_cast<int>(targetWidth);
    pos->cy = static_cast<int>(targetHeight);
    return true;
}

void ValidateOnMonitor(WINDOWPOS* pos, int grip)
{
    if (grip != 4 && grip != 3 && grip != 5)
        return;
    MONITORINFO info;
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    HMONITOR monitor = MonitorFromWindow(pos->hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &info))
        return;
    int captionHeight = GetSystemMetrics(SM_CYCAPTION);
    int maximumTop = info.rcWork.bottom - captionHeight;
    if (pos->y > maximumTop)
        pos->y = maximumTop;
    if (pos->y < info.rcWork.top)
        pos->y = info.rcWork.top;
}

void AppendKeyInput(INPUT* inputs, unsigned int& count, unsigned short virtualKey, DWORD flags, int extraInfo)
{
    INPUT& input = inputs[count++];
    memset(&input, 0, sizeof(input));
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = virtualKey;
    input.ki.dwFlags = flags;
    input.ki.dwExtraInfo = static_cast<ULONG_PTR>(static_cast<unsigned int>(extraInfo));
}
}

void __stdcall FakeKeyPress(HWND hWnd, unsigned short key, bool alt, bool ctrl, bool shift, int extraInfo)
{
    HWND foreground = GetForegroundWindow();
    if (foreground != hWnd)
    {
        HWND parent = GetParent(foreground);
        while (parent && parent != hWnd)
            parent = GetParent(parent);
        if (parent != hWnd)
            return;
    }

    INPUT inputs[8];
    memset(inputs, 0, sizeof(inputs));
    unsigned int count = 0;
    if (alt)
        AppendKeyInput(inputs, count, VK_MENU, 0, extraInfo);
    if (ctrl)
        AppendKeyInput(inputs, count, VK_CONTROL, 0, extraInfo);
    if (shift)
        AppendKeyInput(inputs, count, VK_SHIFT, 0, extraInfo);
    AppendKeyInput(inputs, count, key, 0, extraInfo);
    AppendKeyInput(inputs, count, key, KEYEVENTF_KEYUP, extraInfo);
    if (shift)
        AppendKeyInput(inputs, count, VK_SHIFT, KEYEVENTF_KEYUP, extraInfo);
    if (ctrl)
        AppendKeyInput(inputs, count, VK_CONTROL, KEYEVENTF_KEYUP, extraInfo);
    if (alt)
        AppendKeyInput(inputs, count, VK_MENU, KEYEVENTF_KEYUP, extraInfo);
    SendInput(count, inputs, sizeof(INPUT));
}

bool __stdcall HandleWM_WINDOWPOSCHANGING(WINDOWPOS* pos, HWND hwnd, int lastBorderGripped, bool overrideMediaCenter,
                                          unsigned int snapTolerance, unsigned int minimumWindowWidth,
                                          unsigned int minimumWindowHeight, bool useCurrentContentMinimum,
                                          unsigned int currentContentWidth, unsigned int currentContentHeight)
{
    if (!pos)
        return false;
    if (IsIconic(pos->hwnd) || IsZoomed(pos->hwnd))
        return false;
    if (overrideMediaCenter)
        return false;
    if (pos->flags & SWP_NOSIZE)
        return false;

    int grip = lastBorderGripped;
    if (grip == -1)
        grip = 8;

    unsigned int minimumContentWidth = 0;
    unsigned int minimumContentHeight = 0;
    GetContentAreaDimensionsTheoretical(minimumWindowWidth, minimumWindowHeight, &minimumContentWidth,
                                        &minimumContentHeight, pos->hwnd, hwnd);
    if (useCurrentContentMinimum)
    {
        minimumContentWidth = currentContentWidth;
        minimumContentHeight = currentContentHeight;
    }

    float aspect = static_cast<float>(currentContentHeight) / static_cast<float>(currentContentWidth);
    unsigned int proposedContentWidth = 0;
    unsigned int proposedContentHeight = 0;
    GetContentAreaDimensionsTheoretical(static_cast<unsigned int>(pos->cx), static_cast<unsigned int>(pos->cy),
                                        &proposedContentWidth, &proposedContentHeight, pos->hwnd, hwnd);

    bool adjustX = false;
    bool adjustY = false;
    switch (grip)
    {
    case 1:
    case 2:
    case 7:
    case 8:
        proposedContentHeight =
            static_cast<unsigned int>(static_cast<int>(static_cast<float>(proposedContentWidth) * aspect));
        break;
    case 3:
    case 6:
        proposedContentWidth =
            static_cast<unsigned int>(static_cast<int>(static_cast<float>(proposedContentHeight) / aspect));
        break;
    case 4:
    case 5:
        adjustX = true;
        adjustY = true;
        proposedContentHeight =
            static_cast<unsigned int>(static_cast<int>(static_cast<float>(proposedContentWidth) * aspect));
        break;
    default:
        break;
    }

    if (proposedContentHeight < minimumContentHeight || proposedContentWidth < minimumContentWidth)
    {
        if (grip == 5 || grip == 2 || grip == 8)
            adjustX = false;
        if (grip == 7 || grip == 1 || grip == 4)
            adjustX = true;
        if (grip == 5 || grip == 3 || grip == 4)
            adjustY = true;
        proposedContentWidth = minimumContentWidth;
        proposedContentHeight = minimumContentHeight;
    }

    unsigned int windowWidth = 0;
    unsigned int windowHeight = 0;
    GetWindowDimensionsFromContentAreaDimensions(proposedContentWidth, proposedContentHeight, &windowWidth,
                                                 &windowHeight, pos->hwnd, hwnd);
    if (adjustX)
        pos->x += pos->cx - static_cast<int>(windowWidth);
    if (adjustY)
        pos->y += pos->cy - static_cast<int>(windowHeight);
    pos->cx = static_cast<int>(windowWidth);
    pos->cy = static_cast<int>(windowHeight);

    unsigned int targetWidth = 0;
    unsigned int targetHeight = 0;
    GetWindowDimensionsFromContentAreaDimensions(currentContentWidth, currentContentHeight, &targetWidth, &targetHeight,
                                                 pos->hwnd, hwnd);
    if (!SnapWindowPos(pos, grip, snapTolerance, targetWidth, targetHeight))
    {
        GetWindowDimensionsFromContentAreaDimensions(currentContentWidth * 2, currentContentHeight * 2, &targetWidth,
                                                     &targetHeight, pos->hwnd, hwnd);
        SnapWindowPos(pos, grip, snapTolerance, targetWidth, targetHeight);
    }
    ValidateOnMonitor(pos, grip);
    return false;
}
