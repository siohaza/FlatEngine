#include <new>
#include "error.h"
#include "difficulty.h"
#include "../runtime/oberlib/logging.h"

// GLOBAL: MINESWEEPER 0x0100ab28
extern const wchar_t errorPrefix[] = L"!!! ";

// GLOBAL: MINESWEEPER 0x010078a0
extern const wchar_t invalidDifficulty[] = L"Invalid difficulty";

// FUNCTION: MINESWEEPER 0x0101ae7b
int __stdcall EDifficultyToWidth(EDifficulty difficulty)
{
    switch (difficulty)
    {
    case Beginner:
        return 9;
    case Intermediate:
        return 16;
    case Expert:
        return 30;
    default:
        StrErr(invalidDifficulty, true);
        return 9;
    }
}

// FUNCTION: MINESWEEPER 0x0101aeb4
int __stdcall EDifficultyToHeight(EDifficulty difficulty)
{
    switch (difficulty)
    {
    case Beginner:
        return 9;
    case Intermediate:
        return 16;
    case Expert:
        return 16;
    default:
        StrErr(invalidDifficulty, true);
        return 9;
    }
}

// FUNCTION: MINESWEEPER 0x0101aee9
int __stdcall EDifficultyToMineCount(EDifficulty difficulty)
{
    switch (difficulty)
    {
    case Beginner:
        return 10;
    case Intermediate:
        return 40;
    case Expert:
        return 99;
    default:
        StrErr(invalidDifficulty, true);
        return 10;
    }
}

// FUNCTION: MINESWEEPER 0x01023128
void __stdcall StrErr(Str message, int level, bool)
{
    Str formatted(errorPrefix);
    formatted += message;
    Log(level | 0x20000, formatted.text);
}

// FUNCTION: MINESWEEPER 0x01023181
void __stdcall StrErr(Str message, bool fatal)
{
    StrErr(message, 0x30000, fatal);
}
