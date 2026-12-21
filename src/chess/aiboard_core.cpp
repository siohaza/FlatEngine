#include "aiboard.h"
#include "book.h"
#include "dxut.h"
#include <string.h>

// FUNCTION: CHESS 0x0102b2dd
int AI::Board::FindValidMoveIndex(Move move)
{
    GenerateValidMoves();
    int from = move.fromX + 16 * move.fromY;
    int to = move.toX + 16 * move.toY;
    int count = m_moveCounts[0];
    for (int i = 0; i < count; ++i)
    {
        const ScoredMove& candidate = m_moveLists[0][i];
        if (move.moveType == candidate.moveType && from == candidate.from && to == candidate.to)
            return i;
    }
    return -1;
}

// FUNCTION: CHESS 0x0102b33d
void AI::Board::SetDifficulty(int difficulty)
{
    if (difficulty == -1)
        return;
    m_bookChance = 100;
    switch (difficulty)
    {
    case 0:
        m_searchLimit = 50;
        m_searchLimitEndgame = 1000;
        m_evalNoise = 83;
        m_bookChance = 15;
        break;
    case 1:
        m_searchLimit = 120;
        m_searchLimitEndgame = 2330;
        m_evalNoise = 66;
        m_bookChance = 30;
        break;
    case 2:
        m_searchLimit = 315;
        m_searchLimitEndgame = 5428;
        m_evalNoise = 51;
        m_bookChance = 45;
        break;
    case 3:
        m_searchLimit = 890;
        m_searchLimitEndgame = 12650;
        m_evalNoise = 38;
        m_bookChance = 60;
        break;
    case 4:
        m_searchLimit = 2760;
        m_searchLimitEndgame = 29500;
        m_evalNoise = 27;
        m_bookChance = 75;
        break;
    case 5:
        m_searchLimit = 9110;
        m_searchLimitEndgame = 68700;
        m_evalNoise = 18;
        m_bookChance = 90;
        break;
    case 6:
        m_searchLimit = 32110;
        m_searchLimitEndgame = 160000;
        m_evalNoise = 11;
        break;
    case 7:
        m_searchLimit = 120420;
        m_searchLimitEndgame = 373000;
        m_evalNoise = 6;
        break;
    case 8:
        m_searchLimit = 478680;
        m_searchLimitEndgame = 868600;
        m_evalNoise = 3;
        break;
    case 9:
        m_searchLimit = 2500000;
        m_searchLimitEndgame = 5000000;
        m_evalNoise = 2;
        break;
    default:
        return;
    }
}

// FUNCTION: CHESS 0x0102b55c
int AI::Board::CountRepeats(int index)
{
    int last = m_historyCount + index;
    int count = 0;
    int start = last - m_halfmoveClock + 1;
    if (start < last)
    {
        int hashLow = m_historyMoves[last].hashLow;
        int hashHigh = m_historyMoves[last].hashHigh;
        for (int i = start; i < last; ++i)
        {
            if (hashLow == m_historyMoves[i].hashLow && hashHigh == m_historyMoves[i].hashHigh)
                ++count;
        }
    }
    return count;
}

// FUNCTION: CHESS 0x0102b7b5
void AI::Board::UpdateCastleStatus(ScoredMove move)
{
    if (move.moveType == 8)
    {
        if (move.from >= move.to)
            MovePiece(move.to - 2, move.to + 1);
        else
            MovePiece(move.to + 1, move.to - 1);
        if (m_side)
            m_castleStatus &= 3;
        else
            m_castleStatus &= 0xC;
    }
    if (move.from != 0)
    {
        switch (move.from)
        {
        case 4:
            m_castleStatus &= 3;
            break;
        case 7:
            m_castleStatus &= 0xB;
            break;
        case 112:
            m_castleStatus &= 0xD;
            break;
        case 116:
            m_castleStatus &= 0xC;
            break;
        case 119:
            m_castleStatus &= 0xE;
            break;
        }
    }
    else
    {
        m_castleStatus &= 7;
    }
    if (move.to != 0)
    {
        switch (move.to)
        {
        case 7:
            m_castleStatus &= 0xB;
            break;
        case 112:
            m_castleStatus &= 0xD;
            break;
        case 119:
            m_castleStatus &= 0xE;
            break;
        }
    }
    else
    {
        m_castleStatus &= 7;
    }
}

