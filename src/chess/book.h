#pragma once

#include "move.h"
#include "str.h"
#include "dxut_shared.h"

namespace AI
{
class Board;
}

class Book
{
  public:
    Book();
    ~Book();
    void ResetBook();
    void NotifyMove(Move move);
    Move GetNextMove();

  private:
    friend class AI::Board;
    Move GetMoveFromText(const wchar_t* text);
    bool FindNextMove(Str* moveText);

    Str* m_moveText;
    FileMgrBuffer m_buffer;
    const unsigned char* m_data;
    unsigned int m_dataSize;
    bool m_enabled;
};
