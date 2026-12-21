#include <new>
#include "gamestat.h"
#include "gamestats.h"
#include "serialxml.h"
#include "game.h"
#include "strings.h"
#include "../purbleplace/xmlnode.h"

// FUNCTION: MINESWEEPER 0x01019ba7
int GameStat::GetPercentWon()
{
    if (gamesPlayed == 0)
        return 0;
    return static_cast<int>(static_cast<double>(gamesWon) / gamesPlayed * 100.0);
}

// FUNCTION: MINESWEEPER 0x01019bcc
bool GameStat::IsEmpty()
{
    return gamesWon == 0 && gamesPlayed == 0 && lowestScore == 0 && highestScore == 0 && averageScore == 0 &&
           longestWinStreak == 0 && longestLoseStreak == 0 && currentStreak == 0;
}

// FUNCTION: MINESWEEPER 0x01019bf8
HighScore* GameStat::GetHighScore(int index)
{
    return highScores.data[index];
}

// FUNCTION: MINESWEEPER 0x01019c0a
bool GameStat::attemptAddNewHighScore(int score)
{
    bool result = false;
    HighScore* inserted = new HighScore(score);
    for (unsigned int i = 0; i < highScores.count; ++i)
    {
        if (!result)
        {
            HighScore* current = highScores.data[i];
            if (score >= current->score && current->score != 0)
                continue;
        }
        if (i == 0 && Game::G)
            Game::G->newHighScore = true;
        HighScore* old = inserted;
        result = true;
        inserted = highScores.data[i];
        highScores.data[i] = old;
    }
    if (inserted)
        delete inserted;
    return result;
}

// FUNCTION: MINESWEEPER 0x01019c97
void GameStat::freeRes()
{
    for (unsigned int i = 0; i < highScores.count; ++i)
    {
        delete highScores.data[i];
        highScores.data[i] = 0;
    }
    highScores.count = 0;
}

// FUNCTION: MINESWEEPER 0x01019cc9
bool GameStat::AddNewGameScore(int score, bool won)
{
    if (score == 0)
        score = 1;
    ++gamesPlayed;
    if (won)
    {
        ++gamesWon;
        if (currentStreakTypeIsWin)
        {
            ++currentStreak;
            if (currentStreak > longestWinStreak)
                longestWinStreak = currentStreak;
        }
        else
        {
            currentStreak = 1;
            currentStreakTypeIsWin = true;
            if (currentStreak > longestWinStreak)
                longestWinStreak = currentStreak;
        }
    }
    else
    {
        if (!currentStreakTypeIsWin)
        {
            ++currentStreak;
            if (currentStreak > longestLoseStreak)
                longestLoseStreak = currentStreak;
        }
        else
        {
            currentStreak = 1;
            currentStreakTypeIsWin = false;
            if (currentStreak > longestLoseStreak)
                longestLoseStreak = currentStreak;
        }
    }
    if (score > lowestScore || lowestScore == 0)
        lowestScore = score;
    if (score < highestScore || highestScore == 0)
        highestScore = score;
    averageScore = static_cast<int>(((gamesPlayed - 1) * static_cast<double>(averageScore) + score) / gamesPlayed);
    if (won)
        return attemptAddNewHighScore(score);
    return false;
}

// FUNCTION: MINESWEEPER 0x01019d81
GameStat::~GameStat()
{
    freeRes();
}

// FUNCTION: MINESWEEPER 0x01019daf
void GameStat::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(strGamestat, true);
    xml->ToXML(gamesWon, strGameswon);
    xml->ToXML(gamesPlayed, strGamesplayed);
    xml->ToXML(lowestScore, strLowestscore);
    xml->ToXML(highestScore, strHighestscore);
    xml->ToXML(averageScore, strAveragescore);
    xml->ToXML(reinterpret_cast<Array<GameStat*>&>(highScores), strHighscores);
    xml->ToXML(longestWinStreak, strLongestwinstre);
    xml->ToXML(longestLoseStreak, strLongestlosestr);
    xml->ToXML(currentStreak, strCurrentstreak);
    xml->ToXML(currentStreakTypeIsWin, strCurrentstreakt);
    xml->WriteEndTag(strGamestat, true);
}

// FUNCTION: MINESWEEPER 0x01019e75
bool GameStat::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(gamesWon, node->XPathElementSearchSingle((Str(strSlash) + Str(strGameswon)).text)))
        return false;
    if (!xml->FromXML(gamesPlayed, node->XPathElementSearchSingle((Str(strSlash) + Str(strGamesplayed)).text)))
        return false;
    if (!xml->FromXML(lowestScore, node->XPathElementSearchSingle((Str(strSlash) + Str(strLowestscore)).text)))
        return false;
    if (!xml->FromXML(highestScore, node->XPathElementSearchSingle((Str(strSlash) + Str(strHighestscore)).text)))
        return false;
    if (!xml->FromXML(averageScore, node->XPathElementSearchSingle((Str(strSlash) + Str(strAveragescore)).text)))
        return false;
    if (!xml->FromXML(highScores, node->XPathElementSearchSingle((Str(strSlash) + Str(strHighscores)).text)))
        return false;
    if (!xml->FromXML(longestWinStreak, node->XPathElementSearchSingle((Str(strSlash) + Str(strLongestwinstre)).text)))
        return false;
    if (!xml->FromXML(longestLoseStreak, node->XPathElementSearchSingle((Str(strSlash) + Str(strLongestlosestr)).text)))
        return false;
    if (!xml->FromXML(currentStreak, node->XPathElementSearchSingle((Str(strSlash) + Str(strCurrentstreak)).text)))
        return false;
    if (!xml->FromXML(currentStreakTypeIsWin,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strCurrentstreakt)).text)))
        return false;
    return true;
}
// FUNCTION: MINESWEEPER 0x0101a2e9
void GameStat::Reset(bool freeMemory)
{
    if (freeMemory)
        freeRes();
    gamesWon = 0;
    gamesPlayed = 0;
    lowestScore = 0;
    highestScore = 0;
    averageScore = 0;
    longestWinStreak = 0;
    longestLoseStreak = 0;
    currentStreak = 0;
    currentStreakTypeIsWin = false;
    for (int i = 0; i < 5; ++i)
    {
        HighScore* highScore = new HighScore(0);
        highScores.Add(highScore);
    }
}

// FUNCTION: MINESWEEPER 0x0101a359
GameStat::GameStat()
{
    Reset(false);
}
