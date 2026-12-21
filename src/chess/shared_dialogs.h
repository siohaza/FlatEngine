#pragma once

#include <windows.h>

template <class T> class Array;

namespace SharedDialogs
{
namespace ChangeAppearance
{
struct SShowInfo
{
    HINSTANCE instance;
    HWND owner;
    void* streamFromFile;
    void* streamCallback;
    const wchar_t* gameStyleLabel;
    Array<void*>* gameStyleNames;
    Array<void*>* gameStyleThumbnails;
    int selectedGameStyle;
    const wchar_t* boardStyleLabel;
    Array<void*>* boardStyleNames;
    Array<void*>* boardStyleThumbnails;
    int selectedBoardStyle;
    const wchar_t* randomLabel;
    bool randomArt;
};
bool __stdcall Show(SShowInfo& info);
}
}
