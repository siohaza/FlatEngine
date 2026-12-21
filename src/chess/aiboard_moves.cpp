#include "aiboard.h"
#include "aiboard_tables.h"

// FUNCTION: CHESS 0x0102c955
void AI::Board::PushMove(ScoredMove move)
{
    if (m_moveCounts[m_ply] == 139)
        return;
    int score = m_history[move.from][move.to];
    if (m_evalNoise > 30)
        score += kCaptureValue[m_pieceType[move.from]] + kCaptureValue[m_pieceType[move.to]];
    ScoredMove entry = move;
    entry.score = score;
    m_moveLists[m_ply][m_moveCounts[m_ply]] = entry;
    ++m_moveCounts[m_ply];
    int index = m_moveCounts[m_ply] - 1;
    while (index > 0)
    {
        int parent = (index + 1) / 2 - 1;
        if (m_moveLists[m_ply][index].score <= m_moveLists[m_ply][parent].score)
            break;
        ScoredMove temp = m_moveLists[m_ply][index];
        m_moveLists[m_ply][index] = m_moveLists[m_ply][parent];
        m_moveLists[m_ply][parent] = temp;
        index = parent;
    }
}

// FUNCTION: CHESS 0x0102ca8e
ScoredMove AI::Board::GetMove()
{
    ScoredMove result = m_moveLists[m_ply][0];
    --m_moveCounts[m_ply];
    int count = m_moveCounts[m_ply];
    if (count > 0)
    {
        m_moveLists[m_ply][0] = m_moveLists[m_ply][count];
        int index = 0;
        for (;;)
        {
            int child = 2 * index + 1;
            int right = 2 * index + 2;
            if (child >= count)
                break;
            if (right < count && m_moveLists[m_ply][child].score < m_moveLists[m_ply][right].score)
                child = 2 * index + 2;
            if (m_moveLists[m_ply][index].score >= m_moveLists[m_ply][child].score)
                break;
            ScoredMove temp = m_moveLists[m_ply][index];
            m_moveLists[m_ply][index] = m_moveLists[m_ply][child];
            m_moveLists[m_ply][child] = temp;
            index = child;
        }
    }
    return result;
}

// FUNCTION: CHESS 0x0102cbfb
void AI::Board::GeneratePawnCaps(int square, const int* moves)
{
    for (int i = 0; i < 2; ++i)
    {
        int next = square + moves[i];
        if ((next & 0x88) == 0 && static_cast<unsigned int>(next) <= 0x7F)
        {
            int enPassant = m_enPassant[m_ply];
            if (enPassant == next || m_opponentSide == m_pieceSide[next])
            {
                int dest = square + moves[i];
                int moveType = 6;
                if (next / 16 == 0 || next / 16 == 7)
                {
                    {
                        ScoredMove pushed;
                        pushed.from = square;
                        pushed.to = next;
                        pushed.moveType = 12;
                        pushed.score = 0;
                        PushMove(pushed);
                    }
                    {
                        ScoredMove pushed;
                        pushed.from = square;
                        pushed.to = dest;
                        pushed.moveType = 11;
                        pushed.score = 0;
                        PushMove(pushed);
                    }
                    {
                        ScoredMove pushed;
                        pushed.from = square;
                        pushed.to = dest;
                        pushed.moveType = 10;
                        pushed.score = 0;
                        PushMove(pushed);
                    }
                    moveType = 9;
                }
                else if (enPassant == next)
                {
                    moveType = 7;
                }
                {
                    ScoredMove pushed;
                    pushed.from = square;
                    pushed.to = dest;
                    pushed.moveType = moveType;
                    pushed.score = 0;
                    PushMove(pushed);
                }
            }
        }
    }
}

// FUNCTION: CHESS 0x0102ccf3
void AI::Board::GeneratePawnMoves(int square, const int* moves, bool attacksOnly)
{
    for (int i = 0; i < 2; ++i)
    {
        if (i == 1)
        {
            if (!(((square / 16 == 1) && m_side == 1) || ((square / 16 == 6) && m_side == 0)))
                break;
            if (m_pieceSide[square + moves[0]] != -1)
                break;
        }
        int next = square + moves[i];
        if ((next & 0x88) != 0 || m_pieceSide[next] != -1)
            continue;
        int dest = square + moves[i];
        if (next / 16 != 0 && next / 16 != 7)
        {
            if (attacksOnly && !DoesAttackKing(next, m_pieceType[square]))
                continue;
            {
                ScoredMove pushed;
                pushed.from = square;
                pushed.to = dest;
                pushed.moveType = 6;
                pushed.score = 0;
                PushMove(pushed);
            }
            continue;
        }
        {
            ScoredMove pushed;
            pushed.from = square;
            pushed.to = next;
            pushed.moveType = 12;
            pushed.score = 0;
            PushMove(pushed);
        }
        if (!attacksOnly)
        {
            {
                ScoredMove pushed;
                pushed.from = square;
                pushed.to = dest;
                pushed.moveType = 11;
                pushed.score = 0;
                PushMove(pushed);
            }
            {
                ScoredMove pushed;
                pushed.from = square;
                pushed.to = dest;
                pushed.moveType = 10;
                pushed.score = 0;
                PushMove(pushed);
            }
            {
                ScoredMove pushed;
                pushed.from = square;
                pushed.to = dest;
                pushed.moveType = 9;
                pushed.score = 0;
                PushMove(pushed);
            }
        }
    }
}

