#include <windows.h>
#include "gamestate.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0104f56e
void GameState::EndGame()
{
    m_active = false;
}

// FUNCTION: CHESS 0x0104f572
bool GameState::IsActive() const
{
    return m_active;
}

// FUNCTION: CHESS 0x0104f575
void GameState::ToggleTurn()
{
    if (m_turn == SIDE_WHITE)
        m_turn = SIDE_BLACK;
    else if (m_turn == SIDE_BLACK)
        m_turn = SIDE_WHITE;
}

// FUNCTION: CHESS 0x0104f5d2
void GameState::UndoMove()
{
    if (m_boards.GetSize() > 1)
    {
        int index = m_boards.GetSize() - 1;
        Board* board = m_boards.GetAt(index);
        m_boards.Remove(index);
        if (board)
            delete board;
        ToggleTurn();
    }
    m_active = true;
    EnableMenuItem(GetMenu(DXUTGetHWND()), 0x800B, 0);
}

// FUNCTION: CHESS 0x0104f623
bool GameState::IsGameStarted() const
{
    return m_boards.GetSize() > 1;
}

// FUNCTION: CHESS 0x0104f62d
const Board& GameState::GetBoard() const
{
    return *m_boards.GetAt(m_boards.GetSize() - 1);
}

// FUNCTION: CHESS 0x0104f638
const Board& GameState::GetLastBoard() const
{
    int size = m_boards.GetSize();
    if (size > 1)
        return *m_boards.GetAt(size - 2);
    return *m_boards.GetAt(size - 1);
}

// FUNCTION: CHESS 0x0104f64d
void GameState::SubmitMove(const Move& move)
{
    Board* board = new Board(GetBoard());
    board->ApplyMove(move);
    m_boards.Add(board);
    ToggleTurn();
}

// FUNCTION: CHESS 0x0104f6af
void GameState::BeginGame()
{
    m_active = true;
    m_humanHasMoved = false;
    for (int i = 0; i < m_boards.GetSize(); ++i)
    {
        delete m_boards.GetAt(i);
        m_boards.GetAt(i) = 0;
    }
    m_boards.SetSize(0);
    Board* board = new Board();
    m_boards.Add(board);
    m_turn = SIDE_WHITE;
}

// FUNCTION: CHESS 0x0104f72b
GameState::GameState() : m_active(false), m_turn(SIDE_WHITE), m_inputAllowed(true), m_boards() {}

// FUNCTION: CHESS 0x0104f742
GameState::~GameState()
{
    for (int i = 0; i < m_boards.GetSize(); ++i)
    {
        Board* board = m_boards.GetAt(i);
        if (board)
            delete board;
        m_boards.GetAt(i) = 0;
    }
    m_boards.SetSize(0);
}

// FUNCTION: CHESS 0x01051731
ESide GameState::GetTurn() const
{
    return m_turn;
}
