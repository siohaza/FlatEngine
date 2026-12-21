#include "ai.h"
#include "aiboard.h"

// FUNCTION: CHESS 0x0102b288
AI::Hash& __stdcall AI::Hash::Singleton()
{
    static Hash s_Singleton;
    return s_Singleton;
}

// FUNCTION: CHESS 0x0102b51d
void AI::Board::AbortFlag(bool abort)
{
    m_abortFlag = abort;
}

// FUNCTION: CHESS 0x0102b52f
void AI::Board::DecayHistory()
{
    for (int i = 0; i < 128; ++i)
    {
        for (int j = 0; j < 128; ++j)
            m_history[i][j] >>= 3;
    }
}

// FUNCTION: CHESS 0x0102b54d
void AI::Board::ClearMoveList()
{
    m_moveCounts[m_ply] = 0;
}

// FUNCTION: CHESS 0x0102b5e5
void AI::Board::StopSearch()
{
    m_stopSearch = true;
}

// FUNCTION: CHESS 0x0102b6b3
void AI::Board::SwitchSides()
{
    m_side = m_side == 0;
    m_opponentSide = m_opponentSide == 0;
    m_hash->FlipTurn();
}
