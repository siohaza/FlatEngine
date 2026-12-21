#include "gamerules.h"
#include "gamestate.h"
#include "str.h"
#include <windows.h>
#include <stdlib.h>

// FUNCTION: CHESS 0x0104e32b
EMoveType GameRules::DetermineMoveFailure(const Board& board, int fromX, int fromY, int toX, int toY) const
{
    const IPiece* piece = board.GetPiece(fromX, fromY);
    if (!piece)
        return MOVE_FAILURE_NONE;

    const int* moves = 0;
    bool found = false;
    int moveCount;
    if (!board.GetPiece(toX, toY))
        moveCount = piece->GetPassiveMoves(&moves);
    else
        moveCount = piece->GetCaptureMoves(&moves);
    for (int i = 0; i < moveCount; ++i)
    {
        int targetX = fromX + moves[i * 2];
        int targetY = fromY + moves[i * 2 + 1] * (2 * (piece->GetSide() == SIDE_WHITE) - 1);
        if (targetX == toX && targetY == toY)
            found = true;
    }

    if (piece->GetPieceType() == PIECE_KING)
    {
        ESide side = piece->GetSide();
        if (((side == SIDE_WHITE && fromX == 4 && fromY == 7 && toY == 7) ||
             (side == SIDE_BLACK && fromX == 4 && fromY == 0 && toY == 0)) &&
            abs(4 - toX) == 2)
            return MOVE_FAILURE_CASTLE;
    }

    if (board.GetEnPassantColumn() != -1 && piece->GetPieceType() == PIECE_PAWN)
    {
        ESide side = piece->GetSide();
        bool validRow = false;
        if (side == SIDE_BLACK)
        {
            if (fromY == 4)
                validRow = toY == 5;
        }
        else
        {
            if (fromY == 3)
                validRow = toY == 2;
        }
        if (validRow && toX == board.GetEnPassantColumn() && (toX == fromX + 1 || toX == fromX - 1))
            return MOVE_FAILURE_ENPASSANT;
    }

    if (!found)
        return MOVE_FAILURE_INVALID;
    if (piece->CanJump())
        return MOVE_FAILURE_BAD_PATH;

    int stepX = toX != fromX ? 2 * (fromX <= toX) - 1 : 0;
    int stepY = toY != fromY ? 2 * (fromY <= toY) - 1 : 0;
    int distX = abs(fromX - toX);
    int distY = abs(fromY - toY);
    int steps = 1;
    int maxDist = distY;
    int x = fromX + stepX;
    int y = fromY + stepY;
    for (;;)
    {
        if (distX > maxDist)
            maxDist = distX;
        if (steps >= maxDist)
            break;
        if (board.GetPiece(x, y))
            return MOVE_FAILURE_BLOCKED;
        ++steps;
        x += stepX;
        y += stepY;
        maxDist = distY;
    }
    return MOVE_FAILURE_BAD_PATH;
}

