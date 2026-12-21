#pragma once
#include <windows.h>

#if defined(_MSC_VER) && _MSC_VER == 1400 && !defined(NTDDI_VISTA)
extern "C"
{
    __declspec(dllimport) BOOL WINAPI SetProcessDPIAware();
    __declspec(dllimport) HRESULT WINAPI RegisterApplicationRestart(PCWSTR commandLine, DWORD flags);
    __declspec(dllimport) HRESULT WINAPI RegisterApplicationRecoveryCallback(DWORD(WINAPI* callback)(PVOID),
                                                                             PVOID context, DWORD interval,
                                                                             DWORD flags);
    __declspec(dllimport) HRESULT WINAPI SHGetKnownFolderPath(REFGUID folder, DWORD flags, HANDLE token, PWSTR* path);
}
#endif
