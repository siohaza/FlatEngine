#pragma once
#include <windows.h>

#ifndef LOAD_LIBRARY_SEARCH_SYSTEM32
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x00000800
#endif

inline HRESULT ReadWindowsPolicy(LPCWSTR name, DWORD* value)
{
    HMODULE library = LoadLibraryExW(L"slc.dll", 0, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!library)
        return HRESULT_FROM_WIN32(GetLastError());
    typedef HRESULT(WINAPI * ReadPolicy)(LPCWSTR, DWORD*);
    ReadPolicy readPolicy = reinterpret_cast<ReadPolicy>(GetProcAddress(library, "SLGetWindowsInformationDWORD"));
    HRESULT result = readPolicy ? readPolicy(name, value) : HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    FreeLibrary(library);
    return result;
}
