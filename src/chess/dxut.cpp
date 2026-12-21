#include "dxut.h"
#include "dxutstate.h"
#include <d3d9.h>
#include <new>
#include <stdlib.h>
#include <time.h>

RandomThread* g_RandomThread;

// FUNCTION: CHESS 0x0103bb4f
RandomThread::RandomThread(int seed)
{
    m_value = 0;
    m_seed = seed;
    m_abortEvent = CreateEventW(0, TRUE, FALSE, 0);
    m_threadEvent = CreateEventW(0, TRUE, FALSE, 0);
    m_resultEvent = CreateEventW(0, TRUE, FALSE, 0);
    InitializeCriticalSection(&m_criticalSection);
}

// FUNCTION: CHESS 0x0103bba6
RandomThread::~RandomThread()
{
    CloseHandle(m_abortEvent);
    CloseHandle(m_threadEvent);
    CloseHandle(m_resultEvent);
    DeleteCriticalSection(&m_criticalSection);
}

// FUNCTION: CHESS 0x0103bbda
unsigned long RandomThread::ThreadProc()
{
    srand(m_seed);
    if (IsRunning())
    {
        HANDLE handles[2];
        do
        {
            handles[0] = m_threadEvent;
            handles[1] = m_abortEvent;
            WaitForMultipleObjects(2, handles, FALSE, INFINITE);
            if (!WaitForSingleObject(m_threadEvent, 0))
            {
                ResetEvent(m_threadEvent);
                m_value = rand();
                SetEvent(m_resultEvent);
            }
            if (!WaitForSingleObject(m_abortEvent, 0))
            {
                ResetEvent(m_abortEvent);
                break;
            }
        } while (IsRunning());
    }
    return 0;
}

// FUNCTION: CHESS 0x0103bc69
int RandomThread::GetRandom()
{
    EnterCriticalSection(&m_criticalSection);
    SetEvent(m_threadEvent);
    WaitForSingleObject(m_resultEvent, INFINITE);
    ResetEvent(m_resultEvent);
    int value = m_value;
    LeaveCriticalSection(&m_criticalSection);
    return value;
}

// FUNCTION: CHESS 0x0103bca5
void RandomThread::Abort()
{
    SetEvent(m_abortEvent);
    Thread::End();
}

// FUNCTION: CHESS 0x0103bcdc
void __stdcall DXUTExitRandom()
{
    g_RandomThread->Abort();
    delete g_RandomThread;
    g_RandomThread = 0;
}

// FUNCTION: CHESS 0x0103bcff
int __stdcall DXUTGetRandom()
{
    if (g_RandomThread)
        return g_RandomThread->GetRandom();
    return 0;
}

// FUNCTION: CHESS 0x0103bd11
float __stdcall DXUTGetRandomFloat()
{
    return static_cast<float>(static_cast<double>(DXUTGetRandom()) / 32767.0);
}

// FUNCTION: CHESS 0x0103da42
void __stdcall DXUTUpdateBackBufferDesc()
{
    IDirect3DDevice9* device = GetDXUTState().GetD3DDevice();
    IDirect3DSurface9* surface;
    long hr = device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surface);
    D3DSURFACE_DESC* desc = GetDXUTState().GetBackBufferSurfaceDesc();
    memset(desc, 0, sizeof(D3DSURFACE_DESC));
    if (hr >= 0)
    {
        surface->GetDesc(desc);
        if (surface)
            surface->Release();
    }
}

// FUNCTION: CHESS 0x0103da9e
const D3DSURFACE_DESC* __stdcall DXUTGetBackBufferSurfaceDesc()
{
    return GetDXUTState().GetBackBufferSurfaceDesc();
}

// FUNCTION: CHESS 0x0103dbbf
bool __stdcall DXUTGetOverrideMediaCenter()
{
    return GetDXUTState().GetOverrideMediaCenter();
}

// FUNCTION: CHESS 0x0103dbf7
int __stdcall DXUTGetDeviceAntialias()
{
    DXUTDeviceSettings settings = *GetDXUTState().GetCurrentDeviceSettings();
    return settings.MultiSampleType != 0;
}

// FUNCTION: CHESS 0x0103dc23
DXUTDeviceSettings __stdcall DXUTGetDeviceSettings()
{
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    if (settings)
        return *settings;
    DXUTDeviceSettings empty = {};
    return empty;
}

// FUNCTION: CHESS 0x0103dcc4
HMONITOR__* __stdcall DXUT_MonitorFromWindow(HWND__* hWnd, unsigned long flags)
{
    if (!GetDXUTState().GetFnMonitorFromWindow())
        return MonitorFromWindow(hWnd, flags);
    return GetDXUTState().GetFnMonitorFromWindow()(hWnd, flags);
}

// FUNCTION: CHESS 0x0103dd01
void __stdcall DXUTInitRandom()
{
    int seed = GetDXUTState().GetOverrideRandomSeed();
    if (seed == -1)
        seed = static_cast<int>(time(0));
    g_RandomThread = new RandomThread(seed);
    g_RandomThread->Begin();
}

