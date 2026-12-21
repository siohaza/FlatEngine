#include <windows.h>
#include "xmlstash.h"
#include "../oberlib/logging.h"
#include "xmlnode.h"
#include "widgets.h"
#include "handlers.h"
#include "engine.h"
#include <wchar.h>
#include <string.h>

#pragma intrinsic(wcslen)

__declspec(noinline) int __stdcall WriteSpecialFolderFile(HANDLE handle, const void* buffer, unsigned long size,
                                                          unsigned long* written);
__declspec(noinline) int __stdcall WriteSpecialFolderFileRichGameHeader(HANDLE handle, GUID gameId,
                                                                        const Array<unsigned char>* thumbnail,
                                                                        const wchar_t* title, const wchar_t* fileName,
                                                                        const wchar_t* companionFileName,
                                                                        const wchar_t* alternateFileName);

static const wchar_t* ProjectFolder()
{
    if (g_pInterface)
    {
        const wchar_t* name = g_pInterface->GetProjectName();
        if (name && *name)
            return name;
    }
    return L"Purble Place";
}

static bool BuildSpecialFolderPath(const wchar_t* fileName, unsigned long csidl, wchar_t* path, size_t pathCount)
{
    if (!fileName || !path || !pathCount)
        return false;
    if (!csidl)
    {
        if (wcslen(fileName) >= pathCount)
            return false;
        wcscpy_s(path, pathCount, fileName);
        return true;
    }
    const wchar_t* folder = ProjectFolder();
    wchar_t root[MAX_PATH];
    if (csidl == 0x1c)
    {
        DWORD length = GetEnvironmentVariableW(L"LOCALAPPDATA", root, MAX_PATH);
        if (!length || length >= MAX_PATH)
        {
            wchar_t profile[MAX_PATH];
            length = GetEnvironmentVariableW(L"USERPROFILE", profile, MAX_PATH);
            if (!length || length >= MAX_PATH || swprintf_s(root, MAX_PATH, L"%s\\AppData\\Local", profile) < 0)
                return false;
        }
        return swprintf_s(path, pathCount, L"%s\\Microsoft Games\\%s\\%s", root, folder, fileName) >= 0;
    }
    DWORD length = GetEnvironmentVariableW(L"USERPROFILE", root, MAX_PATH);
    if (!length || length >= MAX_PATH)
        return false;
    if (csidl == 0x28)
        return swprintf_s(path, pathCount, L"%s\\Saved Games\\Microsoft Games\\%s\\%s", root, folder, fileName) >= 0;
    return swprintf_s(path, pathCount, L"%s\\Microsoft Games\\%s\\%s", root, folder, fileName) >= 0;
}

static void EnsureParentDirectories(wchar_t* path)
{
    for (wchar_t* cursor = path; *cursor; ++cursor)
    {
        if (*cursor != L'\\' && *cursor != L'/')
            continue;
        if (cursor == path + 2 && path[1] == L':')
            continue;
        wchar_t saved = *cursor;
        *cursor = 0;
        CreateDirectoryW(path, 0);
        *cursor = saved;
    }
}

static const DWORD kRichGameMagic = 0x484d4752u;
static const DWORD kRichGameVersion = 1;
static const DWORD kRichGameHeaderSize = 0x2028u;

struct RichGameHeader
{
    DWORD magic;
    DWORD version;
    DWORD size;
    DWORD headerReserved0;
    DWORD headerReserved1;
    DWORD thumbnailSize;
    GUID gameId;
    wchar_t title[0x400];
    wchar_t fileName[0x400];
    wchar_t companionFileName[0x400];
    wchar_t alternateFileName[0x400];
};
typedef char RichGameHeaderSizeCheck[sizeof(RichGameHeader) == 0x2028 ? 1 : -1];

static void CopyHeaderText(wchar_t* destination, size_t capacity, const wchar_t* source)
{
    if (!source || !capacity)
        return;
    size_t length = wcslen(source);
    if (length >= capacity)
        length = capacity - 1;
    memcpy(destination, source, length * sizeof(wchar_t));
    destination[length] = 0;
}

