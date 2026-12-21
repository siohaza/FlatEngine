#include <windows.h>
#include "../purbleplace/handlers.h"
#include "support.h"

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    HeapSetInformation(0, static_cast<HEAP_INFORMATION_CLASS>(1), 0, 0);
    if (!IsGamePlayable(L"Shell-InBoxGames-Shanghai-EnableGame"))
        return 1;
    g_hInstance = hInstance;
    EngineHandler handler;
    return InitializeEngine(&handler, 0) ? 0 : 1;
}
