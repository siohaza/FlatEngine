#include "board.h"
#include "dxut.h"
#include <string.h>

// FUNCTION: CHESS 0x0102e24a
bool IPiece::CanJump() const
{
    return false;
}

// FUNCTION: CHESS 0x0102e24d
void IPiece::Capture()
{
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    m_captureTime = timer->GetAbsoluteTime();
}

// FUNCTION: CHESS 0x0102e263
Pawn::Pawn(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e280
IPiece* Pawn::Clone() const
{
    Pawn* result = new Pawn(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e2ab
int Pawn::GetPassiveMoves(const int** moves) const
{
    if (m_moved)
    {
        *moves = sPassiveMoves;
        return sPassiveMovesCount;
    }
    *moves = sPassiveMovesInitial;
    return sPassiveMovesInitialCount;
}

// FUNCTION: CHESS 0x0102e2d5
int Pawn::GetCaptureMoves(const int** moves) const
{
    *moves = sCaptureMoves;
    return sCaptureMovesCount;
}

// FUNCTION: CHESS 0x0102e2ec
float Pawn::GetShadowRadius() const
{
    return 2.15f;
}

EPieceType Pawn::GetPieceType() const
{
    return PIECE_PAWN;
}

// FUNCTION: CHESS 0x0102e2f3
Knight::Knight(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e310
IPiece* Knight::Clone() const
{
    Knight* result = new Knight(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e33b
int Knight::GetPassiveMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

int Knight::GetCaptureMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

// FUNCTION: CHESS 0x0102e352
bool Knight::CanJump() const
{
    return true;
}

// FUNCTION: CHESS 0x0102e355
EPieceType Knight::GetPieceType() const
{
    return PIECE_KNIGHT;
}

// FUNCTION: CHESS 0x0102e359
Bishop::Bishop(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e376
IPiece* Bishop::Clone() const
{
    Bishop* result = new Bishop(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e3a1
int Bishop::GetPassiveMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

int Bishop::GetCaptureMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

// FUNCTION: CHESS 0x0102e3b8
EPieceType Bishop::GetPieceType() const
{
    return PIECE_BISHOP;
}

// FUNCTION: CHESS 0x0102e3bc
float Knight::GetShadowRadius() const
{
    return 2.5f;
}

float Bishop::GetShadowRadius() const
{
    return 2.5f;
}

float Rook::GetShadowRadius() const
{
    return 2.5f;
}

// FUNCTION: CHESS 0x0102e3c3
Rook::Rook(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e3e0
IPiece* Rook::Clone() const
{
    Rook* result = new Rook(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e40b
int Rook::GetPassiveMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

int Rook::GetCaptureMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

// FUNCTION: CHESS 0x0102e422
EPieceType Rook::GetPieceType() const
{
    return PIECE_ROOK;
}

// FUNCTION: CHESS 0x0102e426
Queen::Queen(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e443
IPiece* Queen::Clone() const
{
    Queen* result = new Queen(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e46e
int Queen::GetPassiveMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

int Queen::GetCaptureMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

// FUNCTION: CHESS 0x0102e485
EPieceType Queen::GetPieceType() const
{
    return PIECE_QUEEN;
}

// FUNCTION: CHESS 0x0102e489
float Queen::GetShadowRadius() const
{
    return 2.65f;
}

// FUNCTION: CHESS 0x0102e490
King::King(ESide side) : IPiece(side) {}

// FUNCTION: CHESS 0x0102e4ad
IPiece* King::Clone() const
{
    King* result = new King(m_side);
    if (m_moved)
        result->m_moved = true;
    return result;
}

// FUNCTION: CHESS 0x0102e4d8
int King::GetPassiveMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

int King::GetCaptureMoves(const int** moves) const
{
    *moves = sPassiveMoves;
    return sPassiveMovesCount;
}

// FUNCTION: CHESS 0x0102e4ef
EPieceType King::GetPieceType() const
{
    return PIECE_KING;
}

// FUNCTION: CHESS 0x0102e4f3
float King::GetShadowRadius() const
{
    return 2.75f;
}

// FUNCTION: CHESS 0x0102e4fa
Board::Board()
{
    m_enPassantColumn = -1;
    m_capturedCount = 0;
    for (int i = 0; i < 64; ++i)
        m_pieces[i] = 0;
    for (int i = 0; i < 32; ++i)
        m_captured[i] = 0;

    m_pieces[0] = new Rook(SIDE_BLACK);
    m_pieces[1] = new Knight(SIDE_BLACK);
    m_pieces[2] = new Bishop(SIDE_BLACK);
    m_pieces[3] = new Queen(SIDE_BLACK);
    m_pieces[4] = new King(SIDE_BLACK);
    m_pieces[5] = new Bishop(SIDE_BLACK);
    m_pieces[6] = new Knight(SIDE_BLACK);
    m_pieces[7] = new Rook(SIDE_BLACK);
    m_pieces[8] = new Pawn(SIDE_BLACK);
    m_pieces[9] = new Pawn(SIDE_BLACK);
    m_pieces[10] = new Pawn(SIDE_BLACK);
    m_pieces[11] = new Pawn(SIDE_BLACK);
    m_pieces[12] = new Pawn(SIDE_BLACK);
    m_pieces[13] = new Pawn(SIDE_BLACK);
    m_pieces[14] = new Pawn(SIDE_BLACK);
    m_pieces[15] = new Pawn(SIDE_BLACK);
    m_pieces[48] = new Pawn(SIDE_WHITE);
    m_pieces[49] = new Pawn(SIDE_WHITE);
    m_pieces[50] = new Pawn(SIDE_WHITE);
    m_pieces[51] = new Pawn(SIDE_WHITE);
    m_pieces[52] = new Pawn(SIDE_WHITE);
    m_pieces[53] = new Pawn(SIDE_WHITE);
    m_pieces[54] = new Pawn(SIDE_WHITE);
    m_pieces[55] = new Pawn(SIDE_WHITE);
    m_pieces[56] = new Rook(SIDE_WHITE);
    m_pieces[57] = new Knight(SIDE_WHITE);
    m_pieces[58] = new Bishop(SIDE_WHITE);
    m_pieces[59] = new Queen(SIDE_WHITE);
    m_pieces[60] = new King(SIDE_WHITE);
    m_pieces[61] = new Bishop(SIDE_WHITE);
    m_pieces[62] = new Knight(SIDE_WHITE);
    m_pieces[63] = new Rook(SIDE_WHITE);
}

// FUNCTION: CHESS 0x0102e8ac
Board::Board(const Board& other)
{
    m_capturedCount = other.m_capturedCount;
    m_enPassantColumn = other.m_enPassantColumn;
    for (int i = 0; i < 64; ++i)
    {
        if (!other.m_pieces[i])
            m_pieces[i] = 0;
        else
            m_pieces[i] = other.m_pieces[i]->Clone();
    }
    for (int i = 0; i < 32; ++i)
    {
        if (!other.m_captured[i])
            m_captured[i] = 0;
        else
            m_captured[i] = other.m_captured[i]->Clone();
    }
}

// FUNCTION: CHESS 0x0102e929
Board::~Board()
{
    for (int i = 0; i < 64; ++i)
    {
        delete m_pieces[i];
        m_pieces[i] = 0;
    }
    for (int i = 0; i < 32; ++i)
    {
        delete m_captured[i];
        m_captured[i] = 0;
    }
}

// FUNCTION: CHESS 0x0102e961
void Board::MovePiece(int fromX, int fromY, int toX, int toY)
{
    m_pieces[toY * 8 + toX] = m_pieces[fromY * 8 + fromX];
    m_pieces[fromY * 8 + fromX] = 0;
    m_pieces[toY * 8 + toX]->m_moved = true;
}

// FUNCTION: CHESS 0x0102e991
void Board::RemovePiece(int x, int y)
{
    IPiece*& piece = m_pieces[y * 8 + x];
    if (piece)
    {
        m_captured[m_capturedCount] = piece;
        m_captured[m_capturedCount]->Capture();
        piece = 0;
        ++m_capturedCount;
    }
}

// FUNCTION: CHESS 0x0102e9d2
void Board::PromotePiece(EPieceType pieceType, int fromX, int fromY, int toX, int toY)
{
    IPiece*& target = m_pieces[toX + toY * 8];
    RemovePiece(toX, toY);
    IPiece* promoted = 0;
    switch (pieceType)
    {
    case PIECE_PAWN:
        promoted = new Pawn(m_pieces[fromX + fromY * 8]->m_side);
        break;
    case PIECE_KNIGHT:
        promoted = new Knight(m_pieces[fromX + fromY * 8]->m_side);
        break;
    case PIECE_BISHOP:
        promoted = new Bishop(m_pieces[fromX + fromY * 8]->m_side);
        break;
    case PIECE_ROOK:
        promoted = new Rook(m_pieces[fromX + fromY * 8]->m_side);
        break;
    case PIECE_QUEEN:
        promoted = new Queen(m_pieces[fromX + fromY * 8]->m_side);
        break;
    case PIECE_KING:
        promoted = new King(m_pieces[fromX + fromY * 8]->m_side);
        break;
    }
    target = promoted;
    IPiece*& source = m_pieces[fromX + fromY * 8];
    delete source;
    source = 0;
    if (target)
        target->m_moved = true;
}

// FUNCTION: CHESS 0x0102eb10
const IPiece* Board::GetPiece(int x, int y) const
{
    unsigned int index = x + y * 8;
    if (index <= 63)
        return m_pieces[index];
    return 0;
}

// FUNCTION: CHESS 0x0102eb2e
int Board::GetEnPassantColumn() const
{
    return m_enPassantColumn;
}

// FUNCTION: CHESS 0x0102eb35
void Board::GetKingLocation(int* x, int* y, ESide side) const
{
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const IPiece* piece = GetPiece(col, row);
            if (piece && piece->m_side == side && piece->GetPieceType() == PIECE_KING)
            {
                *x = col;
                *y = row;
                break;
            }
        }
    }
}

// FUNCTION: CHESS 0x0102eb83
void Board::ApplyMove(const Move& move)
{
    m_enPassantColumn = -1;
    if (move.moveType == 6)
    {
        IPiece* piece = m_pieces[move.fromY * 8 + move.fromX];
        if (piece->GetPieceType() == PIECE_PAWN && ((piece->m_side == SIDE_WHITE && move.fromY == 6 && move.toY == 4) ||
                                                    (piece->m_side == SIDE_BLACK && move.fromY == 1 && move.toY == 3)))
        {
            m_enPassantColumn = move.fromX;
        }
        RemovePiece(move.toX, move.toY);
        MovePiece(move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (move.moveType == 7)
    {
        RemovePiece(move.toX, move.fromY);
        MovePiece(move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (move.moveType == 8)
    {
        if (move.fromX == 4 && move.toX == 2 && move.fromY == move.toY)
        {
            MovePiece(4, move.fromY, 2, move.toY);
            MovePiece(0, move.fromY, 3, move.toY);
        }
        else if (move.fromX == 4 && move.toX == 6 && move.fromY == move.toY)
        {
            MovePiece(4, move.fromY, 6, move.toY);
            MovePiece(7, move.fromY, 5, move.toY);
        }
    }
    else if (move.moveType == 9)
    {
        PromotePiece(PIECE_KNIGHT, move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (move.moveType == 10)
    {
        PromotePiece(PIECE_BISHOP, move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (move.moveType == 11)
    {
        PromotePiece(PIECE_ROOK, move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (move.moveType == 12)
    {
        PromotePiece(PIECE_QUEEN, move.fromX, move.fromY, move.toX, move.toY);
    }
}
