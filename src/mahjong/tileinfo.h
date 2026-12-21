#pragma once
#include "../runtime/oberlib/str.h"

enum ETileSuit
{
    TileSuitCharacter = 1,
    TileSuitBall = 2,
    TileSuitBamboo = 3,
    TileSuitDragon = 4,
    TileSuitWind = 5,
    TileSuitSeason = 6,
    TileSuitFlower = 7
};

class TileInfo
{
  public:
    TileInfo();
    explicit TileInfo(int id);

    static ETileSuit __stdcall GetSuitFromId(int id);
    static int __stdcall GetNumberFromId(int id);
    static Str __stdcall SuitToDescriptiveString(ETileSuit suit);
    static Str __stdcall IdToDescriptiveString(int id);

    ETileSuit suit;
    int number;

  private:
    void setFromId(int id);
    static void __stdcall initCachedTiles();

    static bool _cachedTilesInit;
    static TileInfo _cachedTiles[42];
};

void __stdcall SetRandomSeed(int seed);
Str __stdcall ToString(int value);
Str __stdcall DragonToDescriptiveString(int number);
Str __stdcall WindToDescriptiveString(int number);
Str __stdcall SeasonToDescriptiveString(int number);
Str __stdcall FlowerToDescriptiveString(int number);
