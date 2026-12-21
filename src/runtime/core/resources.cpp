#include "resources.h"
#include <wchar.h>

HINSTANCE g_hExecutableInstance;
HINSTANCE g_hResourceInstance;
bool g_bHostShell = true;

namespace
{
HINSTANCE muiModule;
wchar_t muiPath[MAX_PATH];

bool ExtractMuiResource(HINSTANCE executable)
{
    HRSRC resource = FindResourceW(executable, MAKEINTRESOURCEW(1), MAKEINTRESOURCEW(10));
    if (!resource)
        return false;
    DWORD size = SizeofResource(executable, resource);
    HGLOBAL handle = LoadResource(executable, resource);
    const void* data = handle ? LockResource(handle) : 0;
    if (!size || !data)
        return false;

    wchar_t tempPath[MAX_PATH];
    DWORD length = GetTempPathW(MAX_PATH, tempPath);
    if (!length || length >= MAX_PATH)
        return false;
    if (!GetTempFileNameW(tempPath, L"ppm", 0, muiPath))
        return false;

    HANDLE file = CreateFileW(muiPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD written = 0;
    BOOL ok = WriteFile(file, data, size, &written, 0);
    CloseHandle(file);
    if (!ok || written != size)
    {
        DeleteFileW(muiPath);
        muiPath[0] = 0;
        return false;
    }

    muiModule = LoadLibraryExW(muiPath, 0, LOAD_LIBRARY_AS_DATAFILE);
    return muiModule != 0;
}
}

bool __stdcall InitializeResources(HINSTANCE executable)
{
    g_hExecutableInstance = executable;
    g_hResourceInstance = executable;
    if (!executable)
        return false;

    if (!ExtractMuiResource(executable))
    {

        wchar_t exePath[MAX_PATH];
        if (GetModuleFileNameW(0, exePath, MAX_PATH))
        {
            const wchar_t* exeName = wcsrchr(exePath, L'\\');
            exeName = exeName ? exeName + 1 : exePath;
            wchar_t path[MAX_PATH];
            if (swprintf_s(path, MAX_PATH, L"en-US\\%s.mui", exeName) > 0)
                muiModule = LoadLibraryExW(path, 0, LOAD_LIBRARY_AS_DATAFILE);
        }
        if (!muiModule)
            muiModule = LoadLibraryExW(L"en-US\\PurblePlace.exe.mui", 0, LOAD_LIBRARY_AS_DATAFILE);
    }
    if (muiModule)
        g_hResourceInstance = muiModule;

    return g_hResourceInstance != executable;
}

void __stdcall ReleaseResources()
{
    if (muiModule)
    {
        FreeLibrary(muiModule);
        muiModule = 0;
    }
    if (muiPath[0])
    {
        DeleteFileW(muiPath);
        muiPath[0] = 0;
    }
    g_hResourceInstance = g_hExecutableInstance;
}
