#include "aiboard.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0102d226
int AI::Board::Quies(int depth, int alpha, int beta, int qdepth)
{
    int eval = EvaluatePosition();
    int score = eval;
    int bestScore = eval;
    bool inCheck = InCheck(m_side);
    if (!inCheck || qdepth >= m_searchDepth || m_evalNoise > 30)
    {
        if (eval >= beta)
            return beta;
        if (eval > alpha)
            alpha = eval;
    }
    if (!m_abortFlag && !m_stopSearch)
    {
        CDXUTTimer* timer = DXUTGetGlobalTimer();
        bool timeout = timer->GetAbsoluteTime() - m_searchStartTime > 70.0;
        m_stopSearch = (m_nodes >= m_nodeLimit) || timeout;
    }
    if (m_abortFlag || m_stopSearch || m_ply >= 59)
    {
        if (m_evalNoise > 30)
            return eval;
        return alpha;
    }
    if (m_evalNoise > 30 && depth < -1)
        return bestScore;
    ++m_nodes;
    if (inCheck && qdepth < m_searchDepth)
    {
        ++qdepth;
        GenerateValidMoves();
    }
    else
    {
        GenerateExcitingMoves();
    }
    int moveCount = m_moveCounts[m_ply];
    if (moveCount > 0)
    {
        int bestFrom = m_moveLists[m_ply][0].from;
        int bestTo = m_moveLists[m_ply][0].to;
        bool foundBetter = false;
        for (int i = 0; i < moveCount; ++i)
        {
            ScoredMove move = GetMove();
            TryMove(move);
            if (InCheck(m_opponentSide))
            {
                TakeBackMove();
            }
            else
            {
                int value = -Quies(depth - 1, -beta, -alpha, qdepth);
                bestScore = value;
                TakeBackMove();
                if (value >= beta)
                {
                    m_history[move.from][move.to] += 16;
                    return beta;
                }
                if (value <= alpha)
                {
                    m_history[move.from][move.to] -= 8;
                }
                else
                {
                    bestFrom = move.from;
                    bestTo = move.to;
                    alpha = bestScore;
                    foundBetter = true;
                }
            }
        }
        if (bestScore == -30000)
        {
            if (InCheck(m_side))
                return 30 * (m_ply - 1000);
            return 0;
        }
        if (foundBetter)
            m_history[bestFrom][bestTo] += 16;
        return alpha;
    }
    if (inCheck)
        return -30000;
    return EvaluatePosition();
}

// FUNCTION: CHESS 0x0102d4a1
int AI::Board::AlphaBeta(int depth, int alpha, int beta)
{
    if (m_abortFlag || m_stopSearch)
        return alpha;
    ++m_nodes;
    if (m_halfmoveClock != 100 && CountRepeats(m_ply) != 2)
    {
        int score = -30000;
        if (depth == 0)
            return Quies(0, alpha, beta, 0);
        int bestFrom = 0;
        int bestTo = 0;
        bool foundBetter = false;
        GenerateValidMoves();
        int moveCount = m_moveCounts[m_ply];
        int index = 0;
        if (moveCount > 0)
        {
            do
            {
                ScoredMove move = GetMove();
                TryMove(move);
                if (InCheck(m_opponentSide))
                {
                    TakeBackMove();
                }
                else
                {
                    int value = -AlphaBeta(depth - 1, -beta, -alpha);
                    score = value;
                    TakeBackMove();
                    if (value >= beta)
                    {
                        m_history[move.from][move.to] += 16;
                        return beta;
                    }
                    if (value <= alpha)
                    {
                        m_history[move.from][move.to] -= 8;
                    }
                    else
                    {
                        bestFrom = move.from;
                        bestTo = move.to;
                        foundBetter = true;
                        alpha = score;
                    }
                }
                ++index;
            } while (index < moveCount);
            if (score != -30000)
            {
                if (foundBetter)
                    m_history[bestFrom][bestTo] += 16;
                return alpha;
            }
        }
        if (InCheck(m_side))
            return 30 * (m_ply - 1000);
    }
    return 0;
}
