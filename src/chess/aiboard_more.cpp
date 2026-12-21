#include "aiboard.h"
#include "book.h"
#include <string.h>

static const int kInitialPieceType[128] = {4, 2, 3, 5, 6, 3, 2, 4, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
                                           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
                                           0, 0, 0, 0, 0, 0, 0, 0, 4, 2, 3, 5, 6, 3, 2, 4, 0, 0, 0, 0, 0, 0, 0, 0};

static const int kInitialSide[128] = {
    1,  1,  1,  1,  1,  1,  1,  1,  -1, -1, -1, -1, -1, -1, -1, -1, 1,  1,  1,  1,  1,  1,  1,  1,  -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0,  0,  0,  0,  0,  0,  0,  0,
    -1, -1, -1, -1, -1, -1, -1, -1, 0,  0,  0,  0,  0,  0,  0,  0,  -1, -1, -1, -1, -1, -1, -1, -1};

static const int kBishopDirs[4] = {17, 15, -17, -15};
static const int kRookDirs[4] = {1, -1, -16, 16};
static const int kQueenDirs[8] = {17, 15, -17, -15, 1, -1, -16, 16};
static const int kKingDirs[8] = {17, 15, -17, -15, 1, -1, -16, 16};
static const int kKnightDirs[8] = {33, 31, 18, 14, -18, -14, -33, -31};
static const int kPawnDirsBlack[2] = {-17, -15};
static const int kPawnDirsWhite[2] = {17, 15};

// FUNCTION: CHESS 0x0102b5bc
bool AI::Board::InCheck(int side)
{
    int square = side ? m_kingSquare[1] : m_kingSquare[0];
    return IsKingInCheck(square, side, side == 0);
}

// FUNCTION: CHESS 0x0102b5ed
void AI::Board::SwapPiece(int square, int pieceType)
{
    int side = m_pieceSide[square];
    m_hash->FlipPiece(side, m_pieceType[square], square);
    m_pieceType[square] = pieceType;
    m_hash->FlipPiece(side, pieceType, square);
}

// FUNCTION: CHESS 0x0102b62a
void AI::Board::MovePiece(int fromSquare, int toSquare)
{
    int destSide = m_pieceSide[toSquare];
    if (destSide != -1)
        m_hash->FlipPiece(destSide, m_pieceType[toSquare], toSquare);
    m_hash->FlipPiece(m_pieceSide[fromSquare], m_pieceType[fromSquare], toSquare);
    m_pieceSide[toSquare] = m_pieceSide[fromSquare];
    int type = m_pieceType[fromSquare];
    m_pieceType[toSquare] = type;
    if (type == 6)
    {
        if (m_pieceSide[toSquare] == 0)
            m_kingSquare[0] = toSquare;
        else
            m_kingSquare[1] = toSquare;
    }
    m_hash->FlipPiece(m_pieceSide[fromSquare], m_pieceType[fromSquare], fromSquare);
    m_pieceSide[fromSquare] = -1;
    m_pieceType[fromSquare] = 0;
}

// FUNCTION: CHESS 0x0102b6d1
AI::Board::~Board()
{
    if (m_book)
        delete m_book;
    m_book = 0;
}

// FUNCTION: CHESS 0x0102b6e8
void AI::Board::ResetBoard()
{
    if (m_book)
        m_book->ResetBook();
    else
        m_book = new Book();
    m_inEndgame = false;
    m_halfmoveClock = 0;
    m_historyCount = 0;
    m_kingSquare[1] = 4;
    m_kingSquare[0] = 116;
    m_ply = 0;
    m_castleStatus = 15;
    m_side = 0;
    m_opponentSide = 1;
    m_hash->ResetHash();
    memset(&m_history[0][0], 0, sizeof(m_history));
    for (int i = 0; i < 128; ++i)
    {
        m_pieceType[i] = kInitialPieceType[i];
        int side = kInitialSide[i];
        m_pieceSide[i] = side;
        if (side != -1)
            m_hash->FlipPiece(side, m_pieceType[i], i);
    }
}

// FUNCTION: CHESS 0x0102bc9b
AI::Board::Board()
{
    m_book = 0;
    m_hash = &Hash::Singleton();
    ResetBoard();
    m_historyCount = 0;
    m_abortFlag = false;
}

