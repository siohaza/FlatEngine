#include "board.h"

const int Pawn::sPassiveMovesInitialCount = 2;
const int Pawn::sPassiveMovesInitial[] = {0, -1, 0, -2};
const int Pawn::sPassiveMovesCount = 1;
const int Pawn::sPassiveMoves[] = {0, -1};
const int Pawn::sCaptureMovesCount = 2;
const int Pawn::sCaptureMoves[] = {-1, -1, 1, -1};

const int Knight::sPassiveMovesCount = 8;
const int Knight::sPassiveMoves[] = {-1, 2, 1, 2, -2, 1, 2, 1, -2, -1, 2, -1, -1, -2, 1, -2};

const int Bishop::sPassiveMovesCount = 28;
const int Bishop::sPassiveMoves[] = {-7, 7,  -6, 6,  -5, 5,  -4, 4,  -3, 3,  -2, 2,  -1, 1,  1,  1,  2,  2,  3,
                                     3,  4,  4,  5,  5,  6,  6,  7,  7,  -7, -7, -6, -6, -5, -5, -4, -4, -3, -3,
                                     -2, -2, -1, -1, 1,  -1, 2,  -2, 3,  -3, 4,  -4, 5,  -5, 6,  -6, 7,  -7};

const int Rook::sPassiveMovesCount = 28;
const int Rook::sPassiveMoves[] = {-7, 0, -6, 0, -5, 0,  -4, 0,  -3, 0,  -2, 0,  -1, 0,  1, 0,  2, 0, 3,
                                   0,  4, 0,  5, 0,  6,  0,  7,  0,  0,  7,  0,  6,  0,  5, 0,  4, 0, 3,
                                   0,  2, 0,  1, 0,  -1, 0,  -2, 0,  -3, 0,  -4, 0,  -5, 0, -6, 0, -7};

const int Queen::sPassiveMovesCount = 56;
const int Queen::sPassiveMoves[] = {
    -7, 7,  -6, 6,  -5, 5,  -4, 4,  -3, 3,  -2, 2,  -1, 1,  1, 1,  2, 2,  3, 3,  4, 4,  5, 5,  6, 6,  7, 7,
    -7, -7, -6, -6, -5, -5, -4, -4, -3, -3, -2, -2, -1, -1, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5, 6, -6, 7, -7,
    -7, 0,  -6, 0,  -5, 0,  -4, 0,  -3, 0,  -2, 0,  -1, 0,  1, 0,  2, 0,  3, 0,  4, 0,  5, 0,  6, 0,  7, 0,
    0,  7,  0,  6,  0,  5,  0,  4,  0,  3,  0,  2,  0,  1,  0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7};

const int King::sPassiveMovesCount = 8;
const int King::sPassiveMoves[] = {-1, 1, 0, 1, 1, 1, -1, 0, 1, 0, -1, -1, 0, -1, 1, -1};