// FUNCTION: CHESS 0x0104e518
bool GameRules::IsSquareAttackable(const Board& board, int x, int y, ESide side, int* outX, int* outY) const
{
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const IPiece* piece = board.GetPiece(col, row);
            if (!piece || piece->GetSide() == side)
                continue;
            MoveArray moves = GetMoves(board, col, row, false);
            for (int i = 0; i < moves.GetSize(); ++i)
            {
                const Move& move = moves[i];
                if (move.toX == x && move.toY == y)
                {
                    if (outX)
                        *outX = col;
                    if (outY)
                        *outY = row;
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: CHESS 0x0104e5db
bool GameRules::IsKingInCheck(const Board& board, ESide side, int* checkSquare) const
{
    int kingX = -1;
    int kingY = -1;
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const IPiece* piece = board.GetPiece(col, row);
            if (piece && piece->GetSide() == side && piece->GetPieceType() == PIECE_KING)
            {
                kingX = col;
                kingY = row;
                row = 8;
                col = 8;
            }
        }
    }
    if (checkSquare)
        return IsSquareAttackable(board, kingX, kingY, side, checkSquare, checkSquare + 1);
    return IsSquareAttackable(board, kingX, kingY, side, 0, 0);
}

// FUNCTION: CHESS 0x0104e652
int GameRules::GetCheckmateSquares(const Board& board, ESide side, int (*squares)[2])
{
    int kingX;
    int kingY;
    board.GetKingLocation(&kingX, &kingY, side);
    squares[0][0] = kingX;
    squares[0][1] = kingY;
    int count = IsKingInCheck(board, side, squares[1]) + 1;

    static const int dirs[8][2] = {{-1, 0}, {-1, -1}, {0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}};
    for (int i = 0; i < 8; ++i)
    {
        int x = kingX + dirs[i][0];
        int y = kingY + dirs[i][1];
        if (x < 0 || y < 0 || x >= 8 || y >= 8)
            continue;
        const IPiece* piece = board.GetPiece(x, y);
        if (piece && piece->GetSide() == side)
            continue;

        Move move;
        move.moveType = MOVE_NORMAL;
        move.fromX = kingX;
        move.fromY = kingY;
        move.toX = x;
        move.toY = y;
        Board copy(board);
        copy.ApplyMove(move);
        if (IsSquareAttackable(copy, x, y, side, squares[count], squares[count] + 1))
        {
            ++count;
        }
    }
    return count;
}

// FUNCTION: CHESS 0x0104e7cd
MoveArray GameRules::GetMoves(const Board& board, int fromX, int fromY, bool legalOnly) const
{
    MoveArray result;
    const IPiece* piece = board.GetPiece(fromX, fromY);
    if (!piece)
        return result;

    const int* passiveMoves = 0;
    int passiveCount = piece->GetPassiveMoves(&passiveMoves);
    for (int i = 0; i < passiveCount; ++i)
    {
        int toX = fromX + passiveMoves[i * 2];
        int toY = fromY + (2 * (piece->GetSide() == SIDE_WHITE) - 1) * passiveMoves[i * 2 + 1];
        if (toX > 7 || toY > 7 || toX < 0 || toY < 0)
            continue;
        if (board.GetPiece(toX, toY))
            continue;
        if (!piece->CanJump())
        {
            int stepX = toX != fromX ? 2 * (fromX <= toX) - 1 : 0;
            int stepY = toY != fromY ? 2 * (fromY <= toY) - 1 : 0;
            int x = fromX + stepX;
            int y = fromY + stepY;
            bool blocked = false;
            while (x != toX || y != toY)
            {
                if (board.GetPiece(x, y))
                {
                    blocked = true;
                    break;
                }
                x += stepX;
                y += stepY;
            }
            if (blocked)
                continue;
        }

        Move move;
        move.moveType = MOVE_NORMAL;
        move.fromX = fromX;
        move.fromY = fromY;
        move.toX = toX;
        move.toY = toY;
        if (piece->GetPieceType() == PIECE_PAWN && (toY == 0 || toY == 7))
            move.moveType = MOVE_PROMOTE_QUEEN;

        if (!legalOnly)
        {
            result.Add(move);
        }
        else
        {
            Board copy(board);
            copy.ApplyMove(move);
            if (!IsKingInCheck(copy, piece->GetSide(), 0))
                result.Add(move);
        }
    }

    const int* captureMoves = 0;
    int captureCount = piece->GetCaptureMoves(&captureMoves);
    for (int i = 0; i < captureCount; ++i)
    {
        int toX = fromX + captureMoves[i * 2];
        int toY = fromY + (2 * (piece->GetSide() == SIDE_WHITE) - 1) * captureMoves[i * 2 + 1];
        if (toX > 7 || toY > 7 || toX < 0 || toY < 0)
            continue;
        const IPiece* target = board.GetPiece(toX, toY);
        if (!target || target->GetSide() == piece->GetSide())
            continue;
        if (!piece->CanJump())
        {
            int stepX = toX != fromX ? 2 * (fromX <= toX) - 1 : 0;
            int stepY = toY != fromY ? 2 * (fromY <= toY) - 1 : 0;
            int x = fromX + stepX;
            int y = fromY + stepY;
            bool blocked = false;
            while (x != toX || y != toY)
            {
                if (board.GetPiece(x, y))
                {
                    blocked = true;
                    break;
                }
                x += stepX;
                y += stepY;
            }
            if (blocked)
                continue;
        }

        Move move;
        move.moveType = MOVE_NORMAL;
        move.fromX = fromX;
        move.fromY = fromY;
        move.toX = toX;
        move.toY = toY;
        if (piece->GetPieceType() == PIECE_PAWN && (toY == 0 || toY == 7))
            move.moveType = MOVE_PROMOTE_QUEEN;

        if (!legalOnly)
        {
            result.Add(move);
        }
        else
        {
            Board copy(board);
            copy.ApplyMove(move);
            if (!IsKingInCheck(copy, piece->GetSide(), 0))
                result.Add(move);
        }
    }

    if (legalOnly)
    {
        if (piece->GetPieceType() == PIECE_KING && !piece->m_moved)
        {
            ESide side = piece->GetSide();
            if (side == SIDE_WHITE && fromX == 4 && fromY == 7)
            {
                const IPiece* rook = board.GetPiece(0, 7);
                if (rook && rook->GetPieceType() == PIECE_ROOK && rook->GetSide() == SIDE_WHITE && !rook->m_moved &&
                    !board.GetPiece(1, 7) && !board.GetPiece(2, 7) && !board.GetPiece(3, 7) &&
                    !IsKingInCheck(board, SIDE_WHITE, 0) && !IsSquareAttackable(board, 3, 7, SIDE_WHITE, 0, 0))
                {
                    Move move;
                    move.moveType = MOVE_CASTLE;
                    move.fromX = 4;
                    move.fromY = 7;
                    move.toX = 2;
                    move.toY = 7;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, SIDE_WHITE, 0))
                        result.Add(move);
                }
                rook = board.GetPiece(7, 7);
                if (rook && rook->GetPieceType() == PIECE_ROOK && rook->GetSide() == SIDE_WHITE && !rook->m_moved &&
                    !board.GetPiece(5, 7) && !board.GetPiece(6, 7) && !IsKingInCheck(board, SIDE_WHITE, 0) &&
                    !IsSquareAttackable(board, 5, 7, SIDE_WHITE, 0, 0))
                {
                    Move move;
                    move.moveType = MOVE_CASTLE;
                    move.fromX = 4;
                    move.fromY = 7;
                    move.toX = 6;
                    move.toY = 7;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, SIDE_WHITE, 0))
                        result.Add(move);
                }
            }
            if (side == SIDE_BLACK && fromX == 4 && fromY == 0)
            {
                const IPiece* rook = board.GetPiece(0, 0);
                if (rook && rook->GetPieceType() == PIECE_ROOK && rook->GetSide() == SIDE_BLACK && !rook->m_moved &&
                    !board.GetPiece(1, 0) && !board.GetPiece(2, 0) && !board.GetPiece(3, 0) &&
                    !IsKingInCheck(board, SIDE_BLACK, 0) && !IsSquareAttackable(board, 3, 0, SIDE_BLACK, 0, 0))
                {
                    Move move;
                    move.moveType = MOVE_CASTLE;
                    move.fromX = 4;
                    move.fromY = 0;
                    move.toX = 2;
                    move.toY = 0;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, SIDE_BLACK, 0))
                        result.Add(move);
                }
                rook = board.GetPiece(7, 0);
                if (rook && rook->GetPieceType() == PIECE_ROOK && rook->GetSide() == SIDE_BLACK && !rook->m_moved &&
                    !board.GetPiece(5, 0) && !board.GetPiece(6, 0) && !IsKingInCheck(board, SIDE_BLACK, 0) &&
                    !IsSquareAttackable(board, 5, 0, SIDE_BLACK, 0, 0))
                {
                    Move move;
                    move.moveType = MOVE_CASTLE;
                    move.fromX = 4;
                    move.fromY = 0;
                    move.toX = 6;
                    move.toY = 0;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, SIDE_BLACK, 0))
                        result.Add(move);
                }
            }
        }

        if (board.GetEnPassantColumn() != -1 && piece->GetPieceType() == PIECE_PAWN)
        {
            ESide side = piece->GetSide();
            if (side == SIDE_BLACK && fromY == 4)
            {
                int dirs[2] = {1, -1};
                for (int i = 0; i < 2; ++i)
                {
                    int toX = fromX + dirs[i];
                    if (board.GetEnPassantColumn() != toX)
                        continue;
                    Move move;
                    move.moveType = MOVE_ENPASSANT;
                    move.fromX = fromX;
                    move.fromY = fromY;
                    move.toX = toX;
                    move.toY = 5;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, side, 0))
                        result.Add(move);
                }
            }
            else if (side == SIDE_WHITE && fromY == 3)
            {
                int dirs[2] = {1, -1};
                for (int i = 0; i < 2; ++i)
                {
                    int toX = fromX + dirs[i];
                    if (board.GetEnPassantColumn() != toX)
                        continue;
                    Move move;
                    move.moveType = MOVE_ENPASSANT;
                    move.fromX = fromX;
                    move.fromY = fromY;
                    move.toX = toX;
                    move.toY = 2;
                    Board copy(board);
                    copy.ApplyMove(move);
                    if (!IsKingInCheck(copy, side, 0))
                        result.Add(move);
                }
            }
        }
    }
    return result;
}

