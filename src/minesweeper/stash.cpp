#include <new>
#include "stash.h"
#include "../runtime/oberlib/str.h"
#include "strings.h"
#include "../runtime/oberlib/logging.h"
#include "../runtime/oberlib/dialog.h"
#include "../purbleplace/xmlstash.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/handlers.h"
#include <windows.h>
#include <string.h>

int __stdcall WriteSpecialFolderFile(HANDLE handle, const void* buffer, unsigned long size, unsigned long* written);
int __stdcall WriteSpecialFolderFileRichGameHeader(HANDLE handle, GUID gameId, const Array<unsigned char>* thumbnail,
                                                   const wchar_t* title, const wchar_t* fileName,
                                                   const wchar_t* companionFileName, const wchar_t* alternateFileName);

// FUNCTION: MINESWEEPER 0x0101be55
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
        HANDLE handle = CreateSpecialFolderFile(fileName, true, csidl, true, 102);
        if (handle == INVALID_HANDLE_VALUE)
            return false;
        CloseSpecialFolderFile(handle, csidl, true);
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101beb2
bool Stash::RemoveFile(const wchar_t* fileName, unsigned long csidl)
{
    return DeleteSpecialFolderFile(fileName, csidl) == 1;
}

// FUNCTION: MINESWEEPER 0x0101bf14
Stash::Stash() {}

// FUNCTION: MINESWEEPER 0x0101bf2d
bool Stash::LoadFile(const wchar_t* fileName, unsigned long csidl)
{
    Cleanup();
    HANDLE file = INVALID_HANDLE_VALUE;
    if (csidl)
    {
        file = CreateSpecialFolderFile(fileName, true, csidl, true, 102);
        if (file == INVALID_HANDLE_VALUE)
        {
            Log(0x80u, strStashLoadfileU, fileName);
            return false;
        }
        if (!ReadSpecialFolderFileRichGameHeader(file))
        {
            Log(0x80u, strStashLoadfileU_5, fileName);
            CloseSpecialFolderFile(file, csidl, true);
            return false;
        }
    }
    else
    {
        file = CreateFileW(fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file == INVALID_HANDLE_VALUE)
        {
            Log(0x80u, strStashLoadxmlfi, fileName);
            return false;
        }
        if (!ReadSpecialFolderFileRichGameHeader(file))
        {
            Log(0x80u, strStashLoadfileU_5, fileName);
            CloseHandle(file);
            return false;
        }
    }

    unsigned int count = 0;
    DWORD read = 0;
    if (!ReadSpecialFolderFile(file, &count, 4, &read) || read != 4)
    {
        Log(0x80u, strStashLoadfileU_3, fileName);
        if (csidl)
            CloseSpecialFolderFile(file, csidl, true);
        else
            CloseHandle(file);
        return false;
    }
    LARGE_INTEGER fileSize, position;
    LARGE_INTEGER zero = {};
    unsigned long long remaining = 0;
    if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 0 ||
        !SetFilePointerEx(file, zero, &position, FILE_CURRENT) || fileSize.QuadPart < position.QuadPart)
    {
        Cleanup();
        if (csidl)
            CloseSpecialFolderFile(file, csidl, true);
        else
            CloseHandle(file);
        return false;
    }
    remaining = static_cast<unsigned long long>(fileSize.QuadPart - position.QuadPart);
    if (count > remaining / sizeof(unsigned int))
    {
        Cleanup();
        if (csidl)
            CloseSpecialFolderFile(file, csidl, true);
        else
            CloseHandle(file);
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int size = 0;
        read = 0;
        if (remaining < sizeof size || !ReadSpecialFolderFile(file, &size, 4, &read) || read != 4)
        {
            Log(0x80u, strStashLoadfileU_0, i, fileName);
            Cleanup();
            if (csidl)
                CloseSpecialFolderFile(file, csidl, true);
            else
                CloseHandle(file);
            return false;
        }
        remaining -= sizeof size;
        if (size > remaining)
        {
            Log(0x80u, strStashLoadfileU_1, i, fileName);
            Cleanup();
            if (csidl)
                CloseSpecialFolderFile(file, csidl, true);
            else
                CloseHandle(file);
            return false;
        }
        char* data = new char[size];
        if (!data)
        {
            Log(0x80u, strStashLoadfileU_2, i, fileName);
            Cleanup();
            if (csidl)
                CloseSpecialFolderFile(file, csidl, true);
            else
                CloseHandle(file);
            return false;
        }
        read = 0;
        if (size && (!ReadSpecialFolderFile(file, data, size, &read) || read != size))
        {
            Log(0x80u, strStashLoadfileU_1, i, fileName);
            delete[] data;
            Cleanup();
            if (csidl)
                CloseSpecialFolderFile(file, csidl, true);
            else
                CloseHandle(file);
            return false;
        }
        remaining -= size;
        Buffer* buffer = new Buffer();
        if (!buffer)
        {
            Log(0x80u, strStashLoadfileU_4, i, fileName);
            delete[] data;
            Cleanup();
            if (csidl)
                CloseSpecialFolderFile(file, csidl, true);
            else
                CloseHandle(file);
            return false;
        }
        buffer->size = size;
        buffer->data = data;
        buffers.Add(buffer);
    }
    if (csidl)
        CloseSpecialFolderFile(file, csidl, true);
    else
        CloseHandle(file);
    return true;
}