// FUNCTION: CHESS 0x0102b887
void AI::Board::TryMove(ScoredMove move)
{
    if (move.moveType == 7)
    {
        int square;
        if (m_side)
            square = move.to - 16;
        else
            square = move.to + 16;
        MovePiece(square, move.to);
    }
    SearchMove& searched = m_searchStack[m_ply];
    searched.from = move.from;
    searched.to = move.to;
    searched.moveType = move.moveType;
    searched.score = move.score;
    searched.capturedPieceType = m_pieceType[move.to];
    searched.capturedPieceSide = m_pieceSide[move.to];
    searched.savedCastleStatus = m_castleStatus;
    searched.savedHalfmoveClock = m_halfmoveClock;
    if (m_pieceType[move.from] == 1 || m_pieceSide[move.to] != -1)
        m_halfmoveClock = 0;
    else
        ++m_halfmoveClock;
    m_enPassant[m_ply + 1] = -1;
    MovePiece(move.from, move.to);
    switch (move.moveType)
    {
    case 12:
        SwapPiece(move.to, 5);
        break;
    case 9:
        SwapPiece(move.to, 2);
        break;
    case 10:
        SwapPiece(move.to, 3);
        break;
    case 11:
        SwapPiece(move.to, 4);
        break;
    }
    UpdateCastleStatus(move);
    SwitchSides();
    HistoryMove& history = m_historyMoves[m_historyCount + m_ply];
    history.from = move.from;
    history.to = move.to;
    history.moveType = move.moveType;
    history.score = move.score;
    history.hashLow = static_cast<int>(m_hash->currentHash & 0xFFFFFFFF);
    history.hashHigh = static_cast<int>(m_hash->currentHash >> 32);
    ++m_ply;
}

// FUNCTION: CHESS 0x0102ba1d
void AI::Board::TakeBackMove()
{
    --m_ply;
    const SearchMove& searched = m_searchStack[m_ply];
    int to = searched.to;
    int from = searched.from;
    if (static_cast<unsigned int>(to) <= 0x7F && static_cast<unsigned int>(from) <= 0x7F)
    {
        MovePiece(to, from);
        m_pieceSide[to] = searched.capturedPieceSide;
        m_pieceType[to] = searched.capturedPieceType;
        m_castleStatus = searched.savedCastleStatus;
        m_halfmoveClock = searched.savedHalfmoveClock;
        if (searched.moveType == 7)
        {
            int square;
            if (m_side)
                square = to + 16;
            else
                square = to - 16;
            MovePiece(to, square);
        }
        if (searched.moveType == 8)
        {
            if (from >= to)
                MovePiece(to + 1, to - 2);
            else
                MovePiece(to - 1, to + 1);
        }
        else if (searched.moveType >= 9 && searched.moveType <= 12)
        {
            SwapPiece(searched.from, 1);
        }
        int type = m_pieceType[to];
        if (type)
            m_hash->FlipPiece(m_pieceSide[to], type, to);
        SwitchSides();
    }
}

