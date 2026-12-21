#include "gamestat.h"
#include "../runtime/oberlib/str_ops.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"

// FUNCTION: MAHJONG 0x01017ba0
bool GameStat::IsEmpty()
{
    return gamesWon == 0 && gamesPlayed == 0 && lowestScore == 0 && highestScore == -1000000000 && averageScore == 0;
}

// FUNCTION: MAHJONG 0x01017be2
float GameStat::GetPercentWon()
{
    if (!gamesPlayed)
        return 0.0f;
    return static_cast<float>(gamesWon) / static_cast<float>(gamesPlayed);
}

// FUNCTION: MAHJONG 0x01017c04
HighScore* GameStat::GetHighScore(int index)
{
    return highScores.data[index];
}

// FUNCTION: MAHJONG 0x01017c16
bool GameStat::attemptAddNewHighScore(int score, float time)
{
    bool inserted = false;
    HighScore* newScore = new HighScore(score, time);
    HighScore* current = newScore;
    for (unsigned int i = 0; i < highScores.count; ++i)
    {
        if (inserted || score > highScores.data[i]->score)
        {
            HighScore* oldScore = current;
            inserted = true;
            current = highScores.data[i];
            highScores.data[i] = oldScore;
        }
    }
    if (current)
        delete current;
    return inserted;
}

// FUNCTION: MAHJONG 0x01017c96
void GameStat::freeRes()
{
    for (unsigned int i = 0; i < highScores.count; ++i)
    {
        HighScore* score = highScores.data[i];
        if (score)
            delete score;
        highScores.data[i] = 0;
    }
    highScores.count = 0;
}

// FUNCTION: MAHJONG 0x01017cc8
bool GameStat::AddNewGameScore(int score, float time, bool won)
{
    int played = ++gamesPlayed;
    if (won)
        ++gamesWon;
    if (score < lowestScore || !lowestScore)
        lowestScore = score;
    if (score > highestScore || highestScore == -1000000000)
        highestScore = score;
    averageScore =
        static_cast<int>((score + static_cast<double>(averageScore) * (played - 1)) / static_cast<double>(played));
    if (won)
        return attemptAddNewHighScore(score, time);
    return true;
}

// FUNCTION: MAHJONG 0x01017d3d
GameStat::~GameStat()
{
    freeRes();
}

// FUNCTION: MAHJONG 0x01017d6b
void GameStat::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"GameStats", true);
    xml->ToXML(static_cast<unsigned int>(gamesWon), L"GamesWon");
    xml->ToXML(static_cast<unsigned int>(gamesPlayed), L"GamesPlayed");
    xml->ToXML(static_cast<unsigned int>(lowestScore), L"LowestScore");
    xml->ToXML(static_cast<unsigned int>(highestScore), L"HighestScore");
    xml->ToXML(static_cast<unsigned int>(averageScore), L"AverageScore");
    xml->ToXML(highScores, L"HighScores");
    xml->WriteEndTag(L"GameStats", true);
}

// FUNCTION: MAHJONG 0x01017df3
bool GameStat::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(gamesWon, node->XPathElementSearchSingle((Str(L"/") + Str(L"GamesWon")).text)))
        return false;
    if (!xml->FromXML(gamesPlayed, node->XPathElementSearchSingle((Str(L"/") + Str(L"GamesPlayed")).text)))
        return false;
    if (!xml->FromXML(lowestScore, node->XPathElementSearchSingle((Str(L"/") + Str(L"LowestScore")).text)))
        return false;
    if (!xml->FromXML(highestScore, node->XPathElementSearchSingle((Str(L"/") + Str(L"HighestScore")).text)))
        return false;
    if (!xml->FromXML(averageScore, node->XPathElementSearchSingle((Str(L"/") + Str(L"AverageScore")).text)))
        return false;
    if (!xml->FromXML(highScores, node->XPathElementSearchSingle((Str(L"/") + Str(L"HighScores")).text)))
        return false;
    return true;
}

// FUNCTION: MAHJONG 0x010180a7
void GameStat::Reset(bool freeMemory)
{
    if (freeMemory)
        freeRes();
    gamesWon = 0;
    gamesPlayed = 0;
    lowestScore = 0;
    highestScore = -1000000000;
    averageScore = 0;
    for (int i = 0; i < 5; ++i)
    {
        HighScore* score = new HighScore(-1000000000, 0.0f);
        highScores.Add(score);
    }
}

// FUNCTION: MAHJONG 0x0101811f
GameStat::GameStat()
{
    Reset(false);
}
