#include "resources.h"
#include "gamewindow.h"
#include "handlers.h"
#include "../oberlib/dialog.h"

#include "../oberlib/windows_policy.h"

bool __stdcall IsGamePlayable(const wchar_t* policy)
{
    if (GetSystemMetrics(SM_CLEANBOOT))
    {
        DialogHelper::ShowMessageBox(901, 884, 1, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
        return false;
    }
    DWORD enabled = 1;
    if (FAILED(ReadWindowsPolicy(policy, &enabled)))
        enabled = 0;
    return enabled == 1;
}

bool __stdcall InitializeEngine(IEngineInterface* engine, IControllerInterface*)
{
    if (!engine)
        return false;
    HINSTANCE executable = g_hInstance;
    InitializeResources(executable);
    g_hInstance = g_hResourceInstance;
    bool previousHost = g_bHostShell;
    g_bHostShell = false;
    bool success = RunGameWindow(*engine, L".");
    g_bHostShell = previousHost;
    g_hInstance = executable;
    ReleaseResources();
    return success;
}