// FUNCTION: CHESS 0x0102c50b
bool AI::Board::CheckForMatingMaterial()
{
    bool side1Piece = false;
    bool side0Piece = false;
    for (int i = 0; i < 128; ++i)
    {
        int type = m_pieceType[i];
        if (type == 1)
            return true;
        if (type > 1)
        {
            if (type <= 3)
            {
                int side = m_pieceSide[i];
                if (side)
                {
                    if (side == 1)
                    {
                        if (side1Piece)
                            return true;
                        side1Piece = true;
                    }
                }
                else
                {
                    if (side0Piece)
                        return true;
                    side0Piece = true;
                }
            }
            else if (type == 4 || type == 5)
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: CHESS 0x0102c56d
bool AI::Board::CheckForEndGame()
{
    int side0Count = 0;
    int side1Count = 0;
    for (int i = 0; i < 128; ++i)
    {
        if (m_pieceSide[i] == 0)
            ++side0Count;
        if (m_pieceSide[i] == 1)
            ++side1Count;
    }
    return side0Count < 7 || side1Count < 7;
}

// FUNCTION: CHESS 0x0102c6f4
bool AI::Board::DoesAttackKing(int square, int pieceType)
{
    int side = m_side;
    int kingSquare = side ? m_kingSquare[0] : m_kingSquare[1];
    const int* dirs = kKingDirs;
    int count = 8;
    bool slide = false;
    if (pieceType == 1)
    {
        dirs = side ? kPawnDirsWhite : kPawnDirsBlack;
        count = 2;
    }
    else if (pieceType == 2)
    {
        dirs = kKnightDirs;
    }
    else if (pieceType == 3)
    {
        dirs = kBishopDirs;
        slide = true;
        count = 4;
    }
    else if (pieceType == 4)
    {
        dirs = kRookDirs;
        slide = true;
        count = 4;
    }
    else if (pieceType == 5)
    {
        dirs = kQueenDirs;
        slide = true;
    }
    else if (pieceType == 6)
    {
        dirs = kKingDirs;
    }
    for (int i = 0; i < count; ++i)
    {
        int delta = dirs[i];
        int sq = square + delta;
        if (((sq) & 0x88) == 0)
        {
            int* sidePtr = &m_pieceSide[sq];
            for (;;)
            {
                if (side == *sidePtr)
                    break;
                if (*sidePtr != -1)
                {
                    if (kingSquare == sq)
                        return true;
                    break;
                }
                if (slide)
                {
                    sq += delta;
                    sidePtr += delta;
                    if ((sq & 0x88) == 0)
                        continue;
                }
                break;
            }
        }
    }
    return false;
}

// FUNCTION: CHESS 0x0102c7f0
bool AI::Board::IsUnderAttack(int square, int side, int attackerSide)
{
    for (int i = 0; i < 8; ++i)
    {
        int sq = square + kKnightDirs[i];
        if ((sq & 0x88) == 0 && m_pieceType[sq] == 2 && m_pieceSide[sq] == attackerSide)
            return true;
    }
    for (int i = 0; i < 4; ++i)
    {
        int delta = kRookDirs[i];
        int sq = square + delta;
        int count = 1;
        if ((sq & 0x88) == 0)
        {
            int* sidePtr = &m_pieceSide[sq];
            while (side != *sidePtr)
            {
                if (attackerSide == *sidePtr)
                {
                    int type = m_pieceType[sq];
                    if (type == 5 || type == 4 || (type == 6 && count == 1))
                        return true;
                    break;
                }
                sq += delta;
                sidePtr += delta;
                ++count;
                if ((sq & 0x88) != 0)
                    break;
            }
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        int delta = kBishopDirs[i];
        int sq = square + delta;
        int count = 1;
        if ((sq & 0x88) == 0)
        {
            int* sidePtr = &m_pieceSide[sq];
            while (side != *sidePtr)
            {
                if (attackerSide == *sidePtr)
                {
                    int type = m_pieceType[sq];
                    if (type == 5 || type == 3 || (type == 6 && count == 1) ||
                        (type == 1 && count == 1 &&
                         ((!attackerSide && (delta == 17 || delta == 15)) ||
                          (attackerSide == 1 && (delta == -17 || delta == -15)))))
                        return true;
                    break;
                }
                sq += delta;
                sidePtr += delta;
                ++count;
                if ((sq & 0x88) != 0)
                    break;
            }
        }
    }
    return false;
}

// FUNCTION: CHESS 0x0102cfee
bool AI::Board::IsKingInCheck(int square, int side, int attackerSide)
{
    return IsUnderAttack(square, side, attackerSide);
}
