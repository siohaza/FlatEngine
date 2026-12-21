#pragma once
#include <windows.h>
#include "../runtime/oberlib/str.h"
#include "../runtime/oberlib/logging.h"
#include "../runtime/oberlib/dialog.h"
#include "../purbleplace/containers.h"
#include "../purbleplace/state.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/widgets.h"
#include "../purbleplace/audio.h"

class DllFileMgr
{
  public:
    bool GetResourceBuffer(const Str& name, unsigned char** buffer, unsigned int* size);
};

template <class T> struct Singleton
{
    static T* s_Singleton;
};

bool __stdcall Ober_ReadFile(const wchar_t* fileName, unsigned char** buffer, unsigned int* size);

extern HWND g_hWnd;
extern HMENU g_hMainMenu;
extern HMENU g_hContextMenu;
extern HINSTANCE g_hInstance;
extern bool g_bSaveOnExit;
extern bool g_bDoubleDPI;
extern bool g_bDebugEnabled;
extern bool g_bRun;
extern const float g_oneThirtieth;
extern Str g_layoutXmlNames[6];
extern Str g_backgroundModes[5];
class GameSolitaire;
extern GameSolitaire* g_pGameSolitaire;
Str __stdcall RequestGetUsername(unsigned long size);
int __stdcall GetRandom(int min, int max);
void __stdcall StrErr(Str message, bool fatal);
void __stdcall StrErr(Str message, int level, bool fatal);
extern Str g_defaultSaveName;

class ChangeAppearanceDialog
{
  public:
    static void __stdcall Show();
};
void __stdcall Engine_SetDPI(bool doubleDpi);
namespace MahjongDialogs
{
void __stdcall StartStatsDialog();
void __stdcall StartAboutDialog();
void __stdcall StartWinLoseDialog(bool won);
void __stdcall StartChangeAppearanceDialog();
void __stdcall StartOptionDialog();
}
namespace MahjongTaskDialogs
{
void __stdcall StartNewGameDialog();
bool __stdcall StartLoadSavedDialog(HWND hwnd);
void __stdcall StartNoMoreMatchesDialog();
bool __stdcall StartResetStatsDialog(HWND hwnd);
bool __stdcall StartExitGameDialog(HWND hwnd);
}
