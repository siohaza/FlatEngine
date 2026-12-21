#pragma once

#include "board.h"
#include "move.h"

enum EMoveType
{
    MOVE_FAILURE_NONE = 0,
    MOVE_FAILURE_INVALID = 1,
    MOVE_FAILURE_BLOCKED = 2,
    MOVE_FAILURE_BAD_PATH = 3,
    MOVE_FAILURE_CASTLE = 4,
    MOVE_FAILURE_ENPASSANT = 5,
    MOVE_NORMAL = 6,
    MOVE_ENPASSANT = 7,
    MOVE_CASTLE = 8,
    MOVE_PROMOTE_KNIGHT = 9,
    MOVE_PROMOTE_BISHOP = 10,
    MOVE_PROMOTE_ROOK = 11,
    MOVE_PROMOTE_QUEEN = 12
};

class GameRules
{
  public:
    GameRules();
    EMoveType DetermineMoveFailure(const Board& board, int fromX, int fromY, int toX, int toY) const;
    bool IsSquareAttackable(const Board& board, int x, int y, ESide side, int* outX, int* outY) const;
    bool IsKingInCheck(const Board& board, ESide side, int* checkSquare) const;
    int GetCheckmateSquares(const Board& board, ESide side, int (*squares)[2]);
    MoveArray GetMoves(const Board& board, int x, int y, bool captureOnly) const;
    Move ConvertToMove(const Board& board, int fromX, int fromY, int toX, int toY) const;
    bool ValidateMove(const Board& board, const Move& move) const;
    bool GetMoveOrigin(const Board& board, int* fromX, int* fromY, int* toX, int* toY, EPieceType pieceType, int knownX,
                       int knownY, bool castleFlag, bool enPassantFlag, ESide side) const;
};