// FUNCTION: CHESS 0x0102ce27
void AI::Board::GenerateSingleMoves(int square, const int* moves, bool attacksOnly)
{
    for (int i = 0; i < 8; ++i)
    {
        int next = square + moves[i];
        if ((next & 0x88) == 0)
        {
            int side = m_pieceSide[next];
            if (m_side != side)
            {
                int dest = square + moves[i];
                if (!attacksOnly || m_opponentSide == side || DoesAttackKing(next, m_pieceType[square]))
                {
                    ScoredMove pushed;
                    pushed.from = square;
                    pushed.to = dest;
                    pushed.moveType = 6;
                    pushed.score = 0;
                    PushMove(pushed);
                }
            }
        }
    }
}

// FUNCTION: CHESS 0x0102cea5
void AI::Board::GenerateSweepMoves(int square, int dirCount, const int* dirs, bool attacksOnly)
{
    for (int d = 0; d < dirCount; ++d)
    {
        int next = square + dirs[d];
        if ((next & 0x88) != 0)
            continue;
        for (;;)
        {
            int side = m_pieceSide[next];
            if (side == m_side)
                break;
            if (side == m_opponentSide)
            {
                {
                    ScoredMove pushed;
                    pushed.from = square;
                    pushed.to = next;
                    pushed.moveType = 6;
                    pushed.score = 0;
                    PushMove(pushed);
                }
                break;
            }
            if (attacksOnly)
            {
                if (DoesAttackKing(next, m_pieceType[square]))
                {
                    ScoredMove pushed;
                    pushed.from = square;
                    pushed.to = next;
                    pushed.moveType = 6;
                    pushed.score = 0;
                    PushMove(pushed);
                }
            }
            else
            {
                {
                    ScoredMove pushed;
                    pushed.from = square;
                    pushed.to = next;
                    pushed.moveType = 6;
                    pushed.score = 0;
                    PushMove(pushed);
                }
            }
            next += dirs[d];
            if ((next & 0x88) != 0)
                break;
        }
    }
}

// FUNCTION: CHESS 0x0102cf5c
void AI::Board::GenerateCastleMoves(int square, int side)
{
    if (m_pieceSide[square + side] == -1 && m_pieceSide[square + 2 * side] == -1 &&
        (side != -1 || m_pieceSide[square + 3 * side] == -1) && !IsUnderAttack(square, m_side, m_opponentSide) &&
        !IsUnderAttack(square + side, m_side, m_opponentSide))
    {
        {
            ScoredMove pushed;
            pushed.from = square;
            pushed.to = square + 2 * side;
            pushed.moveType = 8;
            pushed.score = 0;
            PushMove(pushed);
        }
    }
}

// FUNCTION: CHESS 0x0102cff9
void AI::Board::GenerateValidMoves()
{
    ClearMoveList();
    for (int square = 0; square < 128; ++square)
    {
        if (m_abortFlag)
            return;
        if (m_pieceSide[square] != m_side)
            continue;
        switch (m_pieceType[square])
        {
        case 1:
            if (m_side == 0)
                GeneratePawnCaps(square, kPawnCapsSide0);
            else
                GeneratePawnCaps(square, kPawnCapsSide1);
            if (m_side == 0)
                GeneratePawnMoves(square, kPawnMovesSide0, false);
            else
                GeneratePawnMoves(square, kPawnMovesSide1, false);
            break;
        case 2:
            GenerateSingleMoves(square, kKnightDirections, false);
            break;
        case 3:
            GenerateSweepMoves(square, 4, kBishopDirections, false);
            break;
        case 4:
            GenerateSweepMoves(square, 4, kRookDirections, false);
            break;
        case 5:
            GenerateSweepMoves(square, 8, kQueenDirections, false);
            break;
        case 6:
            GenerateSingleMoves(square, kKingDirections, false);
            if ((m_side == 0 && (m_castleStatus & 1)) || (m_side == 1 && (m_castleStatus & 4)))
                GenerateCastleMoves(square, 1);
            if ((m_side == 0 && (m_castleStatus & 2)) || (m_side == 1 && (m_castleStatus & 8)))
                GenerateCastleMoves(square, -1);
            break;
        }
    }
}

// FUNCTION: CHESS 0x0102d12d
void AI::Board::GenerateExcitingMoves()
{
    ClearMoveList();
    for (int square = 0; square < 128; ++square)
    {
        if (m_abortFlag)
            return;
        if (m_pieceSide[square] != m_side)
            continue;
        switch (m_pieceType[square])
        {
        case 1:
            if (m_side == 0)
            {
                GeneratePawnMoves(square, kPawnMovesSide0, true);
                GeneratePawnCaps(square, kPawnCapsSide0);
            }
            else
            {
                GeneratePawnMoves(square, kPawnMovesSide1, true);
                GeneratePawnCaps(square, kPawnCapsSide1);
            }
            break;
        case 2:
            GenerateSingleMoves(square, kKnightDirections, true);
            break;
        case 3:
            GenerateSweepMoves(square, 4, kBishopDirections, true);
            break;
        case 4:
            GenerateSweepMoves(square, 4, kRookDirections, true);
            break;
        case 5:
            GenerateSweepMoves(square, 8, kQueenDirections, true);
            break;
        case 6:
            GenerateSingleMoves(square, kKingDirections, true);
            break;
        }
    }
}
