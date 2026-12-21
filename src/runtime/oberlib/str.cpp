#include "str.h"
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

extern HINSTANCE g_hStringResources;

HINSTANCE LoadLocalizedStringResources()
{
    static bool searched = false;
    static HINSTANCE module = 0;
    if (searched)
        return module;
    searched = true;
    wchar_t exePath[MAX_PATH];
    if (!GetModuleFileNameW(0, exePath, MAX_PATH))
        return 0;
    wchar_t directory[MAX_PATH];
    wcsncpy_s(directory, MAX_PATH, exePath, _TRUNCATE);
    wchar_t* slash = wcsrchr(directory, L'\\');
    if (slash)
        *slash = 0;
    const wchar_t* exeSeparator = wcsrchr(exePath, L'\\');
    const wchar_t* exeName = exeSeparator ? exeSeparator + 1 : exePath;
    wchar_t language[32] = L"en-US";
    LCID locale = GetUserDefaultLCID();
    wchar_t lang[16] = L"";
    wchar_t country[16] = L"";
    if (GetLocaleInfoW(locale, LOCALE_SISO639LANGNAME, lang, 16) > 0 &&
        GetLocaleInfoW(locale, LOCALE_SISO3166CTRYNAME, country, 16) > 0 && lang[0] && country[0])
        swprintf_s(language, 32, L"%s-%s", lang, country);
    const wchar_t* folders[] = {language, L"en-US", L""};
    for (unsigned int i = 0; i < 3 && !module; ++i)
    {
        wchar_t path[MAX_PATH * 2];
        if (folders[i][0])
            swprintf_s(path, MAX_PATH * 2, L"%s\\%s\\%s.mui", directory, folders[i], exeName);
        else
            swprintf_s(path, MAX_PATH * 2, L"%s\\%s.mui", directory, exeName);
        module = LoadLibraryExW(path, 0, LOAD_LIBRARY_AS_DATAFILE);
    }
    return module;
}

#pragma intrinsic(wcslen, wcscmp)

Str::Str() : length(0), capacity(0), text(0) {}

Str::Str(unsigned int resourceId) : length(0), capacity(0), text(0)
{

    const int maxBufferSize = 1 << 20;
    int bufferSize = 1024;
    HMODULE module = g_hStringResources ? g_hStringResources : GetModuleHandleW(0);
    for (int attempt = 0; attempt < 2; ++attempt)
    {
        bufferSize = 1024;
        length = 0;
        while (bufferSize <= maxBufferSize)
        {
            wchar_t* buffer = new wchar_t[bufferSize];
            int copied = LoadStringW(module, resourceId, buffer, bufferSize);
            delete[] buffer;
            if (copied < bufferSize - 1)
            {
                length = copied;
                break;
            }
            bufferSize *= 2;
        }
        if (length)
            break;
        HMODULE localized = LoadLocalizedStringResources();
        if (!localized || localized == module)
            break;
        module = localized;
    }
    if (bufferSize > maxBufferSize)
        length = maxBufferSize - 1;
    if (length)
    {
        capacity = length + 1;
        text = new wchar_t[capacity];
        if (text)
            LoadStringW(module, resourceId, text, length + 1);
        else
            length = capacity = 0;
    }
}

Str::Str(const wchar_t* source)
{
    if (!source)
    {
        text = 0;
        length = capacity = 0;
        return;
    }
    length = wcslen(source);
    capacity = length + 1;
    text = new wchar_t[capacity];
    if (text)
        wcscpy_s(text, capacity, source);
    else
        length = capacity = 0;
}

Str::Str(const wchar_t* source, int count)
{
    if (!source)
    {
        text = 0;
        length = capacity = 0;
        return;
    }
    length = count;
    capacity = length + 1;
    text = new wchar_t[capacity];
    if (text)
        wcsncpy_s(text, capacity, source, length);
    else
        length = capacity = 0;
}

Str::Str(const Str& source) : length(source.length), capacity(length + 1)
{
    if (!source.text)
    {
        text = 0;
        length = capacity = 0;
        return;
    }
    text = new wchar_t[capacity];
    if (text)
        wcscpy_s(text, capacity, source.text);
    else
        length = capacity = 0;
}

Str& Str::operator=(const Str& source)
{
    if (this != &source)
    {
        wchar_t* copy = 0;
        if (source.text)
        {
            copy = new wchar_t[source.length + 1];
            wcscpy_s(copy, source.length + 1, source.text);
        }
        delete[] text;
        text = copy;
        length = source.length;
        capacity = copy ? length + 1 : 0;
    }
    return *this;
}

