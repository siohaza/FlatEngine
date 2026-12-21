#include "inkball.h"
#include <stdlib.h>

// FUNCTION: INKBALL 0x01009ca9
void __stdcall DisplayBoardLoadMsg()
{
    Helpers::CLogBlock block("DisplayBoardLoadMsg", 0);
    WCHAR text[256];
    WCHAR caption[64];
    Helpers::LoadStringW(0, StringErrorCaption, caption, 0x40, 0);
    Helpers::LoadStringW(0, StringBoardLoadError, text, 0x100, 0);
    MessageBoxW(0, text, caption, MB_OK | MB_ICONWARNING);
    exit(0);
}
