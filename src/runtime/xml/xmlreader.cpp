#include "../../purbleplace/gamewindow.h"
#include "../oberengine/sheet.h"
#include "xmlnode.h"
#include "../oberlib/logging.h"
#include "handlers.h"
#include <windows.h>
#include <d3d9.h>
#include <wchar.h>
#include <string.h>

#pragma intrinsic(wcslen)

struct TrackedXml
{
    wchar_t* path;
    XmlNode* document;

    ~TrackedXml()
    {
        delete[] path;
        delete document;
    }
};

struct XmlManager::CachedSheet
{
    IDirect3DDevice9* device;
    HINSTANCE module;
    wchar_t* path;
    SheetTexture* texture;
    CachedSheet* next;

    ~CachedSheet()
    {
        texture->Release();
        delete[] path;
    }
};

XmlManager::XmlManager() : sheets(0)
{
    modules[0] = modules[1] = 0;
}

XmlManager::~XmlManager()
{
    while (sheets)
    {
        CachedSheet* entry = sheets;
        sheets = entry->next;
        delete entry;
    }
    for (unsigned int i = 0; i < documents.count; ++i)
        delete documents.data[i];
    for (int i = 0; i < 2; ++i)
        if (modules[i])
            FreeLibrary(modules[i]);
}

bool XmlManager::OpenResources(const wchar_t* directory)
{
    if (!directory)
        return false;
    const wchar_t* files[2] = {};
    int count = 0;
    const wchar_t* primary = g_pInterface ? g_pInterface->GetResourceDllFileName() : 0;
    if (primary && *primary && _wcsicmp(primary, L"files.dll") != 0)
    {
        files[count++] = primary;
        if (_wcsicmp(primary, L"PurblePlace.dll") == 0)
            files[count++] = L"PurblePlace2.dll";
    }
    else
    {
        files[count++] = L"PurblePlace.dll";
        files[count++] = L"PurblePlace2.dll";
    }
    for (int i = 0; i < count; ++i)
    {
        if (modules[i])
            continue;
        wchar_t path[MAX_PATH];
        if (swprintf_s(path, MAX_PATH, L"%s\\%s", directory, files[i]) < 0)
            return false;
        modules[i] = LoadLibraryExW(path, 0, LOAD_LIBRARY_AS_DATAFILE);
        if (!modules[i])
            return false;
    }
    return true;
}

SheetTexture* XmlManager::LoadSheet(IDirect3DDevice9& device, const wchar_t* path) const
{
    if (!path)
        return 0;
    for (int i = 0; i < 2; ++i)
    {
        if (!modules[i])
            continue;
        for (CachedSheet* cached = sheets; cached; cached = cached->next)
        {
            if (cached->device == &device && cached->module == modules[i] && !wcscmp(cached->path, path))
            {
                cached->texture->AddRef();
                return cached->texture;
            }
        }
        SheetTexture* sheet = OberEngine::LoadSheet(device, modules[i], path);
        if (!sheet)
            continue;
        ResetFrameClock();
        CachedSheet* entry = new CachedSheet;
        if (!entry)
            return sheet;
        entry->device = &device;
        entry->module = modules[i];
        entry->texture = sheet;
        sheet->AddRef();
        size_t length = wcslen(path) + 1;
        entry->path = new wchar_t[length];
        if (!entry->path)
        {
            delete entry;
            return sheet;
        }
        wcscpy_s(entry->path, length, path);
        entry->next = sheets;
        sheets = entry;
        return sheet;
    }
    return 0;
}

bool XmlManager::LoadResourceBytes(const wchar_t* path, const unsigned char** data, unsigned int* size) const
{
    if (!path || !data || !size)
        return false;
    wchar_t resourcePath[512];
    wcsncpy_s(resourcePath, 512, path, _TRUNCATE);
    for (wchar_t* p = resourcePath; *p; ++p)
    {
        if (*p == L'/')
            *p = L'\\';
    }
    for (int i = 0; i < 2; ++i)
    {
        if (!modules[i])
            continue;
        HRSRC resource = FindResourceW(modules[i], resourcePath, L"DATA");
        if (!resource)
            continue;
        HGLOBAL handle = LoadResource(modules[i], resource);
        const unsigned char* bytes = handle ? static_cast<const unsigned char*>(LockResource(handle)) : 0;
        DWORD bytesSize = SizeofResource(modules[i], resource);
        if (!bytes || !bytesSize)
            continue;
        *data = bytes;
        *size = static_cast<unsigned int>(bytesSize);
        return true;
    }
    return false;
}

