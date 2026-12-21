#include "dialog.h"

namespace SharedDialogs
{
namespace ResetStatistics
{
enum
{
    kDialogResetStatistics = 0x1F7,
    kStringResetTitle = 6010,
    kStringResetInstruction = 6011,
    kStringResetYes = 6012,
    kStringResetNo = 6013
};

bool __stdcall Show(HWND parent)
{
    const TASKDIALOG_BUTTON buttons[] = {{IDOK, MAKEINTRESOURCEW(kStringResetYes)},
                                         {IDCANCEL, MAKEINTRESOURCEW(kStringResetNo)}};
    unsigned int results[2] = {IDOK, IDCANCEL};
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.hwndParent = parent;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION;
    config.pszWindowTitle = MAKEINTRESOURCEW(kStringResetTitle);
    config.pszMainInstruction = MAKEINTRESOURCEW(kStringResetInstruction);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = IDOK;
    int result = DialogHelper::ShowDialog(&config, kDialogResetStatistics, results, 2, 0, 0);
    return result == IDOK;
}
}
}
