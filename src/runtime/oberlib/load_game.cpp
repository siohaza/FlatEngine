#include "dialog.h"

namespace
{
enum
{
    kDialogLoadGame = 0x1F6,
    kDialogLoadGameMediaCenter = 0x1FA,
    kTitleSavedGameFound = 0x178B,
    kMemberRememberContinue = 0x1390,
    kStringLoadTitle = 6006,
    kStringLoadInstruction = 6007,
    kStringLoadContinue = 6008,
    kStringLoadNew = 6009,
    kStringLoadRemember = 6023
};

bool s_rememberContinueGame = false;

INT_PTR CALLBACK LoadGameDialogProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_INITDIALOG)
    {
        DialogHelper::CenterDialog(hwnd);
        return TRUE;
    }
    if (message == WM_COMMAND)
    {
        unsigned int commandId = LOWORD(wParam);
        if (commandId == IDOK || commandId == IDCANCEL)
        {
            DialogHelper::DismissDialog(hwnd, static_cast<int>(commandId));
        }
        else if (commandId == kMemberRememberContinue)
        {
            s_rememberContinueGame = SendMessageW(reinterpret_cast<HWND>(lParam), BM_GETCHECK, 0, 0) == BST_CHECKED;
        }
        return TRUE;
    }
    return FALSE;
}
}

namespace SharedDialogs
{
namespace LoadGame
{
bool __stdcall Show(HWND hwnd, bool mediaCenter, bool* useAutoload)
{
    if (useAutoload)
        *useAutoload = false;
    const TASKDIALOG_BUTTON buttons[] = {{IDOK, MAKEINTRESOURCEW(kStringLoadContinue)},
                                         {IDCANCEL, MAKEINTRESOURCEW(kStringLoadNew)}};
    unsigned int results[2] = {IDOK, IDCANCEL};
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.hwndParent = hwnd;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION;
    config.pszWindowTitle = MAKEINTRESOURCEW(kStringLoadTitle);
    config.pszMainInstruction = MAKEINTRESOURCEW(kStringLoadInstruction);
    config.pszVerificationText = MAKEINTRESOURCEW(kStringLoadRemember);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = IDOK;
    int result;
    if (mediaCenter)
    {
        s_rememberContinueGame = false;
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(kDialogLoadGameMediaCenter), hwnd, LoadGameDialogProc, 2,
                                            false, kTitleSavedGameFound, 0);
        if (useAutoload)
            *useAutoload = s_rememberContinueGame;
    }
    else
    {
        result = DialogHelper::ShowDialog(&config, kDialogLoadGame, results, 2, 0, useAutoload);
    }
    return result == IDOK;
}
}
}
