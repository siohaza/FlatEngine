#include <new>
#include "difficulty.h"
#include "error.h"
#include "strings.h"
#include <windows.h>
#include "../runtime/oberlib/dialog.h"

extern const wchar_t invalidDifficulty[];

// FUNCTION: MINESWEEPER 0x0101af22
Str __stdcall EDifficultyToStr(EDifficulty difficulty)
{
    switch (difficulty)
    {
    case Beginner:
        return Str(strBeginner);
    case Intermediate:
        return Str(strIntermediate);
    case Expert:
        return Str(strAdvanced);
    case Custom:
        return Str(strCustom);
    default:
        StrErr(Str(invalidDifficulty), true);
        return Str(strUnknown);
    }
}

// FUNCTION: MINESWEEPER 0x0101af84
Str __stdcall EDifficultyToLocalizedStr(EDifficulty difficulty)
{
    Str result(strString);
    switch (difficulty)
    {
    case Beginner:
    {
        wchar_t* localized = LocalizeMessage(strA42480UiDifficu);
        result = localized;
        LocalFree(localized);
        break;
    }
    case Intermediate:
    {
        wchar_t* localized = LocalizeMessage(strA56413UiDifficu);
        result = localized;
        LocalFree(localized);
        break;
    }
    case Expert:
    {
        wchar_t* localized = LocalizeMessage(strA57645UiDifficu);
        result = localized;
        LocalFree(localized);
        break;
    }
    case Custom:
    {
        wchar_t* localized = LocalizeMessage(strA55644UiDifficu);
        result = localized;
        LocalFree(localized);
        break;
    }
    default:
        StrErr(Str(invalidDifficulty), true);
        break;
    }
    return result;
}
