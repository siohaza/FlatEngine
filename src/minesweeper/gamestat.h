#pragma once
#include "../purbleplace/containers.h"
#include "highscore.h"

class SerialXML;
class XmlNode;

// VTABLE: MINESWEEPER 0x010072bc
class GameStat
{
  public:
    GameStat();
    ~GameStat();
    int GetPercentWon();
    bool IsEmpty();
    HighScore* GetHighScore(int index);
    bool attemptAddNewHighScore(int score);
    bool AddNewGameScore(int score, bool won);
    void freeRes();
    void Reset(bool freeMemory);
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    int gamesWon;
    int gamesPlayed;
    int lowestScore;
    int highestScore;
    int averageScore;
    int longestWinStreak;
    int longestLoseStreak;
    int currentStreak;
    bool currentStreakTypeIsWin;
    Array<HighScore*> highScores;
};
