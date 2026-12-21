#include <windows.h>
#include <new>
#include "xmlstash.h"
#include "../runtime/oberlib/logging.h"
#include "xmlnode.h"
#include "widgets.h"
#include "handlers.h"
#include "engine.h"
#include <wchar.h>

#pragma intrinsic(wcslen)

__declspec(noinline) int __stdcall WriteSpecialFolderFile(HANDLE handle, const void* buffer, unsigned long size,
                                                          unsigned long* written);
__declspec(noinline) int __stdcall WriteSpecialFolderFileRichGameHeader(HANDLE handle, GUID gameId,
                                                                        const Array<unsigned char>* thumbnail,
                                                                        const wchar_t* title, const wchar_t* fileName,
                                                                        const wchar_t* companionFileName,
                                                                        const wchar_t* alternateFileName);

// FUNCTION: PURBLEPLACE 0x0105b60d
bool __stdcall XmlStash::FileExists(const wchar_t* fileName, unsigned long csidl)
{
    if (!csidl)
    {
        HANDLE file = CreateFileW(fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        CloseHandle(file);
    }
    else
    {
        HANDLE file = CreateSpecialFolderFile(fileName, true, csidl, true, 112);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        CloseSpecialFolderFile(file, csidl, true);
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105b66a
bool __stdcall XmlStash::RemoveFile(const wchar_t* fileName, unsigned long csidl)
{
    return DeleteSpecialFolderFile(fileName, csidl) == 1;
}
// FUNCTION: PURBLEPLACE 0x0105b684
XmlNode* __stdcall XmlStash::LoadXMLFile(const wchar_t* fileName, unsigned long csidl)
{
    HANDLE file;
    if (!csidl)
        file = CreateFileW(fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    else
        file = CreateSpecialFolderFile(fileName, true, csidl, true, 112);
    if (file == INVALID_HANDLE_VALUE)
        return 0;
    DWORD size = 0;
    DWORD bytesRead = 0;
    unsigned char* data = 0;
    if (!ReadSpecialFolderFileRichGameHeader(file))
    {
        Log(0x80u, L"XmlStash::LoadXMLFile(): Unable to read Rich Game Media header from %s", fileName);
    }
    else if (!ReadSpecialFolderFile(file, &size, sizeof(size), &bytesRead))
    {
        Log(0x80u, L"XmlStash::LoadXMLFile(): Unable to read XML data size value from %s", fileName);
    }
    else
    {
        LARGE_INTEGER length, position, offset = {};
        if (size && GetFileSizeEx(file, &length) && SetFilePointerEx(file, offset, &position, FILE_CURRENT) &&
            size <= length.QuadPart - position.QuadPart)
        {
            data = new (std::nothrow) unsigned char[size];
            if (data && !ReadSpecialFolderFile(file, data, size, &bytesRead))
            {
                delete[] data;
                data = 0;
            }
        }
    }
    if (csidl)
        CloseSpecialFolderFile(file, csidl, true);
    else
        CloseHandle(file);

    if (!data)
        return 0;
    XmlNode* node = new XmlNode();
    bool ok = node->LoadXmlRaw(data, size);
    delete[] data;
    if (!ok)
    {
        delete node;
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x0105b7b6
bool __stdcall XmlStash::SaveXMLFile(const wchar_t* fileName, XmlNode* node, unsigned long csidl, bool backup)
{
    if (!fileName)
        return false;
    if (!node)
        return false;
    wchar_t* text = 0;
    unsigned int length = 0;
    node->PrintToString(&text, &length);
    if (!text)
        return false;
    if (!length)
        return false;
    HANDLE file = CreateSpecialFolderFile(fileName, false, csidl, true, 112);
    if (file == INVALID_HANDLE_VALUE)
    {
        delete[] text;
        return false;
    }
    Array<unsigned char> thumbnail(0x10);
    if (g_pRenderManager && g_pRenderManager->engineState)
        g_pRenderManager->SaveScreenshotToMemory(256, 192, thumbnail, L"RGMH_Thumbnail_Purbles.png");
    int headerResult;
    {
        Str title(0x70u);
        GUID gameId = g_pInterface ? g_pInterface->GetRichGameMediaGameID() : GUID_NULL;
        const Array<unsigned char>* thumbPtr = thumbnail.count ? &thumbnail : 0;
        headerResult = WriteSpecialFolderFileRichGameHeader(file, gameId, thumbPtr, title.text, fileName, 0, 0);
    }
    if (headerResult == 0)
    {
        Log(0x80u, L"XmlStash::SaveXMLFile(): Unable to write Rich Game Media header to %s", fileName);
        delete[] text;
        CloseSpecialFolderFile(file, csidl, true);
        return false;
    }
    unsigned int bufferSize = 2 * length + 2;
    DWORD written = 0;
    if (!WriteSpecialFolderFile(file, &bufferSize, 4, &written))
    {
        Log(0x80u, L"XmlStash::SaveXMLFile(): Unable to write XML data size value to %s", fileName);
        delete[] text;
        CloseSpecialFolderFile(file, csidl, true);
        return false;
    }
    unsigned short bom = 0xFEFF;
    DWORD bomWritten = 0;
    if (WriteSpecialFolderFile(file, &bom, 2, &bomWritten) && bomWritten == 2)
    {
        DWORD dataWritten = 0;
        if (WriteSpecialFolderFile(file, text, 2 * length, &dataWritten) && dataWritten == 2 * length)
        {
            delete[] text;
            CloseSpecialFolderFile(file, csidl, backup);
            return true;
        }
    }
    delete[] text;
    CloseSpecialFolderFile(file, csidl, true);
    return false;
}
