#include "player.h"
#include "aiboard.h"
#include "dialog.h"

IPlayer::~IPlayer() {}

// FUNCTION: CHESS 0x01038035
bool IPlayer::OnFrameMove(const GameRules& rules, const GameState& state, Move move)
{
    return false;
}

// FUNCTION: CHESS 0x0103803a
bool IPlayer::KeyboardProc(const Board& board, unsigned int key, bool down, bool alt, bool ctrl)
{
    return true;
}

// FUNCTION: CHESS 0x0103803f
bool IPlayer::MouseProc(const Board& board, bool left, bool right, bool middle, bool x1, bool x2, int x, int y, int z,
                        const D3DXMATRIX& world, const D3DXMATRIX& proj)
{
    return true;
}

// FUNCTION: CHESS 0x01038044
bool IPlayer::DoDefaultAction(const Board& board, int x, int y)
{
    return true;
}

// FUNCTION: CHESS 0x01038049
int IPlayer::GetSelectionX() const
{
    return -1;
}

// FUNCTION: CHESS 0x0103804d
int IPlayer::GetSelectionY() const
{
    return -2;
}

// FUNCTION: CHESS 0x01038051
void IPlayer::SetSelectionIndicatorVisible(bool visible) {}

// FUNCTION: CHESS 0x01038192
AIThread::AIThread(AI::Board* board)
{
    m_board = board;
    m_moveFromX = -1;
    m_moveFromY = -1;
    m_moveToX = -1;
    m_moveToY = -1;
    m_hasMove = false;
}

bool ComputerPlayer::IsActive() const
{
    return m_active;
}

// FUNCTION: CHESS 0x010382e9
void AIThread::Abort()
{
    m_abort = true;
    m_board->AbortFlag(true);
    m_board->StopSearch();
}

// FUNCTION: CHESS 0x0103832b
ComputerPlayer::ComputerPlayer(ESide side, AI::Board* board)
{
    m_thread = 0;
    m_side = side;
    m_board = board;
    m_active = false;
    m_checkX = -1;
    m_checkY = -1;
    m_thinkFrame = -1;
    m_previousCheckX = -1;
    m_previousCheckY = -1;
    m_previousThinkFrame = -1;
    m_thinkStartTick = -1;
}

AIThread::~AIThread() {}

// FUNCTION: CHESS 0x01038368
bool LocalPlayer::IsActive() const
{
    return m_active;
}

// FUNCTION: CHESS 0x01038428
bool ComputerPlayer::HasMove() const
{
    if (m_thread)
        return m_thread->m_hasMove;
    return false;
}

// FUNCTION: CHESS 0x0104f7ce
void LocalPlayer::SetActive(bool active)
{
    if (m_active != active)
    {
        m_active = active;
        if (active)
        {
            m_actionState = 1;
            m_hasMove = false;
            m_selectedX = -1;
            m_selectedY = -1;
            m_lastFromX = -1;
            m_lastFromY = -1;
        }
        else
        {
            m_actionState = 0;
        }
    }
}

// FUNCTION: CHESS 0x0104f806
bool LocalPlayer::HasMove() const
{
    return m_hasMove;
}

// FUNCTION: CHESS 0x0104fb2e
bool LocalPlayer::HandleAction(const Board& board)
{
    if (m_selectionY == -2)
    {
        m_selectedX = -1;
        m_selectedY = -1;
        m_lastFromX = -1;
        m_lastFromY = -1;
        m_actionState = 1;
        return true;
    }
    if (m_selectionY == -1)
    {
        int selection = m_selectionX;
        int menuSelection;
        if (!selection)
        {
            PostMessageW(DXUTGetHWND(), 0x111, IsRTL() ? 32780 : 32771, 0);
            return true;
        }
        menuSelection = selection - 1;
        if (!menuSelection)
        {
            PostMessageW(DXUTGetHWND(), 0x111, 32772, 0);
            return true;
        }
        if (menuSelection == 1)
        {
            PostMessageW(DXUTGetHWND(), 0x111, IsRTL() ? 32771 : 32780, 0);
            return true;
        }
    }
    else if (m_actionState == 1)
    {
        const IPiece* piece = board.GetPiece(m_selectionX, m_selectionY);
        if (piece)
        {
            if (piece->GetSide() != m_side)
                return false;
            m_selectedX = m_selectionX;
            m_selectedY = m_selectionY;
            m_actionState = 2;
        }
    }
    else if (m_actionState == 2)
    {
        const IPiece* piece = board.GetPiece(m_selectionX, m_selectionY);
        if (piece && piece->GetSide() == m_side)
        {
            if (m_selectedX == m_selectionX && m_selectedY == m_selectionY)
            {
                m_actionState = 1;
            }
            else
            {
                m_selectedX = m_selectionX;
                m_selectedY = m_selectionY;
            }
        }
        else
        {
            m_lastFromX = m_selectionX;
            m_lastFromY = m_selectionY;
            m_actionState = 0;
            m_hasMove = true;
        }
    }
    return true;
}

// FUNCTION: CHESS 0x0104fe09
bool LocalPlayer::DoDefaultAction(const Board& board, int x, int y)
{
    m_selectionX = x;
    m_selectionY = y;
    return HandleAction(board);
}

// FUNCTION: CHESS 0x0104fe26
void LocalPlayer::SetMCEButtonHotspot(int button, float x, float y, float width, float height)
{
    if (static_cast<unsigned int>(button) <= 2)
    {
        m_hotspotX[button] = x;
        m_hotspotY[button] = y;
        m_hotspotWidth[button] = width;
        m_hotspotHeight[button] = height;
    }
}

// FUNCTION: CHESS 0x0104fe53
LocalPlayer::LocalPlayer(ESide side)
{
    m_side = side;
    m_active = false;
    m_hasMove = false;
    m_selectionX = 4;
    m_selectionY = 4;
    m_selectedX = -1;
    m_selectedY = -1;
    m_lastFromX = -1;
    m_lastFromY = -1;
    m_actionState = 0;
    m_mouseDown = false;
    m_pressSelectionX = -1;
    m_pressSelectionY = -1;
    m_indicatorVisible = true;
    m_indicatorX = -1;
    m_indicatorY = -1;
    m_highlightX = -1;
    m_highlightY = -1;
    m_checkX = -1;
    m_checkY = -1;
    m_lastMove = Move();
    m_prevIndicatorVisible = true;
    m_prevIndicatorX = -1;
    m_prevIndicatorY = -1;
    m_prevHighlightX = -1;
    m_prevHighlightY = -1;
    m_prevCheckX = -1;
    m_prevCheckY = -1;
    m_prevLastMove = Move();
}

// FUNCTION: CHESS 0x0104ff01
int LocalPlayer::GetSelectionX() const
{
    return m_selectionX;
}

// FUNCTION: CHESS 0x0104ff05
int LocalPlayer::GetSelectionY() const
{
    return m_selectionY;
}

// FUNCTION: CHESS 0x0104ff09
void LocalPlayer::SetSelectionIndicatorVisible(bool visible)
{
    m_indicatorVisible = visible;
}
