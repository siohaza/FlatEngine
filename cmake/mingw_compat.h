#pragma once

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

static inline errno_t wcscpy_s(unsigned short* d, size_t n, const wchar_t* s)
{
    return wcscpy_s(reinterpret_cast<wchar_t*>(d), n, s);
}

static inline errno_t wcscpy_s(wchar_t* d, size_t n, const unsigned short* s)
{
    return wcscpy_s(d, n, reinterpret_cast<const wchar_t*>(s));
}

static inline errno_t wcscpy_s(unsigned short* d, size_t n, const unsigned short* s)
{
    return wcscpy_s(reinterpret_cast<wchar_t*>(d), n, reinterpret_cast<const wchar_t*>(s));
}

static inline errno_t wcscat_s(unsigned short* d, size_t n, const wchar_t* s)
{
    return wcscat_s(reinterpret_cast<wchar_t*>(d), n, s);
}

static inline errno_t wcscat_s(wchar_t* d, size_t n, const unsigned short* s)
{
    return wcscat_s(d, n, reinterpret_cast<const wchar_t*>(s));
}

static inline errno_t wcscat_s(unsigned short* d, size_t n, const unsigned short* s)
{
    return wcscat_s(reinterpret_cast<wchar_t*>(d), n, reinterpret_cast<const wchar_t*>(s));
}

static inline errno_t wcsncpy_s(unsigned short* d, size_t n, const wchar_t* s, size_t m)
{
    return wcsncpy_s(reinterpret_cast<wchar_t*>(d), n, s, m);
}

static inline errno_t wcsncpy_s(wchar_t* d, size_t n, const unsigned short* s, size_t m)
{
    return wcsncpy_s(d, n, reinterpret_cast<const wchar_t*>(s), m);
}

static inline errno_t wcsncpy_s(unsigned short* d, size_t n, const unsigned short* s, size_t m)
{
    return wcsncpy_s(reinterpret_cast<wchar_t*>(d), n, reinterpret_cast<const wchar_t*>(s), m);
}

static inline errno_t wcsncat_s(unsigned short* d, size_t n, const wchar_t* s, size_t m)
{
    return wcsncat_s(reinterpret_cast<wchar_t*>(d), n, s, m);
}

static inline errno_t wcsncat_s(wchar_t* d, size_t n, const unsigned short* s, size_t m)
{
    return wcsncat_s(d, n, reinterpret_cast<const wchar_t*>(s), m);
}

static inline errno_t wcsncat_s(unsigned short* d, size_t n, const unsigned short* s, size_t m)
{
    return wcsncat_s(reinterpret_cast<wchar_t*>(d), n, reinterpret_cast<const wchar_t*>(s), m);
}

template <class T, class U> inline T min(T a, U b)
{
    return a < b ? a : b;
}

template <class T, class U> inline T max(T a, U b)
{
    return a > b ? a : b;
}