CDXUTTimer g_DXUTTimer;
static unsigned int s_globalTimerInitialized;

// FUNCTION: CHESS 0x01047204
CDXUTTimer::CDXUTTimer()
{
    m_bUsingQPF = false;
    m_bTimerStopped = true;
    m_llQPFTicksPerSec.QuadPart = 0;
    m_llStopTime.QuadPart = 0;
    m_llLastElapsedTime.QuadPart = 0;
    m_llBaseTime.QuadPart = 0;
    LARGE_INTEGER frequency;
    m_bUsingQPF = QueryPerformanceFrequency(&frequency) != 0;
    m_llQPFTicksPerSec = frequency;
}

// FUNCTION: CHESS 0x01047250
void CDXUTTimer::Reset()
{
    if (m_bUsingQPF)
    {
        LARGE_INTEGER performanceCount;
        if (m_llStopTime.QuadPart)
            performanceCount.QuadPart = m_llStopTime.QuadPart;
        else
            QueryPerformanceCounter(&performanceCount);
        m_llStopTime.QuadPart = 0;
        m_llBaseTime.QuadPart = performanceCount.QuadPart;
        m_llLastElapsedTime.QuadPart = performanceCount.QuadPart;
        m_bTimerStopped = false;
    }
}

// FUNCTION: CHESS 0x01047296
void CDXUTTimer::Start()
{
    if (m_bUsingQPF)
    {
        LARGE_INTEGER performanceCount;
        QueryPerformanceCounter(&performanceCount);
        if (m_bTimerStopped)
            m_llBaseTime.QuadPart += performanceCount.QuadPart - m_llStopTime.QuadPart;
        m_llStopTime.QuadPart = 0;
        m_llLastElapsedTime = performanceCount;
        m_bTimerStopped = false;
    }
}

// FUNCTION: CHESS 0x010472e1
void CDXUTTimer::Stop()
{
    if (m_bUsingQPF && !m_bTimerStopped)
    {
        LARGE_INTEGER performanceCount;
        if (m_llStopTime.QuadPart)
            performanceCount.QuadPart = m_llStopTime.QuadPart;
        else
            QueryPerformanceCounter(&performanceCount);
        m_llStopTime.QuadPart = performanceCount.QuadPart;
        m_llLastElapsedTime.QuadPart = performanceCount.QuadPart;
        m_bTimerStopped = true;
    }
}

// FUNCTION: CHESS 0x01047325
double CDXUTTimer::GetAbsoluteTime()
{
    if (!m_bUsingQPF)
        return -1.0;
    LARGE_INTEGER performanceCount = m_llStopTime;
    if (!performanceCount.QuadPart)
        QueryPerformanceCounter(&performanceCount);
    return static_cast<double>(performanceCount.QuadPart) / static_cast<double>(m_llQPFTicksPerSec.QuadPart);
}

// FUNCTION: CHESS 0x01047365
double CDXUTTimer::GetAbsoluteTimeIgnoreStop()
{
    if (!m_bUsingQPF)
        return -1.0;
    LARGE_INTEGER performanceCount;
    QueryPerformanceCounter(&performanceCount);
    return static_cast<double>(performanceCount.QuadPart) / static_cast<double>(m_llQPFTicksPerSec.QuadPart);
}

// FUNCTION: CHESS 0x01047391
double CDXUTTimer::GetTime()
{
    if (!m_bUsingQPF)
        return -1.0;
    LARGE_INTEGER performanceCount;
    if (m_llStopTime.QuadPart)
        performanceCount.QuadPart = m_llStopTime.QuadPart;
    else
        QueryPerformanceCounter(&performanceCount);
    LONGLONG time = performanceCount.QuadPart - m_llBaseTime.QuadPart;
    return static_cast<double>(time) / static_cast<double>(m_llQPFTicksPerSec.QuadPart);
}

// FUNCTION: CHESS 0x010473db
double CDXUTTimer::GetElapsedTime()
{
    if (!m_bUsingQPF)
        return -1.0;
    LARGE_INTEGER performanceCount;
    if (m_llStopTime.QuadPart)
        performanceCount.QuadPart = m_llStopTime.QuadPart;
    else
        QueryPerformanceCounter(&performanceCount);
    LARGE_INTEGER elapsed;
    elapsed.QuadPart = performanceCount.QuadPart - m_llLastElapsedTime.QuadPart;
    m_llLastElapsedTime.QuadPart = performanceCount.QuadPart;
    return static_cast<double>(elapsed.QuadPart) / static_cast<double>(m_llQPFTicksPerSec.QuadPart);
}

// FUNCTION: CHESS 0x01047888
CDXUTTimer* __stdcall DXUTGetGlobalTimer()
{
    if ((s_globalTimerInitialized & 1) == 0)
    {
        s_globalTimerInitialized |= 1;
        new (&g_DXUTTimer) CDXUTTimer();
    }
    return &g_DXUTTimer;
}