// FUNCTION: CHESS 0x0104f1d7
Move GameRules::ConvertToMove(const Board& board, int fromX, int fromY, int toX, int toY) const
{
    MoveArray moves = GetMoves(board, fromX, fromY, true);
    for (int i = 0; i < moves.GetSize(); ++i)
    {
        if (moves[i].toX == toX && moves[i].toY == toY)
            return moves[i];
    }
    Move invalid;
    invalid.moveType = DetermineMoveFailure(board, fromX, fromY, toX, toY);
    invalid.fromX = fromX;
    invalid.fromY = fromY;
    invalid.toX = -1;
    invalid.toY = -1;
    return invalid;
}

// FUNCTION: CHESS 0x0104f2de
bool GameRules::ValidateMove(const Board& board, const Move& move) const
{
    if (!move.IsValid())
        return false;
    MoveArray moves = GetMoves(board, move.fromX, move.fromY, true);
    for (int i = 0; i < moves.GetSize(); ++i)
    {
        const Move& candidate = moves[i];
        if (move.toX != candidate.toX || move.toY != candidate.toY)
            continue;
        if (candidate.moveType == MOVE_PROMOTE_QUEEN)
        {
            if (move.moveType == MOVE_PROMOTE_KNIGHT || move.moveType == MOVE_PROMOTE_BISHOP ||
                move.moveType == MOVE_PROMOTE_ROOK || move.moveType == MOVE_PROMOTE_QUEEN)
                return true;
            continue;
        }
        if (move.moveType == candidate.moveType)
            return true;
    }
    Str message;
    message.Format(L"GameRules::ValidateMove: invalid move (%d,%d) to (%d,%d)\n", move.fromX, move.fromY, move.toX,
                   move.toY);
    OutputDebugStringW(message.text);
    return false;
}

