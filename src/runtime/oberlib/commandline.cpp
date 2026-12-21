#include <windows.h>
#include <shellapi.h>
#include <wchar.h>
#include <string.h>
#include "../oberlib/str.h"

bool __stdcall GetCommandLineFilename(wchar_t* destination, unsigned int size)
{
    int argumentCount = 0;
    LPWSTR* arguments = CommandLineToArgvW(GetCommandLineW(), &argumentCount);
    if (!arguments)
        return false;
    int index = 1;
    while (index < argumentCount)
    {
        unsigned short first = arguments[index][0];
        if (first != L'/' && first != L'-')
        {
            if (destination)
                wcsncpy_s(destination, size, arguments[index], _TRUNCATE);
            LocalFree(arguments);
            return true;
        }
        ++index;
    }
    LocalFree(arguments);
    return false;
}

bool __stdcall CheckCommandLineArg(const wchar_t* arg)
{
    int argumentCount = 0;
    LPWSTR* arguments = CommandLineToArgvW(GetCommandLineW(), &argumentCount);
    bool found = false;
    if (arguments && argumentCount > 1)
    {
        for (int i = 1; i < argumentCount; ++i)
        {
            if (wcscmp(arguments[i], arg) == 0)
            {
                found = true;
                break;
            }
        }
    }
    LocalFree(arguments);
    return found;
}

namespace
{
void EatMessages(UINT minimum, UINT maximum)
{
    MSG message;
    while (PeekMessageW(&message, 0, minimum, maximum, PM_REMOVE))
    {
    }
}
}

void __stdcall EatUserInputMessages(bool first, bool second)
{
    if (first)
    {
        EatMessages(0x100, 0x100);
        EatMessages(0x102, 0x104);
        EatMessages(0x106, 0x107);
    }
    if (second)
    {
        EatMessages(0x200, 0x201);
        EatMessages(0x203, 0x204);
        EatMessages(0x206, 0x207);
        EatMessages(0x209, 0x20B);
        EatMessages(0x20D, 0x20D);
    }
}