// FUNCTION: CHESS 0x0102bb4e
void AI::Board::UndoMove()
{
    if (m_historyCount > 0)
    {
        --m_historyCount;
        const HistoryMove& history = m_historyMoves[m_historyCount];
        int to = history.to;
        int from = history.from;
        if (static_cast<unsigned int>(to) <= 0x7F && static_cast<unsigned int>(from) <= 0x7F)
        {
            MovePiece(to, from);
            m_pieceSide[to] = history.capturedPieceSide;
            m_pieceType[to] = history.capturedPieceType;
            m_castleStatus = history.savedCastleStatus;
            m_halfmoveClock = history.savedHalfmoveClock;
            m_enPassant[0] = history.savedEnPassant;
            if (history.moveType == 7)
            {
                int square;
                if (m_side)
                    square = to + 16;
                else
                    square = to - 16;
                MovePiece(to, square);
            }
            if (history.moveType == 8)
            {
                if (from >= to)
                    MovePiece(to + 1, to - 2);
                else
                    MovePiece(to - 1, to + 1);
            }
            else if (history.moveType >= 9 && history.moveType <= 12)
            {
                SwapPiece(history.from, 1);
            }
            int type = m_pieceType[to];
            if (type)
                m_hash->FlipPiece(m_pieceSide[to], type, to);
            SwitchSides();
            m_inEndgame = CheckForEndGame();
        }
    }
}

// FUNCTION: CHESS 0x0102bcc4
void AI::Board::MakeMove(ScoredMove move)
{
    if (move.moveType == 7)
    {
        int square;
        if (m_side)
            square = move.to - 16;
        else
            square = move.to + 16;
        MovePiece(square, move.to);
    }
    HistoryMove& history = m_historyMoves[m_historyCount];
    history.capturedPieceType = m_pieceType[move.to];
    history.capturedPieceSide = m_pieceSide[move.to];
    history.savedCastleStatus = m_castleStatus;
    history.savedHalfmoveClock = m_halfmoveClock;
    history.savedEnPassant = m_enPassant[m_ply];
    if (m_pieceType[move.from] == 1 && abs(move.from - move.to) == 32)
        m_enPassant[m_ply] = (move.from + move.to) >> 1;
    else
        m_enPassant[m_ply] = -1;
    if (m_pieceType[move.from] == 1 || m_pieceSide[move.to] != -1)
        m_halfmoveClock = 0;
    else
        ++m_halfmoveClock;
    MovePiece(move.from, move.to);
    switch (move.moveType)
    {
    case 12:
        SwapPiece(move.to, 5);
        break;
    case 9:
        SwapPiece(move.to, 2);
        break;
    case 10:
        SwapPiece(move.to, 3);
        break;
    case 11:
        SwapPiece(move.to, 4);
        break;
    }
    UpdateCastleStatus(move);
    SwitchSides();
    history.from = move.from;
    history.to = move.to;
    history.moveType = move.moveType;
    history.score = move.score;
    history.hashLow = static_cast<int>(m_hash->currentHash & 0xFFFFFFFF);
    history.hashHigh = static_cast<int>(m_hash->currentHash >> 32);
    ++m_historyCount;
    if (m_inEndgame)
        memset(&m_history[0][0], 0, sizeof(m_history));
    else
        DecayHistory();
    if (move.from <= 0x7F && move.to <= 0x7F)
        m_history[move.from][move.to] = 0;
    m_inEndgame = CheckForEndGame();
}

// FUNCTION: CHESS 0x0102be9f
EMoveResult AI::Board::NotifyMove(Move move)
{
    if (m_book)
        m_book->NotifyMove(move);
    int index = FindValidMoveIndex(move);
    if (index == -1)
    {
        OutputDebugStringW(L"Invalid move\n");
        return MOVE_RESULT_INVALID;
    }
    ScoredMove* candidate = &m_moveLists[0][index];
    TryMove(*candidate);
    if (InCheck(m_opponentSide))
    {
        TakeBackMove();
        return MOVE_RESULT_INVALID;
    }
    TakeBackMove();
    MakeMove(*candidate);
    m_stopSearch = false;
    ScoredMove best = FindBestMove(0, ScoredMove());
    if (!best.IsValid())
        return static_cast<EMoveResult>(!InCheck(m_side) + 1);
    if (!CheckForMatingMaterial())
        return MOVE_RESULT_INSUFFICIENT;
    if (m_halfmoveClock == 100)
        return MOVE_RESULT_FIFTY_MOVE;
    if (CountRepeats(-1) == 2)
        return MOVE_RESULT_REPETITION;
    return MOVE_RESULT_CONTINUE;
}