XmlNode* XmlManager::Load(const wchar_t* path)
{
    wchar_t resourcePath[512];
    wcsncpy_s(resourcePath, 512, path, _TRUNCATE);
    for (wchar_t* p = resourcePath; *p; ++p)
    {
        if (*p == L'/')
            *p = L'\\';
    }
    for (int i = 0; i < 2; ++i)
    {
        if (!modules[i])
            continue;
        HRSRC resource = FindResourceW(modules[i], resourcePath, L"DATA");
        if (!resource)
            continue;
        HGLOBAL handle = LoadResource(modules[i], resource);
        const unsigned char* bytes = static_cast<const unsigned char*>(LockResource(handle));
        if (!bytes)
            return 0;
        XmlNode* document = new XmlNode;
        bool ok = document->LoadXmlRaw(bytes, SizeofResource(modules[i], resource));
        if (ok)
            return document;
        delete document;
        return 0;
    }
    return 0;
}

XmlNode* XmlManager::GetXml(const wchar_t* path)
{
    if (!path)
        return 0;
    for (unsigned int i = 0; i < documents.count; ++i)
    {
        if (!wcscmp(documents.data[i]->path, path))
            return documents.data[i]->document;
    }
    XmlNode* document = Load(path);
    if (!document)
        return 0;
    TrackedXml* entry = new TrackedXml;
    entry->document = document;
    size_t length = wcslen(path) + 1;
    entry->path = new wchar_t[length];
    wcscpy_s(entry->path, length, path);
    documents.Add(entry);
    return document;
}

bool XmlNode::LoadXmlRaw(const unsigned char* data, unsigned int size)
{
    if (!data || !size || size > INT_MAX)
        return false;
    if (size > 2 && data[0] == 0xff && data[1] == 0xfe)
        return LoadXml(reinterpret_cast<const wchar_t*>(data + 2), size / 2 - 1);

    unsigned int codePage = CP_ACP;
    if (size > 3 && data[0] == 0xef && data[1] == 0xbb && data[2] == 0xbf)
    {
        codePage = CP_UTF8;
        data += 3;
        size -= 3;
    }
    const char* bytes = reinterpret_cast<const char*>(data);
    int length = MultiByteToWideChar(codePage, 0, bytes, size, 0, 0);
    if (!length)
        return false;
    wchar_t* text = new wchar_t[length + 1];
    MultiByteToWideChar(codePage, 0, bytes, size, text, length);
    text[length] = 0;
    bool loaded = LoadXml(text, length + 1);
    delete[] text;
    return loaded;
}

bool XmlNode::LoadXml(const wchar_t* text, unsigned int length)
{
    if (!text || !length || length > 0x3fffffff)
        return false;
    Clear();
    name.Cleanup();
    value.Cleanup();
    name = XmlString();
    value = XmlString();
    ownsBuffer = true;
    buffer = new wchar_t[length + 1];
    memcpy(buffer, text, sizeof(wchar_t) * length);
    buffer[length] = 0;
    bufferLength = length;
    unsigned int consumed;
    return ParseXml(buffer, length, &consumed);
}

static bool IsSpace(wchar_t ch)
{
    return ch == L' ' || ch == L'\r' || ch == L'\n' || ch == L'\t';
}

bool XmlNode::ParseAttributes(wchar_t* tag, unsigned int length)
{
    unsigned int cursor = name.text - tag + name.length;
    while (cursor < length)
    {
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (cursor == length || tag[cursor] == L'/' || tag[cursor] == L'>')
            return true;
        unsigned int start = cursor;
        while (cursor < length && !IsSpace(tag[cursor]) && tag[cursor] != L'=')
            ++cursor;
        unsigned int end = cursor;
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (start == end || cursor == length || tag[cursor++] != L'=')
            return false;
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (cursor == length || (tag[cursor] != L'"' && tag[cursor] != L'\''))
            return false;
        wchar_t quote = tag[cursor++];
        unsigned int first = cursor;
        while (cursor < length && tag[cursor] != quote)
            ++cursor;
        if (cursor == length)
            return false;
        wchar_t saved = tag[end];
        tag[end] = 0;
        if (attributes.Contains(tag + start))
        {
            tag[end] = saved;
            return false;
        }
        XmlString* attribute = new XmlString;
        attribute->text = tag + first;
        attribute->length = cursor - first;
        attributes.Add(tag + start, attribute);
        tag[end] = saved;
        ++cursor;
    }
    return true;
}

