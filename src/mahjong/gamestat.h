#pragma once
#include "highscore.h"
#include "../purbleplace/containers.h"

class SerialXML;
class XmlNode;

// VTABLE: MAHJONG 0x01007bfc
class GameStat
{
  public:
    GameStat();
    ~GameStat();
    float GetPercentWon();
    bool IsEmpty();
    HighScore* GetHighScore(int index);
    bool AddNewGameScore(int score, float time, bool won);
    void Reset(bool freeMemory);
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

  public:
    bool attemptAddNewHighScore(int score, float time);
    void freeRes();

    int gamesWon;
    int gamesPlayed;
    int lowestScore;
    int highestScore;
    int averageScore;
    Array<HighScore*> highScores;
};
