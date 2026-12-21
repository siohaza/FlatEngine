#include "handlers.h"

// GLOBAL: PURBLEPLACE 0x0101c078
extern const wchar_t gamePolicy[] = L"Shell-InBoxGames-PurblePlace-EnableGame";

// FUNCTION: PURBLEPLACE 0x0104ebd1
int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    int result = 0;

    HeapSetInformation(0, static_cast<HEAP_INFORMATION_CLASS>(1), 0, 0);
    if (!IsGamePlayable(gamePolicy))
        return 1;
    g_hInstance = instance;
    EngineHandler* engine = new EngineHandler;
    IControllerInterface* controller = new ControllerHandler;
    if (!InitializeEngine(engine, controller))
        result = 1;
    delete engine;
    delete controller;
    return result;
}