// FUNCTION: MINESWEEPER 0x0101c137
bool Stash::SaveFile(const wchar_t* fileName, unsigned long csidl, bool backup)
{
    if (!fileName)
    {
        Log(0x80u, strStashSavefileM);
        return false;
    }
    HANDLE file = CreateSpecialFolderFile(fileName, false, csidl, true, 102);
    if (file == INVALID_HANDLE_VALUE)
    {
        Log(0x80u, strStashSavefileU_0, fileName);
        return false;
    }

    Array<unsigned char> thumbnail;
    if (g_pRenderManager && g_pRenderManager->engineState)
        g_pRenderManager->SaveScreenshotToMemory(256, 192, thumbnail, strRgmhThumbnailM);

    Str title(0x66);
    GUID gameId = g_pInterface ? g_pInterface->GetRichGameMediaGameID() : GUID_NULL;
    if (!WriteSpecialFolderFileRichGameHeader(file, gameId, thumbnail.count ? &thumbnail : 0, title.text, fileName, 0,
                                              0))
    {
        Log(0x80u, strStashSavefileU_3, fileName);
        CloseSpecialFolderFile(file, csidl, true);
        return false;
    }

    unsigned int count = buffers.count;
    DWORD written = 0;
    if (!WriteSpecialFolderFile(file, &count, 4, &written) || written != 4)
    {
        Log(0x80u, strStashSavefileU_2, fileName);
        CloseSpecialFolderFile(file, csidl, true);
        return false;
    }
    for (unsigned int i = 0; i < buffers.count; ++i)
    {
        Buffer* buffer = buffers.data[i];
        if (!buffer)
        {
            Log(0x80u, strStashSavefileB, i, fileName);
            CloseSpecialFolderFile(file, csidl, true);
            return false;
        }
        written = 0;
        if (!WriteSpecialFolderFile(file, &buffer->size, 4, &written) || written != 4)
        {
            Log(0x80u, strStashSavefileU_1, i, fileName);
            CloseSpecialFolderFile(file, csidl, true);
            return false;
        }
        written = 0;
        if (!WriteSpecialFolderFile(file, buffer->data, buffer->size, &written) || written != buffer->size)
        {
            Log(0x80u, strStashSavefileU, i, fileName);
            CloseSpecialFolderFile(file, csidl, true);
            return false;
        }
    }
    CloseSpecialFolderFile(file, csidl, backup);
    return true;
}

// FUNCTION: MINESWEEPER 0x0101c358
bool Stash::GetBuffer(unsigned int id, unsigned int* size, char** data)
{
    if (id >= buffers.count)
    {
        Log(0x80u, strStashGetbuffer, id);
        return false;
    }
    Buffer* buffer = buffers.data[id];
    *size = buffer->size;
    *data = buffer->data;
    return true;
}

// FUNCTION: MINESWEEPER 0x0101c3c3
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

// FUNCTION: MINESWEEPER 0x0101c42b
bool Stash::SetBuffer(unsigned int id, unsigned int size, char* data)
{
    Buffer* buffer = 0;
    if (id < buffers.count)
    {
        buffer = buffers.data[id];
        if (buffer)
        {
            delete[] buffer->data;
            buffer->data = 0;
        }
    }
    if (!buffer)
    {
        buffer = new Buffer;
        if (!buffer)
        {
            Log(0x80u, strStashSetbuffer_0, id);
            return false;
        }
    }
    buffer->data = new char[size];
    if (!buffer->data)
    {
        Log(0x80u, strStashSetbuffer, id);
        return false;
    }
    buffer->size = size;
    memcpy(buffer->data, data, size);
    buffers.SetAt(id, buffer);
    return true;
}

// FUNCTION: MINESWEEPER 0x0101c4d6
Stash::~Stash()
{
    Cleanup();
}
