#pragma once

enum EDifficulty
{
    Beginner = 1,
    Intermediate,
    Expert,
    Custom
};

int __stdcall EDifficultyToWidth(EDifficulty difficulty);
int __stdcall EDifficultyToHeight(EDifficulty difficulty);
int __stdcall EDifficultyToMineCount(EDifficulty difficulty);
#include "../runtime/oberlib/str.h"
Str __stdcall EDifficultyToStr(EDifficulty difficulty);
Str __stdcall EDifficultyToLocalizedStr(EDifficulty difficulty);
