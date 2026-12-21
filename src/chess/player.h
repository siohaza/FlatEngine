#pragma once

#include "board.h"
#include "gamestate.h"
#include "dxut.h"

class GameRules;
class AIThread;
class DecalMgr;
struct D3DXMATRIX;

namespace AI
{
class Board;
}

class IPlayer
{
  public:
    virtual ~IPlayer();
    virtual void SetActive(bool active) = 0;
    virtual bool HasMove() const = 0;
    virtual bool IsHumanPlayer() const = 0;
    virtual Move GetMove(const Board& board, const GameRules& rules) const = 0;
    virtual bool IsActive() const = 0;
    virtual bool OnFrameMove(const GameRules& rules, const GameState& state, Move move);
    virtual void OnFrameRender(DecalMgr& decalMgr, const GameRules& rules, const GameState& state) = 0;
    virtual bool KeyboardProc(const Board& board, unsigned int key, bool down, bool alt, bool ctrl);
    virtual bool MouseProc(const Board& board, bool left, bool right, bool middle, bool x1, bool x2, int x, int y,
                           int z, const D3DXMATRIX& world, const D3DXMATRIX& proj);
    virtual bool DoDefaultAction(const Board& board, int x, int y);
    virtual int GetSelectionX() const;
    virtual int GetSelectionY() const;
    virtual void SetSelectionIndicatorVisible(bool visible);

  protected:
    ESide m_side;
};

class LocalPlayer : public IPlayer
{
  public:
    LocalPlayer(ESide side);

    virtual bool IsHumanPlayer() const;
    virtual bool IsActive() const;
    virtual void SetActive(bool active);
    virtual bool HasMove() const;
    virtual Move GetMove(const Board& board, const GameRules& rules) const;
    virtual bool OnFrameMove(const GameRules& rules, const GameState& state, Move move);
    virtual bool KeyboardProc(const Board& board, unsigned int key, bool down, bool alt, bool ctrl);
    virtual void OnFrameRender(DecalMgr& decalMgr, const GameRules& rules, const GameState& state);
    virtual bool MouseProc(const Board& board, bool left, bool right, bool middle, bool x1, bool x2, int unused, int x,
                           int y, const D3DXMATRIX& world, const D3DXMATRIX& projection);
    virtual int GetSelectionX() const;
    virtual int GetSelectionY() const;
    virtual void SetSelectionIndicatorVisible(bool visible);
    virtual bool DoDefaultAction(const Board& board, int x, int y);
    void SetMCEButtonHotspot(int button, float x, float y, float width, float height);
    bool HandleAction(const Board& board);

  private:
    bool m_active;
    bool m_hasMove;
    int m_selectionX;
    int m_selectionY;
    int m_selectedX;
    int m_selectedY;
    int m_lastFromX;
    int m_lastFromY;
    int m_actionState;
    bool m_mouseDown;
    int m_pressSelectionX;
    int m_pressSelectionY;
    float m_hotspotX[3];
    float m_hotspotY[3];
    float m_hotspotWidth[3];
    float m_hotspotHeight[3];
    bool m_indicatorVisible;
    int m_indicatorX;
    int m_indicatorY;
    int m_highlightX;
    int m_highlightY;
    int m_checkX;
    int m_checkY;
    Move m_lastMove;
    bool m_prevIndicatorVisible;
    int m_prevIndicatorX;
    int m_prevIndicatorY;
    int m_prevHighlightX;
    int m_prevHighlightY;
    int m_prevCheckX;
    int m_prevCheckY;
    Move m_prevLastMove;
};

class AIThread : public Thread
{
  public:
    AIThread(AI::Board* board);
    virtual ~AIThread();
    virtual unsigned long ThreadProc();
    void Abort();
    Move GetMove(const Board& board, const GameRules& rules) const;

  private:
    friend class ComputerPlayer;
    AI::Board* m_board;
    bool m_hasMove;
    bool m_abort;
    int m_moveFromX;
    int m_moveFromY;
    int m_moveToX;
    int m_moveToY;
};

class ComputerPlayer : public IPlayer
{
  public:
    ComputerPlayer(ESide side, AI::Board* board);

    virtual bool IsHumanPlayer() const;
    virtual bool IsActive() const;
    virtual void SetActive(bool active);
    virtual bool HasMove() const;
    virtual bool OnFrameMove(const GameRules& rules, const GameState& state, Move move);
    virtual Move GetMove(const Board& board, const GameRules& rules) const;
    virtual void OnFrameRender(DecalMgr& decalMgr, const GameRules& rules, const GameState& state);

  private:
    bool m_active;
    AIThread* m_thread;
    AI::Board* m_board;
    int m_checkX;
    int m_checkY;
    int m_thinkFrame;
    int m_previousCheckX;
    int m_previousCheckY;
    int m_previousThinkFrame;
    int m_thinkStartTick;
};
