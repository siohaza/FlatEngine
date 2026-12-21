#pragma once

#include "move.h"
#include "board.h"
#include "gamerules.h"
#include "str.h"
#include <stdio.h>

template <class T> class Array;

enum EReadResult
{
    READ_OK = 0,
    READ_NO_FILE = 1,
    READ_ERROR = 2
};

class PGNParser
{
  public:
    PGNParser();
    ~PGNParser();

    int GetMoveCount() const;
    void ClearMoveList();
    EReadResult ReadFile(const Str& fileName);
    EReadResult GetMoveParameters(EPieceType* pieceType, int* toX, int* toY, int* fromX, int* fromY, bool* castleKing,
                                  bool* castleQueen, bool* promotion, EPieceType* promotionPiece);
    void AddMove(EMoveType moveType, int fromX, int fromY, int toX, int toY);
    bool WriteFile(const Str& fileName, const Array<unsigned char>* data, const wchar_t* whiteName,
                   const wchar_t* blackName, const wchar_t* eventName, const wchar_t* siteName);

    CGrowableArray<Str> m_tokens;
    int m_index;
    bool m_whiteHuman;
    bool m_blackHuman;
    int m_difficulty;

  private:
    bool ReadHeader(FILE* stream);
    EReadResult ParseMove(const wchar_t* text, EPieceType* pieceType, int* toX, int* toY, int* fromX, int* fromY,
                          bool* castleKing, bool* castleQueen, bool* promotion, EPieceType* promotionPiece);
    bool ParseNextToken(FILE* stream, EReadResult* result);
    void WriteLine(FILE* stream, const wchar_t* text);
    EReadResult ParseFile(FILE* stream);
};
