#include "support.h"
#include "gamesolitaire.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/xmlnode.h"

HINSTANCE g_hInstance;
bool g_bSaveOnExit = true;
bool g_bDebugEnabled;
GameSolitaire* g_pGameSolitaire;
XmlManager* g_pXmlManager;
IEngineInterface* g_pInterface;
HMENU g_hMainMenu;
HMENU g_hContextMenu;
HWND g_hWnd;
bool g_bRun = true;
const float g_oneThirtieth = 0.033333335f;

Str g_layoutXmlNames[6] = {Str(L"UI/Board/layouts/turtleLayout.xml"), Str(L"UI/Board/layouts/dragonLayout.xml"),
                           Str(L"UI/Board/layouts/catLayout.xml"),    Str(L"UI/Board/layouts/fortressLayout.xml"),
                           Str(L"UI/Board/layouts/crabLayout.xml"),   Str(L"UI/Board/layouts/spiderLayout.xml")};

Str g_backgroundModes[5] = {
    Str(L"UI\\Board\\backgrounds\\seagrassSprite.xml"), Str(L"UI\\Board\\backgrounds\\greenfeltSprite.xml"),
    Str(L"UI\\Board\\backgrounds\\brownfeltSprite.xml"), Str(L"UI\\Board\\backgrounds\\redfeltSprite.xml"),
    Str(L"UI\\Board\\backgrounds\\blossomSprite.xml")};

template <class T> T* Singleton<T>::s_Singleton = 0;

template struct Singleton<DllFileMgr>;

bool DllFileMgr::GetResourceBuffer(const Str& name, unsigned char** buffer, unsigned int* size)
{
    if (!buffer || !size || !g_pXmlManager)
        return false;
    const unsigned char* data = 0;
    unsigned int length = 0;
    if (!g_pXmlManager->LoadResourceBytes(name.text, &data, &length) || !data || !length)
        return false;
    unsigned char* copy = new unsigned char[length];
    if (!copy)
        return false;
    memcpy(copy, data, length);
    *buffer = copy;
    *size = length;
    return true;
}

void __stdcall Engine_SetDPI(bool doubleDpi)
{
    g_bDoubleDPI = doubleDpi;
}

namespace ConUI
{
extern const wchar_t baseNodeType[] = L"Base";
}
