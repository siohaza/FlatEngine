#include "containers.h"
#include <windows.h>

#include "../oberlib/dialog.h"

// GLOBAL: PURBLEPLACE 0x01038b38
extern const wchar_t fatalTitle[] = L"Fatal Error";

// GLOBAL: PURBLEPLACE 0x01038b50
extern const wchar_t outOfMemory[] = L"Out of memory.";

void __stdcall CheckAllocation(const void* memory)
{
    if (!memory)
    {
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xfffe), fatalTitle, outOfMemory, true);
        ExitProcess(0);
    }
}
