#include "dxut.h"
#include "dxutstate.h"

// FUNCTION: CHESS 0x0103bb1f
IDirect3D9* __stdcall DXUTGetD3DObject()
{
    return GetDXUTState().GetD3D();
}

// FUNCTION: CHESS 0x0103bb2b
IDirect3DDevice9* __stdcall DXUTGetD3DDevice()
{
    return GetDXUTState().GetD3DDevice();
}

// FUNCTION: CHESS 0x0103bb37
HWND__* __stdcall DXUTGetHWND()
{
    return GetDXUTState().GetHWND();
}

// FUNCTION: CHESS 0x0103bb43
const WCHAR* __stdcall DXUTGetWindowTitle()
{
    return GetDXUTState().GetWindowTitle();
}

// FUNCTION: CHESS 0x0103d080
void __stdcall DXUTSetCallbackDeviceCreated(long(__stdcall* pCallback)(IDirect3DDevice9*, const D3DSURFACE_DESC*,
                                                                       void*),
                                            void* pUserContext)
{
    GetDXUTState().SetDeviceCreatedFunc(pCallback);
    GetDXUTState().SetDeviceCreatedFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d0a7
void __stdcall DXUTSetCallbackDeviceReset(long(__stdcall* pCallback)(IDirect3DDevice9*, const D3DSURFACE_DESC*, void*),
                                          void* pUserContext)
{
    GetDXUTState().SetDeviceResetFunc(pCallback);
    GetDXUTState().SetDeviceResetFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d0ce
void __stdcall DXUTSetCallbackDeviceLost(void(__stdcall* pCallback)(void*), void* pUserContext)
{
    GetDXUTState().SetDeviceLostFunc(pCallback);
    GetDXUTState().SetDeviceLostFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d0f5
void __stdcall DXUTSetCallbackDeviceDestroyed(void(__stdcall* pCallback)(void*), void* pUserContext)
{
    GetDXUTState().SetDeviceDestroyedFunc(pCallback);
    GetDXUTState().SetDeviceDestroyedFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d11c
void __stdcall DXUTSetCallbackFrameMove(void(__stdcall* pCallback)(double, float, void*), void* pUserContext)
{
    GetDXUTState().SetFrameMoveFunc(pCallback);
    GetDXUTState().SetFrameMoveFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d143
void __stdcall DXUTSetCallbackFrameRender(void(__stdcall* pCallback)(IDirect3DDevice9*, double, float, void*),
                                          void* pUserContext)
{
    GetDXUTState().SetFrameRenderFunc(pCallback);
    GetDXUTState().SetFrameRenderFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d16a
void __stdcall DXUTSetCallbackKeyboard(void(__stdcall* pCallback)(unsigned int, bool, bool, void*), void* pUserContext)
{
    GetDXUTState().SetKeyboardFunc(pCallback);
    GetDXUTState().SetKeyboardFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d191
void __stdcall DXUTSetCallbackMouse(void(__stdcall* pCallback)(bool, bool, bool, bool, bool, int, int, int, void*),
                                    bool bIncludeMouseMove, void* pUserContext)
{
    GetDXUTState().SetMouseFunc(pCallback);
    GetDXUTState().SetNotifyOnMouseMove(bIncludeMouseMove);
    GetDXUTState().SetMouseFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d1c7
void __stdcall DXUTSetCallbackMsgProc(LRESULT(__stdcall* pCallback)(HWND, UINT, WPARAM, LPARAM, bool*, void*),
                                      void* pUserContext)
{
    GetDXUTState().SetWindowMsgFunc(pCallback);
    GetDXUTState().SetWindowMsgFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103d1ee
void __stdcall DXUTSetCallbackSceneChanged(bool(__stdcall* pCallback)(void*), void* pUserContext)
{
    GetDXUTState().SetSceneChangedFunc(pCallback);
    GetDXUTState().SetSceneChangedFuncUserContext(pUserContext);
}

// FUNCTION: CHESS 0x0103daaa
int __stdcall DXUTGetCurrentFrameNumber()
{
    return GetDXUTState().GetCurrentFrameNumber();
}

// FUNCTION: CHESS 0x0103dab6
double __stdcall DXUTGetTime()
{
    return GetDXUTState().GetTime();
}

// FUNCTION: CHESS 0x0103dac2
float __stdcall DXUTGetElapsedTime()
{
    return GetDXUTState().GetElapsedTime();
}

// FUNCTION: CHESS 0x0103dace
bool __stdcall DXUTIsFirstFrameRendered()
{
    return GetDXUTState().GetFirstFrameRendered();
}

// FUNCTION: CHESS 0x0103dada
bool __stdcall DXUTIsRenderingPaused()
{
    return GetDXUTState().GetPauseRenderingCount() > 0;
}

// FUNCTION: CHESS 0x0103daf0
bool __stdcall DXUTIsTimePaused()
{
    return GetDXUTState().GetPauseTimeCount() > 0;
}

// FUNCTION: CHESS 0x0103db06
bool __stdcall DXUTIsActive()
{
    return GetDXUTState().GetActive();
}

// FUNCTION: CHESS 0x0103db12
int __stdcall DXUTGetExitCode()
{
    return GetDXUTState().GetExitCode();
}

// FUNCTION: CHESS 0x0103db1e
bool __stdcall DXUTGetShowMsgBoxOnError()
{
    return GetDXUTState().GetShowMsgBoxOnError();
}

// FUNCTION: CHESS 0x0103db2a
bool __stdcall DXUTGetAutomation()
{
    return GetDXUTState().GetAutomation();
}

// FUNCTION: CHESS 0x0103db36
void __stdcall DXUTSetConstantFrameTime(bool bConstantFrameTime, float fTimePerFrame)
{
    if (GetDXUTState().GetOverrideConstantFrameTime())
    {
        bConstantFrameTime = GetDXUTState().GetOverrideConstantFrameTime();
        fTimePerFrame = GetDXUTState().GetOverrideConstantTimePerFrame();
    }
    GetDXUTState().SetConstantFrameTime(bConstantFrameTime);
    GetDXUTState().SetTimePerFrame(fTimePerFrame);
}

// FUNCTION: CHESS 0x0103db8f
bool __stdcall DXUTGetOverrideForceFallback()
{
    return GetDXUTState().GetOverrideForceFallback();
}

// FUNCTION: CHESS 0x0103db9b
bool __stdcall DXUTGetOverrideNoExitConfirmation()
{
    return GetDXUTState().GetOverrideNoExitConfirmation();
}

// FUNCTION: CHESS 0x0103dba7
void __stdcall DXUTSetOverrideNoExitConfirmation(bool bOverride)
{
    GetDXUTState().SetOverrideNoExitConfirmation(bOverride);
}

// FUNCTION: CHESS 0x0103dbcb
bool __stdcall DXUTGetIsPointingDeviceAbsolute()
{
    return GetDXUTState().GetPointingDeviceIsAbsolute();
}

// FUNCTION: CHESS 0x0103dbd7
Str __stdcall DXUTGetOverrideLoadGame()
{
    return GetDXUTState().GetOverrideLoadGame();
}
