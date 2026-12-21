#include <windows.h>
#include <stdlib.h>
#include "dxut.h"
#include <d3dx9math.h>
#include "dialog.h"
#include "str.h"
#include "chess_globals.h"
#include <string.h>
#include <wchar.h>

bool __stdcall LaunchMediaCenter(bool mediaCenter)
{
    if (!mediaCenter)
        return false;
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%SystemRoot%\\ehome\\ehshell.exe", path, MAX_PATH))
        return false;
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES)
        return false;
    return reinterpret_cast<INT_PTR>(ShellExecuteW(0, L"open", path, 0, 0, SW_SHOWNORMAL)) > 32;
}

D3DXVECTOR3* WINAPI D3DXVec3TransformCoord(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV, const D3DXMATRIX* pM)
{
    float x = pV->x * pM->_11 + pV->y * pM->_21 + pV->z * pM->_31 + pM->_41;
    float y = pV->x * pM->_12 + pV->y * pM->_22 + pV->z * pM->_32 + pM->_42;
    float z = pV->x * pM->_13 + pV->y * pM->_23 + pV->z * pM->_33 + pM->_43;
    float w = pV->x * pM->_14 + pV->y * pM->_24 + pV->z * pM->_34 + pM->_44;
    pOut->x = x / w;
    pOut->y = y / w;
    pOut->z = z / w;
    return pOut;
}

namespace DialogHelper
{
void __stdcall InitMCE(const wchar_t* path)
{
    (void)path;
    LoadLocalizedStringResources();
}
}

class IControllerInterface;

CommonControllerThread::CommonControllerThread(HWND hwnd, bool mediaCenter, IControllerInterface* controller)
    : m_window(hwnd), m_mediaCenter(mediaCenter), m_controller(controller), m_contextMenuVisible(false)
{
}

CommonControllerThread::~CommonControllerThread() {}

unsigned long CommonControllerThread::ThreadProc()
{
    while (IsRunning())
        Sleep(25);
    return 0;
}
