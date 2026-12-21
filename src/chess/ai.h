#pragma once

enum EMoveResult
{
    MOVE_RESULT_CONTINUE = 0,
    MOVE_RESULT_CHECKMATE = 1,
    MOVE_RESULT_STALEMATE = 2,
    MOVE_RESULT_FIFTY_MOVE = 3,
    MOVE_RESULT_REPETITION = 4,
    MOVE_RESULT_INSUFFICIENT = 5,
    MOVE_RESULT_INVALID = 6
};

namespace AI
{

class Board;

class Hash
{
  public:
    static Hash& __stdcall Singleton();
    void ResetHash();
    void InitHash();
    void FlipPiece(int side, int pieceType, int square);
    void FlipTurn();

  private:
    friend class Board;
    Hash();
    unsigned __int64 GenerateKey();

    unsigned __int64 pieceKeys[3][7][128];
    unsigned __int64 turnKey;
    unsigned __int64 currentHash;
};

}