__declspec(noinline) int __stdcall DeleteSpecialFolderFile(const wchar_t* fileName, unsigned long csidl)
{
    wchar_t path[1024];
    if (!BuildSpecialFolderPath(fileName, csidl, path, 1024))
        return 0;
    return DeleteFileW(path) ? 1 : 0;
}

__declspec(noinline) HANDLE __stdcall CreateSpecialFolderFile(const wchar_t* fileName, bool existing,
                                                              unsigned long csidl, bool backup, int mode)
{
    (void)backup;
    (void)mode;
    wchar_t path[1024];
    if (!BuildSpecialFolderPath(fileName, csidl, path, 1024))
        return INVALID_HANDLE_VALUE;
    HANDLE handle;
    if (existing)
    {
        handle = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    }
    else
    {
        EnsureParentDirectories(path);
        handle = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    }
    return handle;
}

__declspec(noinline) int __stdcall CloseSpecialFolderFile(HANDLE handle, unsigned long csidl, bool backup)
{
    (void)csidl;
    (void)backup;
    if (handle != INVALID_HANDLE_VALUE)
        CloseHandle(handle);
    return 0;
}

__declspec(noinline) int __stdcall ReadSpecialFolderFileRichGameHeader(HANDLE handle)
{
    RichGameHeader header;
    DWORD bytesRead = 0;
    if (!ReadFile(handle, &header, sizeof(header), &bytesRead, 0) || bytesRead != sizeof(header))
        return 0;
    if (header.magic != kRichGameMagic || header.version != kRichGameVersion || header.size != kRichGameHeaderSize)
        return 0;
    if (header.thumbnailSize)
    {
        LARGE_INTEGER distance;
        distance.QuadPart = header.thumbnailSize;
        if (!SetFilePointerEx(handle, distance, 0, FILE_CURRENT))
            return 0;
    }
    return 1;
}

__declspec(noinline) int __stdcall ReadSpecialFolderFile(HANDLE handle, void* buffer, unsigned long size,
                                                         unsigned long* read)
{
    DWORD bytesRead = 0;
    BOOL ok = ReadFile(handle, buffer, size, &bytesRead, 0);
    if (read)
        *read = bytesRead;
    return ok && bytesRead == size ? 1 : 0;
}

__declspec(noinline) int __stdcall WriteSpecialFolderFile(HANDLE handle, const void* buffer, unsigned long size,
                                                          unsigned long* written)
{
    DWORD bytesWritten = 0;
    BOOL ok = WriteFile(handle, buffer, size, &bytesWritten, 0);
    if (written)
        *written = bytesWritten;
    return ok && bytesWritten == size ? 1 : 0;
}

__declspec(noinline) int __stdcall WriteSpecialFolderFileRichGameHeader(HANDLE handle, GUID gameId,
                                                                        const Array<unsigned char>* thumbnail,
                                                                        const wchar_t* title, const wchar_t* fileName,
                                                                        const wchar_t* companionFileName,
                                                                        const wchar_t* alternateFileName)
{
    RichGameHeader header;
    memset(&header, 0, sizeof(header));
    header.magic = kRichGameMagic;
    header.version = kRichGameVersion;
    header.size = kRichGameHeaderSize;
    header.thumbnailSize = thumbnail ? thumbnail->count : 0;
    header.gameId = gameId;
    CopyHeaderText(header.title, 0x400, title);
    CopyHeaderText(header.fileName, 0x400, fileName);
    CopyHeaderText(header.companionFileName, 0x400, companionFileName);
    CopyHeaderText(header.alternateFileName, 0x400, alternateFileName);

    unsigned long written = 0;
    if (!WriteSpecialFolderFile(handle, &header, sizeof(header), &written) || written != sizeof(header))
        return 0;
    if (thumbnail && thumbnail->count)
    {
        if (!thumbnail->data)
            return 0;
        written = 0;
        if (!WriteSpecialFolderFile(handle, thumbnail->data, thumbnail->count, &written) || written != thumbnail->count)
            return 0;
    }
    return 1;
}
