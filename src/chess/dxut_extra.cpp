#include "dxut.h"
#include "dxutstate.h"
#include "dxut_enum.h"
#include <d3d9.h>
#include <string.h>
#include "str.h"
#include "dialog.h"
void __stdcall DXUTShutdown(int exitCode);
const WCHAR* __stdcall DXUTGetWindowTitle();
IDirect3DDevice9* __stdcall DXUTGetD3DDevice();

IDirect3D9* __stdcall DXUTGetD3DObject();
double __stdcall DXUTGetTime();
float __stdcall DXUTGetElapsedTime();

bool g_bMouseHidden;
POINT g_LastCursorPos;

// FUNCTION: CHESS 0x010329a7
bool __stdcall IsDeviceAcceptable(D3DCAPS9* caps, D3DFORMAT adapterFormat, D3DFORMAT backBufferFormat, void* context)
{
    (void)context;
    IDirect3D9* d3d = DXUTGetD3DObject();
    return d3d->CheckDeviceFormat(caps->AdapterOrdinal, caps->DeviceType, adapterFormat, 0x80000, D3DRTYPE_TEXTURE,
                                  backBufferFormat) >= 0;
}

// FUNCTION: CHESS 0x0103ba97
bool __stdcall DXUTGetCmdParam(wchar_t*& cmdLine, wchar_t* destination, int count)
{
    cmdLine += count;
    if (*cmdLine == L':')
    {
        cmdLine += 2;
        wcscpy_s(destination, 0x100, cmdLine);
        int max = count > 0xFF ? 0xFF : count;
        int i = 0;
        while (destination[i] && destination[i] > 0x20 && i < max)
            ++i;
        destination[i] = 0;
        cmdLine += wcslen(destination);
        return true;
    }
    destination[0] = 0;
    return false;
}

// FUNCTION: CHESS 0x0103c024
long __stdcall DXUTFindValidResolution(CD3DEnumDeviceSettingsCombo* combo, D3DDISPLAYMODE displayMode,
                                       D3DDISPLAYMODE* outMode)
{
    D3DDISPLAYMODE best = {0, 0, 0, D3DFMT_UNKNOWN};
    int minDiff = 100000;
    if (combo->Windowed != 0)
    {
        *outMode = displayMode;
        return 0;
    }
    CD3DEnumAdapterInfo* adapterInfo = combo->m_pAdapterInfo;
    int count = adapterInfo->m_displayModeList.GetSize();
    for (int i = 0; i < count; ++i)
    {
        D3DDISPLAYMODE mode = adapterInfo->m_displayModeList.GetAt(i);
        if (mode.Format == combo->AdapterFormat)
        {
            int diff = abs(static_cast<int>(mode.Width - displayMode.Width)) +
                       abs(static_cast<int>(mode.Height - displayMode.Height));
            if (diff < minDiff)
            {
                best = mode;
                minDiff = diff;
                if (!diff)
                    break;
            }
        }
    }
    if (best.Width)
    {
        *outMode = best;
        return 0;
    }
    *outMode = displayMode;
    return E_FAIL;
}

