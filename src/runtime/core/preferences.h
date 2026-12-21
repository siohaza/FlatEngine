#pragma once
#include <windows.h>
#include "appearance.h"

namespace BoardWindow
{

class Preferences
{
    HKEY key;

  public:
    Preferences() : key(0) {}
    ~Preferences()
    {
        if (key)
            RegCloseKey(key);
    }

    void Open(const wchar_t* path)
    {
        RegCreateKeyExW(HKEY_CURRENT_USER, path, 0, 0, 0, KEY_QUERY_VALUE | KEY_SET_VALUE, 0, &key, 0);
    }

    int Read(const wchar_t* name, int low, int high, int fallback) const
    {
        DWORD type = 0, value = 0, size = sizeof value;
        if (!key || RegQueryValueExW(key, name, 0, &type, reinterpret_cast<BYTE*>(&value), &size) != ERROR_SUCCESS ||
            type != REG_DWORD || size != sizeof value || value < static_cast<DWORD>(low) ||
            value > static_cast<DWORD>(high))
            return fallback;
        return static_cast<int>(value);
    }

    void Write(const wchar_t* name, DWORD value)
    {
        if (key)
            RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof value);
    }

    void SaveWindow(HWND owner)
    {
        WINDOWPLACEMENT placement = {};
        placement.length = sizeof placement;
        if (!key || !GetWindowPlacement(owner, &placement))
            return;
        bool maximized = IsZoomed(owner) || (IsIconic(owner) && (placement.flags & WPF_RESTORETOMAXIMIZED));
        if (RegSetValueExW(key, L"WindowBounds", 0, REG_BINARY,
                           reinterpret_cast<const BYTE*>(&placement.rcNormalPosition), sizeof(RECT)) == ERROR_SUCCESS)
            Write(L"Maximized", maximized);
    }

    bool RestoreWindow(HWND owner) const
    {
        WINDOWPLACEMENT placement = {};
        placement.length = sizeof placement;
        RECT& bounds = placement.rcNormalPosition;
        DWORD type = 0, size = sizeof bounds;
        if (!key ||
            RegQueryValueExW(key, L"WindowBounds", 0, &type, reinterpret_cast<BYTE*>(&bounds), &size) !=
                ERROR_SUCCESS ||
            type != REG_BINARY || size != sizeof bounds)
            return false;

        MONITORINFO monitor = {};
        monitor.cbSize = sizeof monitor;
        if (!GetMonitorInfoW(MonitorFromRect(&bounds, MONITOR_DEFAULTTONULL), &monitor))
            return false;
        RECT work = monitor.rcWork;
        OffsetRect(&work, monitor.rcMonitor.left - work.left, monitor.rcMonitor.top - work.top);
        LONGLONG width = static_cast<LONGLONG>(bounds.right) - bounds.left;
        LONGLONG height = static_cast<LONGLONG>(bounds.bottom) - bounds.top;
        if (width < 100 || height < 100 || width > work.right - work.left || height > work.bottom - work.top)
            return false;
        if (bounds.left < work.left)
            OffsetRect(&bounds, work.left - bounds.left, 0);
        if (bounds.top < work.top)
            OffsetRect(&bounds, 0, work.top - bounds.top);
        if (bounds.right > work.right)
            OffsetRect(&bounds, work.right - bounds.right, 0);
        if (bounds.bottom > work.bottom)
            OffsetRect(&bounds, 0, work.bottom - bounds.bottom);
        placement.showCmd = Read(L"Maximized", 0, 1, 0) ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
        return SetWindowPlacement(owner, &placement) != FALSE;
    }

    void ReadArt(Appearance& art, int pieces, int boards)
    {
        art.pieces = Read(L"Pieces", 0, pieces - 1, 0);
        art.board = Read(L"Board", 0, boards - 1, 0);
        art.random = Read(L"RandomAppearance", 0, 1, 0) != 0;
    }

    void WriteArt(const Appearance& art)
    {
        Write(L"Pieces", art.pieces);
        Write(L"Board", art.board);
        Write(L"RandomAppearance", art.random);
    }
};
}
