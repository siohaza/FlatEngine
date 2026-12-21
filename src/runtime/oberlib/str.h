#pragma once
#include <stddef.h>
#include <wchar.h>
#include <windows.h>

HINSTANCE LoadLocalizedStringResources();

class Str
{
  public:
    Str();
    Str(unsigned int resourceId);
    Str(const wchar_t* text);
    Str(const wchar_t* text, int count);
    Str(const Str& source);
    Str& operator=(const Str& source);
    Str& operator=(const wchar_t* source);
    Str& operator+=(const Str& source);
    Str& operator+=(const wchar_t* source);
    ~Str();
    bool Equals(const Str& other) const;
    bool CIEquals(const Str& other) const;
    void Clear();
    void SetAllocLength(unsigned int length);
    unsigned int Format(const wchar_t* format, ...);
    unsigned int AppendF(const wchar_t* format, ...);
    Str SubString(int start, int length) const;
    static Str __stdcall FromNumber(int value);

    unsigned int length;
    unsigned int capacity;
    wchar_t* text;
};
