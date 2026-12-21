#pragma once
#include "serializabledata.h"
#include <stddef.h>

class XmlNode;

#pragma pack(push, 4)
class ConGeneralData : public SerializableData
{
  public:
    ConGeneralData();
    void ResetToDefault();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

    unsigned int version;
    unsigned int highScores[3][5];
    __int64 scoreDates[3][5];
    unsigned int gamesPlayed[3];
    unsigned int percentWon[3];
    unsigned int gamesWon[3];
    unsigned int tilesMatched[3];
    unsigned int tilesTurned[3];
    unsigned int turnAverage[3];
    unsigned int difficulty;
    bool timed;
};
#pragma pack(pop)

class ConRoundData
{
    friend class TimeBar;
    friend class SneakPeakArea;
    friend class ConcentrationGame;

  public:
    ConRoundData(ConGeneralData* general);
    unsigned int GetDifficulty();
    int GetTimeLeft();
    void SetTimeLeft(int value);
    unsigned int GetTokensLeft();
    void SetTokensLeft(unsigned int value);
    void SetDifficulty(unsigned int value);
    unsigned int GetPoints();
    void SetPoints(unsigned int value);
    void AddPoints(unsigned int value);
    unsigned int GetLevel();
    void SetLevel(unsigned int value);
    unsigned int GetClicks();
    void SetClicks(unsigned int value);
    unsigned int GetMatchCount();
    void SetMatchCount(unsigned int value);
    void ResetToDefault();
    unsigned int GetCardsLeft();
    int GetBonusTime();
    unsigned int GetAvgFlips();
    int GetBonus();
    int GetFlipBonus();
    unsigned int GetAllGameMatches();
    void UpdateAllGameMatches();
    bool IsTimed();
    unsigned int GetFinalScore();
    void CalcRoundTimeBonus();
    unsigned int GetRank();
    const wchar_t* GetRankTitle() const;
    void CalcEndGame();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

  private:
    unsigned int version;
    unsigned int difficulty;
    ConGeneralData* general;
    wchar_t rankTitle[128];
    int timeLeft;
    unsigned int tokensLeft;
    unsigned int points;
    unsigned int level;
    unsigned int clicks;
    unsigned int matchCount;
    float avgFlips;
    int totalTime;
    int totalTimeLeft;
    unsigned int rounds;
    int bonus;
    int flipBonus;
    unsigned int finalScore;
    unsigned int rank;
    bool timed;
    unsigned int allGameMatches;
    const XmlNode* timeBonuses;
    const XmlNode* ranks;
    const XmlNode* rankNames;
    const XmlNode* flipBonuses;
};
