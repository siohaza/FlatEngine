#include "stash.h"
#include "../runtime/oberlib/str.h"
#include "../runtime/oberlib/logging.h"
#include <windows.h>
#include <string.h>

#include "../purbleplace/engine.h"
#include "../purbleplace/handlers.h"

int __stdcall DeleteSpecialFolderFile(const wchar_t* fileName, unsigned long csidl);
HANDLE __stdcall CreateSpecialFolderFile(const wchar_t* fileName, bool existing, unsigned long csidl, bool backup,
                                         int mode);
int __stdcall CloseSpecialFolderFile(HANDLE handle, unsigned long csidl, bool backup);
unsigned long __stdcall GetSizeOfSpecialFolderFile(HANDLE handle);
int __stdcall ReadSpecialFolderFile(HANDLE handle, void* buffer, unsigned long count, unsigned long* read);
int __stdcall WriteSpecialFolderFile(HANDLE handle, const void* buffer, unsigned long count, unsigned long* written);
int __stdcall ReadSpecialFolderFileRichGameHeader(HANDLE handle);
int __stdcall WriteSpecialFolderFileRichGameHeader(HANDLE handle, GUID gameId, const Array<unsigned char>* thumbnail,
                                                   const wchar_t* title, const wchar_t* fileName,
                                                   const wchar_t* companionFileName, const wchar_t* alternateFileName);
extern RenderManager* g_pRenderManager;
extern IEngineInterface* g_pInterface;
void __cdecl Log(unsigned int level, const wchar_t* format, ...);

// FUNCTION: MAHJONG 0x01019969
bool Stash::FileExists(const wchar_t* fileName, unsigned long csidl)
{
    if (csidl == 0)
    {
        HANDLE file = CreateFileW(fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        CloseHandle(file);
    }
    else
    {
        HANDLE handle = CreateSpecialFolderFile(fileName, true, csidl, true, 44419);
        if (handle == INVALID_HANDLE_VALUE)
            return false;
        CloseSpecialFolderFile(handle, csidl, true);
    }
    return true;
}

// FUNCTION: MAHJONG 0x010199c9
bool Stash::RemoveFile(const wchar_t* fileName, unsigned long csidl)
{
    return DeleteSpecialFolderFile(fileName, csidl) == 1;
}

// FUNCTION: MAHJONG 0x01019a33
Stash::Stash() {}

static bool ReadExact(HANDLE handle, void* data, DWORD size)
{
    DWORD bytesRead = 0;
    return ReadSpecialFolderFile(handle, data, size, &bytesRead) && bytesRead == size;
}

static bool ReadBuffers(HANDLE handle, Array<Stash::Buffer*>& buffers)
{
    unsigned int count = 0;
    if (!ReadSpecialFolderFileRichGameHeader(handle) || !ReadExact(handle, &count, sizeof count))
        return false;
    LARGE_INTEGER fileSize, position;
    LARGE_INTEGER zero = {};
    if (!GetFileSizeEx(handle, &fileSize) || fileSize.QuadPart < 0 ||
        !SetFilePointerEx(handle, zero, &position, FILE_CURRENT) || fileSize.QuadPart < position.QuadPart)
        return false;
    unsigned long long remaining = static_cast<unsigned long long>(fileSize.QuadPart - position.QuadPart);
    if (count > remaining / sizeof(unsigned int))
        return false;

    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int size = 0;
        if (remaining < sizeof size || !ReadExact(handle, &size, sizeof size))
            return false;
        remaining -= sizeof size;
        if (size > remaining)
            return false;
        char* data = new char[size];
        if (!data)
            return false;
        if (size && !ReadExact(handle, data, size))
        {
            delete[] data;
            return false;
        }
        remaining -= size;
        Stash::Buffer* entry = new Stash::Buffer();
        if (!entry)
        {
            delete[] data;
            return false;
        }
        entry->size = size;
        entry->data = data;
        buffers.Add(entry);
    }
    return true;
}

