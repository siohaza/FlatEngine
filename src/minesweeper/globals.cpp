#include <new>
#include "globals.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/timer.h"
#include "../purbleplace/handlers.h"
#include "../runtime/oberlib/str.h"
#include "../purbleplace/xmlnode.h"
#include "../purbleplace/audio.h"

// GLOBAL: MINESWEEPER 0x01073ce8
CommonControllerThread* g_pCommonController;

// GLOBAL: MINESWEEPER 0x01073d5c
XmlManager* g_pXmlManager;

// GLOBAL: MINESWEEPER 0x01073d8f
bool g_bMinesweeperStyle;

// GLOBAL: MINESWEEPER 0x01073200
const wchar_t* gameXml = L"UI\\Minesweeper.xml";
// GLOBAL: MINESWEEPER 0x010731f4
const wchar_t* saveGameFilename = L"Minesweeper.MineSweeperSave-ms";
// GLOBAL: MINESWEEPER 0x010731e8
const wchar_t* settingsFilename = L"MinesweeperSettings.xml";

// GLOBAL: MINESWEEPER 0x01073228
HINSTANCE g_hInstance;

// GLOBAL: MINESWEEPER 0x0107322c
HMENU g_hMainMenu;

// GLOBAL: MINESWEEPER 0x01073230
bool g_cheatKeysEnabled;

// GLOBAL: MINESWEEPER 0x01073231
bool g_Flowerbed;

// GLOBAL: MINESWEEPER 0x01073ce0
HWND g_hWnd;

// GLOBAL: MINESWEEPER 0x01073cf0
IEngineInterface* g_pInterface;

// GLOBAL: MINESWEEPER 0x01073d80
HWND g_hWndStatus;

// GLOBAL: MINESWEEPER 0x01074e08
bool g_bDebugEnabled;

bool g_bRun = true;

namespace ConUI
{
extern const wchar_t baseNodeType[] = L"Base";
}
