#include <new>
#include "mslog.h"
#include "strings.h"

// FUNCTION: MINESWEEPER 0x0101b014
const wchar_t* __stdcall MsLog::MsLogResolver(unsigned int logType)
{
    const wchar_t* result = 0;
    switch (logType)
    {
    case 0x10000:
        result = strGeneral;
        break;
    case 0x20000:
        result = strErr;
        break;
    case 0x40000:
        result = strWarn;
        break;
    case 0x80000:
        result = strEvents;
        break;
    case 0x100000:
        result = strScoring;
        break;
    case 0x200000:
        result = strBoardlogic;
        break;
    case 0x400000:
        result = strLoadsave;
        break;
    case 0x800000:
        result = strSound;
        break;
    }
    return result;
}