// FUNCTION: MAHJONG 0x01019a4c
bool Stash::LoadFile(const wchar_t* fileName, unsigned long csidl)
{
    Cleanup();
    if (!fileName)
        return false;
    HANDLE handle = csidl ? CreateSpecialFolderFile(fileName, true, csidl, true, 44419)
                          : CreateFileW(fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (handle == INVALID_HANDLE_VALUE)
    {
        Log(0x80u, L"Stash::LoadFile(): Unable to open %s", fileName);
        return false;
    }
    const bool loaded = ReadBuffers(handle, buffers);
    if (csidl)
        CloseSpecialFolderFile(handle, csidl, true);
    else
        CloseHandle(handle);
    if (!loaded)
    {
        Log(0x80u, L"Stash::LoadFile(): Invalid or incomplete data in %s", fileName);
        Cleanup();
    }
    return loaded;
}

// FUNCTION: MAHJONG 0x01019c4d
bool Stash::SaveFile(const wchar_t* fileName, unsigned long csidl, bool backup)
{
    if (!fileName)
    {
        Log(0x80u, L"Stash::SaveFile(): Missing save filename");
        return false;
    }

    unsigned long bytesWritten = 0;
    HANDLE handle = CreateSpecialFolderFile(fileName, false, csidl, true, 44419);
    if (handle == INVALID_HANDLE_VALUE)
    {
        Log(0x80u, L"Stash::SaveFile(): Unable to open %s", fileName);
        return false;
    }

    Array<unsigned char> thumbnail(16);
    if (g_pRenderManager && g_pRenderManager->engineState)
        g_pRenderManager->SaveScreenshotToMemory(256, 192, thumbnail, L"RGMH_Thumbnail_Mahjong.png");

    Str title(0xAD83u);
    GUID gameId = g_pInterface ? g_pInterface->GetRichGameMediaGameID() : GUID_NULL;
    if (!WriteSpecialFolderFileRichGameHeader(handle, gameId, thumbnail.count ? &thumbnail : 0, title.text, fileName, 0,
                                              0))
    {
        Log(0x80u, L"Stash::SaveFile(): Unable to write Rich Game Media header to %s", fileName);
        CloseSpecialFolderFile(handle, csidl, true);
        return false;
    }

    unsigned int count = buffers.count;
    bytesWritten = 0;
    if (!WriteSpecialFolderFile(handle, &count, 4, &bytesWritten) || bytesWritten != 4)
    {
        Log(0x80u, L"Stash::SaveFile(): Unable to write buffer count to %s", fileName);
        CloseSpecialFolderFile(handle, csidl, true);
        return false;
    }

    for (unsigned int i = 0; i < buffers.count; ++i)
    {
        Buffer* entry = buffers.data[i];
        if (!entry)
        {
            Log(0x80u, L"Stash::SaveFile(): Buffer[%d] doesn't exist in %s", i, fileName);
            CloseSpecialFolderFile(handle, csidl, true);
            return false;
        }
        bytesWritten = 0;
        if (!WriteSpecialFolderFile(handle, &entry->size, 4, &bytesWritten) || bytesWritten != 4)
        {
            Log(0x80u, L"Stash::SaveFile(): Unable to write size of buffer[%d] to %s", i, fileName);
            CloseSpecialFolderFile(handle, csidl, true);
            return false;
        }
        if (!WriteSpecialFolderFile(handle, entry->data, entry->size, &bytesWritten) || bytesWritten != entry->size)
        {
            Log(0x80u, L"Stash::SaveFile(): Unable to write buffer[%d] to %s", i, fileName);
            CloseSpecialFolderFile(handle, csidl, true);
            return false;
        }
    }
    CloseSpecialFolderFile(handle, csidl, backup);
    return true;
}
// FUNCTION: MAHJONG 0x01019e75
bool Stash::GetBuffer(unsigned int id, unsigned int* size, char** data)
{
    if (id >= buffers.count)
    {
        Log(0x80u, L"Stash::GetBuffer(): Invalid buffer id(%u)", id);
        return false;
    }
    Buffer* buffer = buffers.data[id];
    if (!buffer || !size || !data)
        return false;
    *size = buffer->size;
    *data = buffer->data;
    return true;
}

// FUNCTION: MAHJONG 0x01019eb4
void Stash::Cleanup()
{
    for (unsigned int i = 0; i < buffers.count; ++i)
    {
        if (buffers.data[i])
        {
            delete[] buffers.data[i]->data;
            buffers.data[i]->data = 0;
            delete buffers.data[i];
            buffers.data[i] = 0;
        }
    }
    buffers.count = 0;
    buffers.FreeExtra();
}

// FUNCTION: MAHJONG 0x01019f1c
bool Stash::SetBuffer(unsigned int id, unsigned int size, char* data)
{
    if (id > buffers.count || (size && !data))
        return false;
    char* copy = new char[size];
    if (!copy)
        return false;
    if (size)
        memcpy(copy, data, size);

    if (id == buffers.count)
        buffers.Add(0);
    Buffer*& buffer = buffers.data[id];
    if (!buffer)
        buffer = new Buffer();
    if (!buffer)
    {
        delete[] copy;
        return false;
    }
    delete[] buffer->data;
    buffer->size = size;
    buffer->data = copy;
    return true;
}

// FUNCTION: MAHJONG 0x01019fc7
Stash::~Stash()
{
    Cleanup();
}
