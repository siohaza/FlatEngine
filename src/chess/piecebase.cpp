#include "board.h"

// FUNCTION: CHESS 0x0102e22a
IPiece::IPiece(ESide side) throw()
{
    m_captureTime = 0.0;
    m_side = side;
    m_moved = false;
}
