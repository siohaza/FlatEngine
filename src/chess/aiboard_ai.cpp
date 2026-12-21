#include "aiboard.h"
#include "book.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0102d63f
ScoredMove AI::Board::FindBestMove(int depth, ScoredMove move)
{
    int lastScore = 0;
    int bestFrom = move.from;
    int bestTo = move.to;
    int bestType = move.moveType;
    int bestScore = move.score;
    int alpha = -30000;
    GenerateValidMoves();
    int moveCount = m_moveCounts[m_ply];
    if (moveCount <= 0)
    {
        OutputDebugStringW(L"Checkmate incoming!\n");
        m_stopSearch = true;
    }
    else
    {
        int index = 0;
        do
        {
            if (m_abortFlag || (depth > 1 && m_stopSearch))
                return move;
            ScoredMove candidate = GetMove();
            TryMove(candidate);
            int halfmove = m_halfmoveClock;
            if (InCheck(m_opponentSide))
            {
                TakeBackMove();
            }
            else
            {
                int value;
                if (depth <= 0)
                    value = lastScore;
                else
                    value = -AlphaBeta(depth - 1, -30000, -alpha);
                if (CountRepeats(0))
                {
                    m_history[candidate.from][candidate.to] -= 1000;
                    value -= 95;
                }
                int scored = value - halfmove;
                lastScore = scored;
                TakeBackMove();
                if (alpha == -30000 || alpha < scored)
                {
                    alpha = scored;
                    bestFrom = candidate.from;
                    bestTo = candidate.to;
                    bestType = candidate.moveType;
                    bestScore = candidate.score;
                }
            }
            ++index;
        } while (index < moveCount);
        if (alpha < -20000 || alpha > 20000)
        {
            OutputDebugStringW(L"Checkmate incoming!\n");
            m_stopSearch = true;
        }
    }
    ScoredMove result;
    result.from = bestFrom;
    result.to = bestTo;
    result.moveType = bestType;
    result.score = bestScore;
    return result;
}

// FUNCTION: CHESS 0x0102d799
bool AI::Board::GenerateAIMove(Move* move)
{
    OutputDebugStringW(L"trying to generate a computer move\n");
    bool bookMoveFound = false;
    if (m_book)
    {
        *move = m_book->GetNextMove();
        if (m_historyCount > 4 && DXUTGetRandom() % 100 >= m_bookChance)
            m_book->m_enabled = false;
        if (move->IsValid())
        {
            int index = FindValidMoveIndex(*move);
            if (index >= 0)
            {
                TryMove(m_moveLists[0][index]);
                if (!InCheck(m_opponentSide))
                    bookMoveFound = true;
                TakeBackMove();
                OutputDebugStringW(L"Using a book move\n");
            }
        }
        else
        {
            m_book->m_enabled = false;
        }
    }
    m_nodes = 0;
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    m_searchStartTime = timer->GetAbsoluteTime();
    m_stopSearch = false;
    int randomValue = DXUTGetRandom();
    int randomPart = randomValue % 500;
    double factor = static_cast<double>(randomPart) * 0.001f + 0.75;
    int limitBase;
    if (m_inEndgame)
        limitBase = m_searchLimitEndgame;
    else
        limitBase = m_searchLimit;
    m_nodeLimit = static_cast<int>(static_cast<double>(limitBase) * factor);
    int bestFrom = 0;
    int bestTo = 0;
    int bestType = 0;
    int bestScore = 0;
    for (int i = 1; i < 60; ++i)
    {
        m_searchDepth = i;
        ScoredMove previous;
        previous.from = bestFrom;
        previous.to = bestTo;
        previous.moveType = bestType;
        previous.score = bestScore;
        ScoredMove best = FindBestMove(i, previous);
        bestFrom = best.from;
        bestTo = best.to;
        bestType = best.moveType;
        bestScore = best.score;
        if (!best.IsValid())
            return false;
        if (m_abortFlag)
            break;
        if (m_stopSearch)
            break;
        m_history[bestFrom][bestTo] += 64;
    }
    m_ply = 0;
    if (!bookMoveFound)
    {
        move->fromX = bestFrom % 16;
        move->fromY = bestFrom / 16;
        move->toX = bestTo % 16;
        move->toY = bestTo / 16;
        move->moveType = bestType;
    }
    return true;
}