static bool SkipMarkup(wchar_t* text, unsigned int length, unsigned int& cursor)
{
    const wchar_t* terminator = 0;
    if (length - cursor >= 4 && !wcsncmp(text + cursor, L"<!--", 4))
        terminator = L"-->";
    else if (length - cursor >= 2 && text[cursor + 1] == L'?')
        terminator = L"?>";
    if (!terminator)
        return false;
    unsigned int size = wcslen(terminator);
    while (length - cursor >= size)
    {
        if (!wcsncmp(text + cursor, terminator, size))
        {
            cursor += size;
            return true;
        }
        ++cursor;
    }
    cursor = length;
    return false;
}

bool XmlNode::ParseXml(wchar_t* text, unsigned int length, unsigned int* consumed)
{
    *consumed = 0;
    unsigned int cursor = 0;
    for (;;)
    {
        while (cursor < length && IsSpace(text[cursor]))
            ++cursor;
        if (cursor == length || text[cursor] != L'<')
            return false;
        if (!SkipMarkup(text, length, cursor))
            break;
    }
    unsigned int start = cursor;
    wchar_t quote = 0;
    while (cursor < length)
    {
        wchar_t ch = text[cursor++];
        if (quote)
        {
            if (ch == quote)
                quote = 0;
        }
        else if (ch == L'"' || ch == L'\'')
        {
            quote = ch;
        }
        else if (ch == L'>')
        {
            break;
        }
    }
    if (cursor <= start + 2 || text[cursor - 1] != L'>' || quote)
        return false;
    if (!GetName(text + start, cursor - start) || !name.length || !ParseAttributes(text + start, cursor - start))
        return false;
    emptyText = text[cursor - 2] == L'/';
    if (emptyText)
    {
        *consumed = cursor;
        return true;
    }

    unsigned int content = cursor;
    while (cursor < length)
    {
        if (text[cursor] != L'<')
        {
            ++cursor;
            continue;
        }
        if (SkipMarkup(text, length, cursor))
            continue;
        if (cursor + 1 >= length)
            return false;
        if (text[cursor + 1] == L'/')
        {
            unsigned int end = cursor + 2;
            if (name.length > length - end || !MatchName(text + end, name.length))
                return false;
            end += name.length;
            while (end < length && IsSpace(text[end]))
                ++end;
            if (end == length || text[end] != L'>')
                return false;
            *consumed = end + 1;
            return children.count || FillTextNode(text + content, cursor - content);
        }
        XmlNode* child = new XmlNode;
        child->ownsBuffer = false;
        unsigned int used;
        if (!child->ParseXml(text + cursor, length - cursor, &used))
        {
            delete child;
            return false;
        }
        children.Add(child);
        cursor += used;
    }
    return false;
}

wchar_t* XmlNode::XPathAttributeSearchSingle(const wchar_t* path) const
{
    if (!path || *path != L'/')
        return 0;
    const wchar_t* split = wcschr(path + 1, L'/');
    if (split)
    {
        for (unsigned int i = 0; i < children.count; ++i)
        {
            if (children.data[i]->MatchName(path + 1, split - path - 1))
                return children.data[i]->XPathAttributeSearchSingle(split);
        }
        return 0;
    }
    XmlString* attribute;
    if (path[1] != L'@' || !attributes.TryGet(path + 2, &attribute))
        return 0;
    wchar_t* copy = new wchar_t[attribute->length + 1];
    wcsncpy_s(copy, attribute->length + 1, attribute->text, attribute->length);
    return copy;
}

__declspec(noinline) void XmlManager::InvalidateXml(const wchar_t* path)
{
    (void)path;
}
