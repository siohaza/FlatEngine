#pragma once
#include <windows.h>

enum VictoryGame
{
    PurbleShop,
    ComfyCakes,
    PurblePairs
};

void PaintVictoryRank(HWND dialog, VictoryGame game, int rank);
