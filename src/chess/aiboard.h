#pragma once

#include "ai.h"
#include "move.h"

class Book;

typedef struct ScoredMove ScoredMove;
typedef enum EMoveResult EMoveResult;

namespace AI
{

struct SearchMove
{
    int from;
    int to;
    int moveType;
    int score;
    int capturedPieceType;
    int capturedPieceSide;
    int savedCastleStatus;
    int savedHalfmoveClock;
};

struct HistoryMove
{
    int from;
    int to;
    int moveType;
    int score;
    int hashLow;
    int hashHigh;
    int capturedPieceType;
    int capturedPieceSide;
    int savedCastleStatus;
    int savedHalfmoveClock;
    int savedEnPassant;
};

class Board
{
  public:
    Board();
    ~Board();
    void ResetBoard();
    void StopSearch();
    void ClearMoveList();
    void AbortFlag(bool abort);
    void DecayHistory();
    void SwitchSides();
    void SetDifficulty(int difficulty);
    void UndoMove();
    bool GenerateAIMove(Move* move);
    EMoveResult NotifyMove(Move move);

  private:
    int FindValidMoveIndex(Move move);
    int CountRepeats(int index);
    void UpdateCastleStatus(ScoredMove move);
    void TryMove(ScoredMove move);
    void TakeBackMove();
    void MakeMove(ScoredMove move);
    int EvaluatePosition();
    void PushMove(ScoredMove move);
    ScoredMove GetMove();
    void GeneratePawnCaps(int square, const int* moves);
    void GeneratePawnMoves(int square, const int* moves, bool attacksOnly);
    void GenerateSingleMoves(int square, const int* moves, bool attacksOnly);
    void GenerateSweepMoves(int square, int pieceType, const int* moves, bool attacksOnly);
    void GenerateCastleMoves(int square, int side);
    void GenerateValidMoves();
    void GenerateExcitingMoves();
    int Quies(int depth, int alpha, int beta, int qdepth);
    int AlphaBeta(int depth, int alpha, int beta);
    ScoredMove FindBestMove(int depth, ScoredMove move);
    bool InCheck(int side);
    void SwapPiece(int square, int pieceType);
    void MovePiece(int fromSquare, int toSquare);
    bool CheckForMatingMaterial();
    bool CheckForEndGame();
    bool DoesAttackKing(int square, int pieceType);
    bool IsUnderAttack(int square, int side, int attackerSide);
    bool IsKingInCheck(int square, int side, int attackerSide);

    Book* m_book;
    Hash* m_hash;
    int m_side;
    int m_opponentSide;
    int m_kingSquare[2];
    int m_pieceType[128];
    int m_pieceSide[128];
    SearchMove m_searchStack[60];
    int m_ply;
    int m_searchDepth;
    ScoredMove m_moveLists[60][140];
    int m_moveCounts[60];
    int m_history[128][128];
    int m_historyCount;
    HistoryMove m_historyMoves[2056];
    int m_halfmoveClock;
    double m_searchStartTime;
    bool m_stopSearch;
    bool m_abortFlag;
    bool m_inEndgame;
    int m_searchLimit;
    int m_searchLimitEndgame;
    int m_nodeLimit;
    int m_nodes;
    int m_bookChance;
    int m_evalNoise;
    int m_enPassant[61];
    int m_castleStatus;
};

}
