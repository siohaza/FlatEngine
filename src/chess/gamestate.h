#pragma once

#include "board.h"

class GameState
{
    friend class Game;

  public:
    GameState();
    ~GameState();

    void EndGame();
    bool IsActive() const;
    void ToggleTurn();
    void UndoMove();
    bool IsGameStarted() const;
    const Board& GetBoard() const;
    const Board& GetLastBoard() const;
    void SubmitMove(const Move& move);
    void BeginGame();
    ESide GetTurn() const;
    int GetBoardCount() const
    {
        return m_boards.GetSize();
    }
    bool IsInputAllowed() const
    {
        return m_inputAllowed;
    }

  private:
    bool m_active;
    bool m_humanHasMoved;
    ESide m_turn;
    bool m_inputAllowed;
    CGrowableArray<Board*> m_boards;
};
