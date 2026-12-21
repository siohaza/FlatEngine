#pragma once
#include "../purbleplace/containers.h"
#include "difficulty.h"
#include "types.h"
#include "game.h"

class SerialXML;
class XmlNode;
class UIBoardCanvas;

struct TileAnimationInfo
{
    TileAnimationInfo(int x, int y, float delay, bool fadeIn);
    int x, y;
    float delay;
    int startAlpha, endAlpha;
    float duration, elapsed;
};

// VTABLE: MINESWEEPER 0x0100692c
class Board
{
  public:
    Board(EDifficulty difficulty, int width, int height, int totalMines, unsigned int seed, int firstClickX,
          int firstClickY, bool placeMines);
    ~Board();
    static int __stdcall GetMineableTileCount(int width, int height);
    int GetNumTilesActuallyPlayed();
    bool Validate();
    void SetTileStatus(int x, int y, ETileStatus status);
    void ToggleFlag(int x, int y);
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);
    bool UpdateTileAnimation(unsigned int index, float deltaTime, UIBoardCanvas* canvas);
    void FinishAnimations(UIBoardCanvas* canvas);
    void StartAlphaAnimation(int x, int y, float delay, bool fadeIn);
    void Update(float deltaTime, UIBoardCanvas* canvas);
    void ResetBoard();
    int AttemptReveal(int x, int y);
    int AttemptSecondaryReveal(int x, int y, bool& first, bool& second);

    int mineCount;
    int height;
    int width;
    int flagCount;
    int revealedCount;
    int revealsAttempted;
    float timeElapsed;
    EDifficulty difficulty;
    int firstClickX;
    int firstClickY;
    unsigned int randSeed;
    Array<TileAnimationInfo*> animations;
    Array<Array<ETileStatus>*>* tiles;
    Array<Array<bool>*>* mines;

  private:
    friend struct BoardTest;
    void freeRes();
    void initTiles();
    void placeMines(int firstX, int firstY);
    int getSurroundingFlagCount(int x, int y);
    bool validateSurroundingFlags(int x, int y);
    ETileStatus attemptRevealStatus(int x, int y);
    int getAdjMineCount(int x, int y);
    int revealAt(int x, int y, int depth, int firstX, int firstY, int count);
};
