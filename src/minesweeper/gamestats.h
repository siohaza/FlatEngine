#pragma once
#include "../purbleplace/containers.h"
#include "difficulty.h"
#include "gamestat.h"

class SerialXML;
class XmlNode;

// VTABLE: MINESWEEPER 0x01007404
class GameStats
{
  public:
    GameStats();
    ~GameStats();
    GameStat* GetGameStat(EDifficulty difficulty);
    bool AddNewScore(EDifficulty difficulty, int time, bool won);
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);
    bool IsEmpty();

    Array<GameStat*> stats;
};
