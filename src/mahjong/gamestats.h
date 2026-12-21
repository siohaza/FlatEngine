#pragma once
#include "gamestat.h"

class SerialXML;
class XmlNode;

enum ELayout
{
    LayoutFirst = 0
};

// VTABLE: MAHJONG 0x01007cb0
class GameStats
{
  public:
    GameStats();
    ~GameStats();
    GameStat* GetSolitaireGameStat(ELayout layout);
    bool AddNewSolitaireScore(ELayout layout, int score, float time, bool won);
    void ResetSolitaireGameStat(ELayout layout);
    bool IsEmpty();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    Array<GameStat*> stats;
};