Str::~Str()
{
    delete[] text;
}

Str& Str::operator+=(const Str& other)
{
    if (other.text)
    {
        unsigned int newLength = length + other.length;
        if (capacity <= newLength)
        {
            unsigned int newCapacity = newLength + 1;
            wchar_t* grown = new wchar_t[newCapacity];
            if (text)
            {
                wcscpy_s(grown, newCapacity, text);
                delete[] text;
            }
            text = grown;
            capacity = newCapacity;
        }
        if (text)
        {
            wcscpy_s(text + length, capacity - length, other.text);
            length = newLength;
        }
    }
    return *this;
}

Str& Str::operator+=(const wchar_t* source)
{
    if (source)
    {
        unsigned int addLength = static_cast<unsigned int>(wcslen(source));
        unsigned int newLength = length + addLength;
        if (capacity <= newLength)
        {
            unsigned int newCapacity = newLength + 1;
            wchar_t* grown = new wchar_t[newCapacity];
            if (text)
            {
                wcscpy_s(grown, newCapacity, text);
                delete[] text;
            }
            text = grown;
            capacity = newCapacity;
        }
        if (text)
        {
            wcscpy_s(text + length, capacity - length, source);
            length = newLength;
        }
    }
    return *this;
}
bool Str::Equals(const Str& other) const
{
    if (text && other.text)
        return wcscmp(other.text, text) == 0;
    return false;
}

bool Str::CIEquals(const Str& other) const
{
    if (text && other.text)
        return _wcsicmp(other.text, text) == 0;
    return false;
}

void Str::Clear()
{
    delete[] text;
    length = 0;
    capacity = 0;
    text = 0;
}

Str& Str::operator=(const wchar_t* source)
{
    if (capacity <= wcslen(source))
    {
        delete[] text;
        unsigned int length2 = wcslen(source);
        capacity = length2 + 1;
        text = new wchar_t[length2 + 1];
    }
    if (text)
    {
        length = wcslen(source);
        wcscpy_s(text, capacity, source);
    }
    return *this;
}

void Str::SetAllocLength(unsigned int newCapacity)
{
    if (capacity <= newCapacity)
    {
        delete[] text;
        capacity = newCapacity;
        text = new wchar_t[newCapacity];
    }
    length = 0;
    if (text)
        text[0] = 0;
}

unsigned int Str::Format(const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = _vscwprintf(format, args);
    if (count < 0)
        count = 0;
    va_end(args);
    length = static_cast<unsigned int>(count);
    if (capacity <= length)
    {
        delete[] text;
        capacity = length + 1;
        text = new wchar_t[capacity];
    }
    if (text)
    {
        va_start(args, format);
        _vsnwprintf_s(text, capacity, length, format, args);
        va_end(args);
        text[length] = 0;
    }
    else
    {
        capacity = 0;
        length = 0;
    }
    return length;
}

unsigned int Str::AppendF(const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    int extra = _vscwprintf(format, args);
    if (extra < 0)
        extra = 0;
    va_end(args);
    unsigned int oldLength = length;
    unsigned int newLength = oldLength + static_cast<unsigned int>(extra);
    if (capacity <= newLength)
    {
        wchar_t* grown = new wchar_t[newLength + 1];
        if (text)
            wcscpy_s(grown, newLength + 1, text);
        else
            grown[0] = 0;
        va_start(args, format);
        _vsnwprintf_s(&grown[oldLength], static_cast<unsigned int>(extra) + 1, static_cast<unsigned int>(extra), format,
                      args);
        va_end(args);
        delete[] text;
        text = grown;
        capacity = newLength + 1;
    }
    else if (text)
    {
        va_start(args, format);
        _vsnwprintf_s(&text[oldLength], capacity - oldLength, static_cast<unsigned int>(extra), format, args);
        va_end(args);
    }
    length = newLength;
    return length;
}

Str Str::SubString(int start, int count) const
{
    if (start < 0)
        start = 0;
    if (count < 0)
        count = 0;
    if (static_cast<unsigned int>(start) > length)
        start = static_cast<int>(length);
    if (static_cast<unsigned int>(start + count) > length)
        count = static_cast<int>(length) - start;
    return Str(text + start, count);
}

Str __stdcall Str::FromNumber(int value)
{
    wchar_t buffer[128];
    swprintf_s(buffer, 128, L"%i", value);
    return Str(buffer);
}