// FUNCTION: CHESS 0x0104f3f4
bool GameRules::GetMoveOrigin(const Board& board, int* originX, int* originY, int* destX, int* destY,
                              EPieceType pieceType, int knownX, int knownY, bool castleFlag, bool enPassantFlag,
                              ESide side) const
{
    if (knownX > -1 && knownY > -1)
    {
        *originX = knownX;
        *originY = knownY;
        return true;
    }
    if (castleFlag || enPassantFlag)
    {
        int row = side == SIDE_WHITE ? 7 : 0;
        *originY = row;
        *destY = row;
        if (castleFlag)
        {
            *originX = 4;
            *destX = 6;
        }
        if (enPassantFlag)
        {
            *originX = 4;
            *destX = 2;
        }
    }
    for (int y = 0; y < 8; ++y)
    {
        if (knownY >= 0 && knownY != y)
            continue;
        for (int x = 0; x < 8; ++x)
        {
            if (knownX >= 0 && knownX != x)
                continue;
            const IPiece* piece = board.GetPiece(x, y);
            if (!piece || piece->GetSide() != side || piece->GetPieceType() != pieceType)
                continue;
            MoveArray moves = GetMoves(board, x, y, true);
            for (int i = 0; i < moves.GetSize(); ++i)
            {
                if (moves[i].toX == *destX && moves[i].toY == *destY)
                {
                    *originX = x;
                    *originY = y;
                    return true;
                }
            }
        }
    }
    return false;
}
