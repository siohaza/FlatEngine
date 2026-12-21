#pragma once

enum ETileStatus
{
    OneMine = 1,
    TwoMines,
    ThreeMines,
    FourMines,
    FiveMines,
    SixMines,
    SevenMines,
    EightMines,
    Covered = 9,
    Flagged = 10,
    Question = 11,
    Empty = 12
};

enum EGameState
{
    GameStateNone = 0,
    GameStatePlaying = 1,
    GameStateDone = 2,
    GameStateWon = 3,
    GameStateLost = 4
};
