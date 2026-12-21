#include "inkball.h"
#include <stdio.h>
#include <wchar.h>

namespace
{
HINSTANCE LoadLocalizedResourceModule()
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
    for (int i = 0; i < 3 && !module; ++i)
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
}

namespace Helpers
{
__declspec(noinline) CLogBlock::CLogBlock(const char*, long*) {}

__declspec(noinline) CLogBlock::~CLogBlock() {}

int __stdcall GetSystemMetrics(int nIndex, long* result)
{
    int value = ::GetSystemMetrics(nIndex);
    if (result)
        *result = 0;
    return value;
}

int __stdcall GetClientRect(HWND hwnd, tagRECT* rect, long* result)
{
    int ok = ::GetClientRect(hwnd, rect);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

HINSTANCE __stdcall GetLocalizedResourceModule()
{
    HINSTANCE module = LoadLocalizedResourceModule();
    return module ? module : GetModuleHandleW(0);
}

int __stdcall LoadStringW(HINSTANCE hInstance, unsigned int id, wchar_t* buffer, int maxCount, long* result)
{
    HINSTANCE module = hInstance;
    if (!module || module == GetModuleHandleW(0))
        module = GetLocalizedResourceModule();
    int length = ::LoadStringW(module, id, buffer, maxCount);
    if (result)
        *result = 0;
    return length;
}

HACCEL __stdcall LoadAcceleratorsW(HINSTANCE hInstance, const wchar_t* name)
{
    HINSTANCE module = hInstance;
    if (!module || module == GetModuleHandleW(0))
        module = GetLocalizedResourceModule();
    return ::LoadAcceleratorsW(module, name);
}

HMENU __stdcall LoadMenuW(HINSTANCE hInstance, const wchar_t* name)
{
    HINSTANCE module = hInstance;
    if (!module || module == GetModuleHandleW(0))
        module = GetLocalizedResourceModule();
    return ::LoadMenuW(module, name);
}

long __stdcall RegOpenKeyExW(HKEY hKey, const wchar_t* subKey, DWORD options, DWORD desired, HKEY* resultKey,
                             long* result)
{
    long error = ::RegOpenKeyExW(hKey, subKey, options, desired, resultKey);
    if (result)
        *result = error;
    return error;
}

long __stdcall RegCreateKeyExW(HKEY hKey, const wchar_t* subKey, DWORD reserved, wchar_t* className, DWORD options,
                               DWORD desired, LPSECURITY_ATTRIBUTES security, HKEY* resultKey, LPDWORD disposition,
                               long* result)
{
    long error =
        ::RegCreateKeyExW(hKey, subKey, reserved, className, options, desired, security, resultKey, disposition);
    if (result)
        *result = error;
    return error;
}

long __stdcall RegSetValueExW(HKEY hKey, const wchar_t* valueName, DWORD reserved, DWORD type, BYTE* data,
                              DWORD dataSize, long* result)
{
    long error = ::RegSetValueExW(hKey, valueName, reserved, type, data, dataSize);
    if (result)
        *result = error;
    return error;
}

long __stdcall RegQueryValueExW(HKEY hKey, const wchar_t* valueName, LPDWORD reserved, LPDWORD type, BYTE* data,
                                LPDWORD dataSize, long* result)
{
    long error = ::RegQueryValueExW(hKey, valueName, reserved, type, data, dataSize);
    if (result)
        *result = error;
    return error;
}

long __stdcall RegCloseKey(HKEY hKey, long* result)
{
    long error = ::RegCloseKey(hKey);
    if (result)
        *result = error;
    return error;
}

HRSRC __stdcall FindResourceW(HINSTANCE hModule, const wchar_t* name, const wchar_t* type, long* result)
{
    long error = 0;
    HRSRC resource = ::FindResourceW(hModule, name, type);
    if (!resource)
    {
        DWORD lastError = ::GetLastError();
        if (static_cast<int>(lastError) > 0)
            lastError = (lastError & 0xffff) | 0x80070000;
        error = static_cast<long>(lastError);
    }
    if (result)
        *result = error;
    return resource;
}

void* __stdcall LoadResource(HINSTANCE hModule, HRSRC resource, long* result)
{
    long error = 0;
    void* data = ::LoadResource(hModule, resource);
    if (!data)
    {
        DWORD lastError = ::GetLastError();
        if (static_cast<int>(lastError) > 0)
            lastError = (lastError & 0xffff) | 0x80070000;
        error = static_cast<long>(lastError);
    }
    if (result)
        *result = error;
    return data;
}

HGDIOBJ __stdcall SelectObject(HDC hdc, HGDIOBJ object, long* result)
{
    HGDIOBJ previous = ::SelectObject(hdc, object);
    if (result)
        *result = previous ? 0 : static_cast<long>(::GetLastError());
    return previous;
}

int __stdcall DeleteObject(HGDIOBJ object, long* result)
{
    int ok = ::DeleteObject(object);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall DeleteDC(HDC hdc, long* result)
{
    int ok = ::DeleteDC(hdc);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall GetObjectW(HGDIOBJ object, int size, void* buffer, long* result)
{
    int copied = ::GetObjectW(object, size, buffer);
    if (result)
        *result = copied ? 0 : static_cast<long>(::GetLastError());
    return copied;
}

HDC __stdcall CreateCompatibleDC(HDC hdc, long* result)
{
    HDC dc = ::CreateCompatibleDC(hdc);
    if (result)
        *result = dc ? 0 : static_cast<long>(::GetLastError());
    return dc;
}

int __stdcall GetWindowRect(HWND hwnd, tagRECT* rect, long* result)
{
    int ok = ::GetWindowRect(hwnd, rect);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

HICON __stdcall LoadIconW(HINSTANCE hInstance, const wchar_t* name, long* result)
{
    HICON icon = ::LoadIconW(hInstance, name);
    if (result)
        *result = icon ? 0 : static_cast<long>(::GetLastError());
    return icon;
}

HANDLE __stdcall LoadImageW(HINSTANCE hInstance, const wchar_t* name, UINT type, int cx, int cy, UINT flags,
                            long* result)
{
    HANDLE image = ::LoadImageW(hInstance, name, type, cx, cy, flags);
    if (result)
        *result = image ? 0 : static_cast<long>(::GetLastError());
    return image;
}

HICON __stdcall LoadCursorW(HINSTANCE hInstance, const wchar_t* name, long* result)
{
    HICON cursor = ::LoadCursorW(hInstance, name);
    if (result)
        *result = cursor ? 0 : static_cast<long>(::GetLastError());
    return cursor;
}

int __stdcall PostMessageW(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, long* result)
{
    int ok = ::PostMessageW(hwnd, msg, wParam, lParam);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall CloseHandle(HANDLE handle, long* result)
{
    int ok = ::CloseHandle(handle);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall SystemParametersInfoW(UINT action, UINT param, void* data, UINT winIni, long* result)
{
    int ok = ::SystemParametersInfoW(action, param, data, winIni);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall UpdateWindow(HWND hwnd, long* result)
{
    int ok = ::UpdateWindow(hwnd);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

int __stdcall SetWindowPos(HWND hwnd, HWND insertAfter, int x, int y, int cx, int cy, UINT flags, long* result)
{
    int ok = ::SetWindowPos(hwnd, insertAfter, x, y, cx, cy, flags);
    if (result)
        *result = ok ? 0 : static_cast<long>(::GetLastError());
    return ok;
}

HWND __stdcall CreateWindowExW(DWORD exStyle, const wchar_t* className, const wchar_t* windowName, DWORD style, int x,
                               int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, void* param,
                               long* result)
{
    HWND hwnd =
        ::CreateWindowExW(exStyle, className, windowName, style, x, y, width, height, parent, menu, instance, param);
    if (result)
        *result = hwnd ? 0 : static_cast<long>(::GetLastError());
    return hwnd;
}
}

int __stdcall CTabLicense::CanRunInkball()
{
    return 1;
}

namespace TabUtils
{
long __stdcall TabQueryPolicyValue(const wchar_t* name, int flags, int* value, int* result)
{
    return -1;
}
}