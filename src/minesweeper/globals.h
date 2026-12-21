#pragma once
#include <windows.h>
#include "../runtime/oberlib/str.h"

extern HINSTANCE g_hInstance;
extern HMENU g_hMainMenu;
extern bool g_cheatKeysEnabled;
extern bool g_Flowerbed;
extern HWND g_hWnd;
extern bool g_bDebugEnabled;
extern bool g_bMinesweeperStyle;

extern const wchar_t* gameXml;
extern const wchar_t* saveGameFilename;
extern const wchar_t* settingsFilename;
extern bool g_bMinesweeperStyle;
