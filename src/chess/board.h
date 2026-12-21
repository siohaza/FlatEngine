#pragma once

#include "move.h"

enum ESide
{
    SIDE_WHITE = 0,
    SIDE_BLACK = 1
};

enum EPieceType
{
    PIECE_PAWN = 1,
    PIECE_KNIGHT = 2,
    PIECE_BISHOP = 4,
    PIECE_ROOK = 8,
    PIECE_QUEEN = 16,
    PIECE_KING = 32
};

class Board;
class GameRules;

class IPiece
{
    friend class Game;
    friend class GameRules;
    friend class Board;

  public:
    IPiece(ESide side) throw();

    virtual IPiece* Clone() const = 0;
    virtual int GetPassiveMoves(const int** moves) const = 0;
    virtual int GetCaptureMoves(const int** moves) const = 0;
    virtual bool CanJump() const;
    virtual EPieceType GetPieceType() const = 0;
    virtual float GetShadowRadius() const = 0;

    void Capture();
    ESide GetSide() const
    {
        return m_side;
    }

  protected:
    int m_reserved;
    ESide m_side;
    bool m_moved;
    double m_captureTime;
};

class Pawn : public IPiece
{
  public:
    Pawn(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesInitialCount;
    static const int sPassiveMovesInitial[];
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
    static const int sCaptureMovesCount;
    static const int sCaptureMoves[];
};

class Knight : public IPiece
{
  public:
    Knight(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual bool CanJump() const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
};

class Bishop : public IPiece
{
  public:
    Bishop(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
};

class Rook : public IPiece
{
  public:
    Rook(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
};

class Queen : public IPiece
{
  public:
    Queen(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
};

class King : public IPiece
{
  public:
    King(ESide side);

    virtual IPiece* Clone() const;
    virtual int GetPassiveMoves(const int** moves) const;
    virtual int GetCaptureMoves(const int** moves) const;
    virtual EPieceType GetPieceType() const;
    virtual float GetShadowRadius() const;

  private:
    static const int sPassiveMovesCount;
    static const int sPassiveMoves[];
};

class Board
{
    friend class Game;

  public:
    Board();
    Board(const Board& other);
    ~Board();

    const IPiece* GetPiece(int x, int y) const;
    int GetEnPassantColumn() const;
    void GetKingLocation(int* x, int* y, ESide side) const;
    void ApplyMove(const Move& move);

  private:
    void MovePiece(int fromX, int fromY, int toX, int toY);
    void RemovePiece(int x, int y);
    void PromotePiece(EPieceType type, int fromX, int fromY, int toX, int toY);

    IPiece* m_pieces[64];
    IPiece* m_captured[32];
    int m_capturedCount;
    int m_enPassantColumn;
};