// FUNCTION: CHESS 0x0103c0e2
void __stdcall DXUTDisplayErrorMessage(int hr)
{
    wchar_t message[512];
    int exitCode = 1;
    bool showMessage = true;
    switch (hr)
    {
    case -2147219199:
        exitCode = 2;
        {
            Str text(0x92);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219198:
        exitCode = 3;
        {
            Str text(0x9E);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219196:
        exitCode = 5;
        {
            Str text(0x97);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219195:
        exitCode = 6;
        {
            Str text(0x98);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219194:
        exitCode = 7;
        {
            Str text(0x99);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219193:
    {
        Str text(0x9A);
        wcscpy_s(message, 0x200, text.text);
    }
    break;
    case -2147219192:
        exitCode = 9;
        {
            Str text(0x9B);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    case -2147219191:
        exitCode = 10;
        {
            Str text(0x95);
            wcscpy_s(message, 0x200, text.text);
        }
        break;
    default:
        showMessage = false;
        exitCode = 1;
        break;
    }
    GetDXUTState().SetExitCode(exitCode);
    bool showMsgBox = GetDXUTState().GetShowMsgBoxOnError();
    if (showMessage && showMsgBox)
    {
        const wchar_t* title = DXUTGetWindowTitle();
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), title, message, true);
    }
}

// FUNCTION: CHESS 0x0103c4e7
void __stdcall DXUTCleanup3DEnvironment(bool releaseSettings)
{
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    if (device)
    {
        GetDXUTState().SetInsideDeviceCallback(true);
        if (GetDXUTState().GetDeviceObjectsReset() == true)
        {
            void(__stdcall * deviceLost)(void*) = GetDXUTState().GetDeviceLostFunc();
            if (deviceLost)
            {
                void* context = GetDXUTState().GetDeviceLostFuncUserContext();
                deviceLost(context);
            }
            GetDXUTState().SetDeviceObjectsReset(false);
        }
        if (GetDXUTState().GetDeviceObjectsCreated() == true)
        {
            void(__stdcall * deviceDestroyed)(void*) = GetDXUTState().GetDeviceDestroyedFunc();
            if (deviceDestroyed)
            {
                void* context = GetDXUTState().GetDeviceDestroyedFuncUserContext();
                deviceDestroyed(context);
            }
            GetDXUTState().SetDeviceObjectsCreated(false);
        }
        GetDXUTState().SetInsideDeviceCallback(false);
        if (device->Release() > 0)
            DXUTDisplayErrorMessage(-2147219196);
        GetDXUTState().SetD3DDevice(0);
        if (releaseSettings)
        {
            DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
            operator delete(settings);
            GetDXUTState().SetCurrentDeviceSettings(0);
        }
        memset(GetDXUTState().GetBackBufferSurfaceDesc(), 0, sizeof(D3DSURFACE_DESC));
        memset(GetDXUTState().GetCaps(), 0, sizeof(D3DCAPS9));
        GetDXUTState().SetDeviceCreated(false);
    }
}

// FUNCTION: CHESS 0x0103cb63
void __stdcall DXUTShutdown(int exitCode)
{
    HWND hwnd = DXUTGetHWND();
    if (hwnd)
        SendMessageW(hwnd, WM_CLOSE, 0, 0);
    GetDXUTState().SetExitCode(exitCode);
    DXUTCleanup3DEnvironment(true);
    GetDXUTState().SetD3DEnumeration(0);
    IDirect3D9* d3d = DXUTGetD3DObject();
    if (d3d)
        d3d->Release();
    GetDXUTState().SetD3D(0);
}

// FUNCTION: CHESS 0x0103d325
CD3DEnumeration* __stdcall DXUTPrepareEnumerationObject(bool bEnumerate)
{
    CD3DEnumeration* enumeration = GetDXUTState().GetD3DEnumeration();
    if (!enumeration)
    {
        enumeration = DXUTGetEnumeration();
        GetDXUTState().SetD3DEnumeration(enumeration);
        bEnumerate = true;
    }
    if (bEnumerate)
    {
        IDirect3D9* d3d = DXUTGetD3DObject();
        void* context = GetDXUTState().GetIsDeviceAcceptableFuncUserContext();
        bool(__stdcall * func)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*) = GetDXUTState().GetIsDeviceAcceptableFunc();
        enumeration->Enumerate(d3d, func, context);
    }
    return enumeration;
}

// FUNCTION: CHESS 0x0103d5f4
void __stdcall DXUTPause(bool bPauseTime, bool bPauseRendering)
{
    int timeCount = GetDXUTState().GetPauseTimeCount() + (bPauseTime ? 1 : -1);
    if (timeCount < 0)
        timeCount = 0;
    GetDXUTState().SetPauseTimeCount(timeCount);
    int renderCount = GetDXUTState().GetPauseRenderingCount() + (bPauseRendering ? 1 : -1);
    if (renderCount < 0)
        renderCount = 0;
    GetDXUTState().SetPauseRenderingCount(renderCount);
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    if (timeCount > 0)
        timer->Stop();
    else
        timer->Start();
    GetDXUTState().SetRenderingPaused(renderCount > 0);
    GetDXUTState().SetTimePaused(timeCount > 0);
}

// FUNCTION: CHESS 0x0103dc64
long __stdcall DXUTGetAdapterOrdinalFromMonitor(HMONITOR monitor, UINT* adapterOrdinal)
{
    *adapterOrdinal = 0;
    CD3DEnumeration* enumeration = DXUTPrepareEnumerationObject(false);
    IDirect3D9* d3d = DXUTGetD3DObject();
    CGrowableArray<CD3DEnumAdapterInfo*>* list = enumeration->GetAdapterInfoList();
    if (list->GetSize() <= 0)
        return E_FAIL;
    for (int i = 0; i < list->GetSize(); ++i)
    {
        CD3DEnumAdapterInfo* info = list->GetAt(i);
        if (d3d->GetAdapterMonitor(info->AdapterOrdinal) == monitor)
        {
            *adapterOrdinal = info->AdapterOrdinal;
            return 0;
        }
    }
    return E_FAIL;
}

// FUNCTION: CHESS 0x0103dd60
void __stdcall DXUTMCE_MouseMove()
{
    if (g_bMouseHidden)
    {
        POINT pt;
        GetCursorPos(&pt);
        if (pt.x != g_LastCursorPos.x || pt.y != g_LastCursorPos.y)
        {
            g_bMouseHidden = false;
            GetDXUTState().SetEatMouseClicks(false);
            ShowCursor(TRUE);
        }
    }
    HWND hwnd = DXUTGetHWND();
    SetTimer(hwnd, 0x41A, 0xBB8, 0);
}

// FUNCTION: CHESS 0x0103ec6a
void __stdcall ForceRender(IDirect3DDevice9* device)
{
    double time = DXUTGetTime();
    float elapsed = DXUTGetElapsedTime();
    GetDXUTState().SetFirstFrameRendered(true);
    void(__stdcall * frameRender)(IDirect3DDevice9*, double, float, void*) = GetDXUTState().GetFrameRenderFunc();
    if (frameRender)
    {
        void* userContext = GetDXUTState().GetFrameRenderFuncUserContext();
        frameRender(device, time, elapsed, userContext);
    }
    long hr = device->Present(0, 0, 0, 0);
    if (hr == D3DERR_DEVICELOST || hr == D3DERR_DRIVERINTERNALERROR)
        GetDXUTState().SetDeviceLost(true);
}

// FUNCTION: CHESS 0x0103ecf7
void __stdcall DXUTHandleTimers()
{
    float elapsed = DXUTGetElapsedTime();
    CGrowableArray<DXUT_TIMER>* timerList = GetDXUTState().GetTimerList();
    if (timerList)
    {
        for (int i = 0; i < timerList->GetSize(); ++i)
        {
            DXUT_TIMER timer = timerList->GetAt(i);
            if (timer.bEnabled)
            {
                timer.fElapsedTime -= elapsed;
                if (timer.fElapsedTime < 0.0f)
                {
                    timer.pTimerCallback(static_cast<unsigned int>(i), timer.pUserContext);
                    timer.fElapsedTime = timer.fTimeout;
                }
                timerList->SetAt(i, timer);
            }
        }
    }
}

// FUNCTION: CHESS 0x01040db1
long __stdcall DXUTSetDeviceAntialias(bool enabled, bool* changed)
{
    if (!changed)
        return E_INVALIDARG;
    DXUTDeviceSettings settings = *GetDXUTState().GetCurrentDeviceSettings();
    if (enabled)
    {
        if (settings.MultiSampleType == 1)
        {
            *changed = false;
            return 0;
        }
        settings.Flags &= ~1u;
        settings.MultiSampleType = static_cast<D3DMULTISAMPLE_TYPE>(1);
        settings.MultiSampleQuality = 2;
    }
    else
    {
        if (!settings.MultiSampleType)
        {
            *changed = false;
            return 0;
        }
        settings.MultiSampleType = D3DMULTISAMPLE_NONE;
        settings.MultiSampleQuality = 0;
    }
    *changed = true;
    return DXUTCreateDeviceFromSettings(&settings, false, true);
}

// FUNCTION: CHESS 0x01040e2b
void __stdcall DXUTRecreateDevice()
{
    DXUTDeviceSettings settings = *GetDXUTState().GetCurrentDeviceSettings();
    DXUTCreateDeviceFromSettings(&settings, false, false);
}

// FUNCTION: CHESS 0x01040e60
unsigned int __stdcall DXUTColorChannelBits(D3DFORMAT format)
{
    unsigned int result;
    switch (format)
    {
    case D3DFMT_R8G8B8:
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
    case D3DFMT_A8B8G8R8:
        result = 8;
        break;
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
        result = 5;
        break;
    case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4:
        result = 4;
        break;
    case D3DFMT_R3G3B2:
    case D3DFMT_A8R3G3B2:
        result = 2;
        break;
    case D3DFMT_A2B10G10R10:
    case D3DFMT_A2R10G10B10:
        result = 10;
        break;
    case D3DFMT_A16B16G16R16:
        result = 16;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

// FUNCTION: CHESS 0x01040eda
unsigned int __stdcall DXUTDepthBits(D3DFORMAT format)
{
    unsigned int result;
    switch (format)
    {
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D16:
        result = 16;
        break;
    case D3DFMT_D32:
    case D3DFMT_D32F_LOCKABLE:
        result = 32;
        break;
    case D3DFMT_D15S1:
        result = 15;
        break;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D24FS8:
        result = 24;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

// FUNCTION: CHESS 0x01040f31
unsigned int __stdcall DXUTStencilBits(D3DFORMAT format)
{
    unsigned int result;
    switch (format)
    {
    case D3DFMT_D15S1:
        result = 1;
        break;
    case D3DFMT_D24S8:
    case D3DFMT_D24FS8:
        result = 8;
        break;
    case D3DFMT_D24X4S4:
        result = 4;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

static HMODULE s_d3d9Module = 0;
static IDirect3D9*(__stdcall* s_direct3DCreate9)(UINT) = 0;
static void* s_d3dPerfBeginEvent = 0;
static void* s_d3dPerfEndEvent = 0;
static void* s_d3dPerfSetMarker = 0;
static void* s_d3dPerfSetRegion = 0;
static void* s_d3dPerfQueryRepeatFrame = 0;
static void* s_d3dPerfSetOptions = 0;
static void* s_d3dPerfGetStatus = 0;

static bool __stdcall EnsureD3D9Loaded()
{
    if (!s_d3d9Module)
    {
        HMODULE module = LoadLibraryW(L"d3d9.dll");
        s_d3d9Module = module;
        if (!module)
            return false;
        s_direct3DCreate9 = reinterpret_cast<IDirect3D9*(__stdcall*)(UINT)>(GetProcAddress(module, "Direct3DCreate9"));
        s_d3dPerfBeginEvent = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_BeginEvent"));
        s_d3dPerfEndEvent = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_EndEvent"));
        s_d3dPerfSetMarker = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_SetMarker"));
        s_d3dPerfSetRegion = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_SetRegion"));
        s_d3dPerfQueryRepeatFrame = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_QueryRepeatFrame"));
        s_d3dPerfSetOptions = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_SetOptions"));
        s_d3dPerfGetStatus = reinterpret_cast<void*>(GetProcAddress(module, "D3DPERF_GetStatus"));
    }
    return true;
}

// FUNCTION: CHESS 0x01047868
IDirect3D9* __stdcall DXUT_Dynamic_Direct3DCreate9(UINT sdkVersion)
{
    if (EnsureD3D9Loaded() && s_direct3DCreate9)
        return s_direct3DCreate9(sdkVersion);
    return 0;
}
