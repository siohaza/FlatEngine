#include "xmlnode.h"
#include "concentration.h"
#include "conrounddata.h"
#include "board.h"
#include "../runtime/oberlib/logging.h"
#include "serializabledata.h"

namespace SettingsXml
{
extern const wchar_t versionKey[];
extern const wchar_t versionPath[];
}

// FUNCTION: PURBLEPLACE 0x0105f9d0
void ConRoundData::ResetToDefault()
{
    version = 1;
    difficulty = general->difficulty;
    timeLeft = 0;
    points = 0;
    clicks = 0;
    matchCount = 0;
    totalTime = 0;
    totalTimeLeft = 0;
    rounds = 0;
    timed = general->timed;
    allGameMatches = 0;
    bonus = 0;
}

// FUNCTION: PURBLEPLACE 0x0105fa28
bool ConRoundData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"RoundData");
    if (!root)
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, SettingsXml::versionKey, version))
    {
        Log(0x40001u, L"ComfyCakesRoundData::ToXml() - Failed to create the version node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", difficulty))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the difficulty node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"TimeLeft", static_cast<unsigned int>(timeLeft)))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iTime.");
        return false;
    }
    SneakPeakArea* sneak = g_pConcentrationGame->board->sneak;
    if (sneak->IsSneakMoviePlaying() == true)
        ++tokensLeft;
    if (!SerializableData::AppendUInt(root, L"Tokens", tokensLeft))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iTokens.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Points", points))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iPoints.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Clicks", clicks))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iClicks.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"TotalGameTime", static_cast<unsigned int>(totalTime)))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iTotalGameTime.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"BonusTime", static_cast<unsigned int>(totalTimeLeft)))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iTotalBonusTime.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"RoundsPlayed", rounds))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_iTotalRoundsPlayed.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"m_bTimed", timed) ||
        !SerializableData::AppendUInt(root, L"AllGameMatches", allGameMatches))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the m_bTimed.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Level", level))
    {
        Log(0x40001u, L"ConRoundData::ToXml() - Failed to create the level.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105fbdb
bool ConRoundData::FromXml(const XmlNode* node)
{
    if (node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff) != 1)
    {
        Log(0x40001u, L"ConRoundData::FromXml() - Tried to load save data from an invalid version.");
        return false;
    }
    unsigned int diff = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (diff > 2)
    {
        Log(0x40001u, L"ConRoundData::FromXml() - Invalid difficulty level in save file.");
        return false;
    }
    version = 1;
    difficulty = diff;
    timeLeft = node->GetXmlInt(L"/TimeLeft", -1);
    tokensLeft = static_cast<unsigned int>(node->GetXmlInt(L"/Tokens", -1));
    points = static_cast<unsigned int>(node->GetXmlInt(L"/Points", -1));
    clicks = static_cast<unsigned int>(node->GetXmlInt(L"/Clicks", -1));
    totalTime = node->GetXmlInt(L"/TotalGameTime", -1);
    totalTimeLeft = node->GetXmlInt(L"/BonusTime", -1);
    rounds = static_cast<unsigned int>(node->GetXmlInt(L"/RoundsPlayed", -1));
    timed = node->GetXmlBool(L"/m_bTimed", false);
    allGameMatches = static_cast<unsigned int>(node->GetXmlInt(L"/AllGameMatches", -1));
    level = static_cast<unsigned int>(node->GetXmlInt(L"/Level", -1));
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105fd09
int ConRoundData::GetTimeLeft()
{
    return timeLeft;
}

// FUNCTION: PURBLEPLACE 0x0105fd10
void ConRoundData::SetTimeLeft(int value)
{
    timeLeft = value;
}

// FUNCTION: PURBLEPLACE 0x0105fd22
unsigned int ConRoundData::GetTokensLeft()
{
    return tokensLeft;
}

// FUNCTION: PURBLEPLACE 0x0105fd29
void ConRoundData::SetTokensLeft(unsigned int value)
{
    tokensLeft = value;
}

// FUNCTION: PURBLEPLACE 0x0105fd3b
void ConRoundData::SetDifficulty(unsigned int value)
{
    difficulty = value;
}

// FUNCTION: PURBLEPLACE 0x0105fd4a
unsigned int ConRoundData::GetPoints()
{
    return points;
}

// FUNCTION: PURBLEPLACE 0x0105fd51
void ConRoundData::SetPoints(unsigned int value)
{
    points = value;
}

// FUNCTION: PURBLEPLACE 0x0105fd63
void ConRoundData::AddPoints(unsigned int value)
{
    points += value;
}

// FUNCTION: PURBLEPLACE 0x0105fd75
unsigned int ConRoundData::GetLevel()
{
    return level;
}

// FUNCTION: PURBLEPLACE 0x0105fd7c
void ConRoundData::SetLevel(unsigned int value)
{
    level = value;
}

// FUNCTION: PURBLEPLACE 0x0105fd8e
unsigned int ConRoundData::GetClicks()
{
    return clicks;
}

// FUNCTION: PURBLEPLACE 0x0105fd95
void ConRoundData::SetClicks(unsigned int value)
{
    clicks = value;
}

// FUNCTION: PURBLEPLACE 0x0105fda7
unsigned int ConRoundData::GetMatchCount()
{
    return matchCount;
}

// FUNCTION: PURBLEPLACE 0x0105fdae
void ConRoundData::SetMatchCount(unsigned int value)
{
    matchCount = value;
}

// FUNCTION: PURBLEPLACE 0x0105fdc0
unsigned int ConRoundData::GetCardsLeft()
{
    return g_pConcentrationGame->board->totalMatches - matchCount;
}

// FUNCTION: PURBLEPLACE 0x0105fdd5
int ConRoundData::GetBonusTime()
{
    return totalTimeLeft / 30;
}

// GLOBAL: PURBLEPLACE 0x0102b360
extern const float halfFlip = 0.5f;

// FUNCTION: PURBLEPLACE 0x0105fde2
unsigned int ConRoundData::GetAvgFlips()
{
    int whole = static_cast<int>(avgFlips);
    float fraction = avgFlips - whole;
    unsigned int extra;
    if (fraction >= halfFlip)
        extra = 1;
    else
        extra = 0;
    return static_cast<unsigned int>(avgFlips) + extra;
}

// FUNCTION: PURBLEPLACE 0x0105fe2a
int ConRoundData::GetBonus()
{
    return bonus;
}

// FUNCTION: PURBLEPLACE 0x0105fe31
int ConRoundData::GetFlipBonus()
{
    return flipBonus;
}

// FUNCTION: PURBLEPLACE 0x0105fe38
unsigned int ConRoundData::GetAllGameMatches()
{
    return allGameMatches;
}

// FUNCTION: PURBLEPLACE 0x0105fe3f
void ConRoundData::UpdateAllGameMatches()
{
    allGameMatches += matchCount;
}

// FUNCTION: PURBLEPLACE 0x0105fe4c
bool ConRoundData::IsTimed()
{
    return timed;
}

// FUNCTION: PURBLEPLACE 0x0105fe53
unsigned int ConRoundData::GetFinalScore()
{
    return finalScore;
}

// FUNCTION: PURBLEPLACE 0x0105fe5a
void ConRoundData::CalcRoundTimeBonus()
{
    totalTime += g_pConcentrationGame->board->settings->totalTime;
    totalTimeLeft += timeLeft;
    ++rounds;
}

// FUNCTION: PURBLEPLACE 0x0105fe81
unsigned int ConRoundData::GetRank()
{
    return rank;
}

// GLOBAL: PURBLEPLACE 0x0100ff70
extern const double percentScale = 100.0;

// GLOBAL: PURBLEPLACE 0x0102b9a8
extern const double timeRounding = 0.05;

// GLOBAL: PURBLEPLACE 0x0102b998
extern const wchar_t floorPath[] = L"/floor";

// GLOBAL: PURBLEPLACE 0x0102b98c
extern const wchar_t ceilPath[] = L"/ceil";

// GLOBAL: PURBLEPLACE 0x0102b970
extern const wchar_t intermediatePath[] = L"/intermediate";

// GLOBAL: PURBLEPLACE 0x0102b95c
extern const wchar_t advancedPath[] = L"/advanced";

// GLOBAL: PURBLEPLACE 0x0102b944
extern const wchar_t multiplierPath[] = L"/multiplier";

// GLOBAL: PURBLEPLACE 0x0102b930
extern const wchar_t beginnerPath[] = L"/beginner";

// GLOBAL: PURBLEPLACE 0x0102b910
extern const wchar_t advancedTimedPath[] = L"/AdvancedTimed";

// GLOBAL: PURBLEPLACE 0x0102b8ec
extern const wchar_t advancedUntimedPath[] = L"/AdvancedUnTimed";

// GLOBAL: PURBLEPLACE 0x0102b8c4
extern const wchar_t intermediateTimedPath[] = L"/IntermediateTimed";

// GLOBAL: PURBLEPLACE 0x0102b898
extern const wchar_t intermediateUntimedPath[] = L"/IntermediateUntimed";

// GLOBAL: PURBLEPLACE 0x0102b874
extern const wchar_t beginnerUntimedPath[] = L"/BeginnerUntimed";

// GLOBAL: PURBLEPLACE 0x0102b864
extern const wchar_t titlePath[] = L"/title";

// FUNCTION: PURBLEPLACE 0x0105fe96
bool ConGeneralData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"GeneralData");
    if (!root)
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, SettingsXml::versionKey, static_cast<int>(version)))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to record the version number.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", difficulty))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to record the difficulty.");
        return false;
    }
    if (!AppendUIntArray2(root, L"HighScores", highScores, 3u, 5u))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the high scores array.");
        return false;
    }
    if (!AppendUInt64Array2(root, L"ScoreDates", reinterpret_cast<unsigned __int64 (*)[5]>(scoreDates), 3u, 5u))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the time array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesPlayed", gamesPlayed, 3u) ||
        !SerializableData::AppendBool(root, L"Timed", timed))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the games played array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesWon", gamesWon, 3u) ||
        !SerializableData::AppendUIntArray(root, L"PercWon", percentWon, 3u) ||
        !SerializableData::AppendUIntArray(root, L"TilesMatched", tilesMatched, 3u))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the games won array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"TilesTurned", tilesTurned, 3u))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the avg tile array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"TurnAvg", turnAverage, 3u))
    {
        Log(0x40001u, L"ConGeneralData::ToXml() - Failed to create the games won array.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01060014
ConRoundData::ConRoundData(ConGeneralData* generalData)
{
    general = generalData;
    ResetToDefault();
    const XmlNode* xml = g_pXmlManager->GetXml(L"UI\\Concentration\\ranks.xml");
    timeBonuses = xml->XPathElementSearchSingle(L"/TimeBonus");
    ranks = xml->XPathElementSearchSingle(L"/Ranks");
    rankNames = xml->XPathElementSearchSingle(L"/RankNames");
    flipBonuses = xml->XPathElementSearchSingle(L"/FlipBonus");
}
// FUNCTION: PURBLEPLACE 0x01060090
void ConRoundData::CalcEndGame()
{
    avgFlips = 0;
    bonus = 0;
    finalScore = points;
    rank = 0;
    flipBonus = 0;

    if (difficulty != 0 && timed)
    {
        int percent = static_cast<int>(static_cast<double>(totalTimeLeft) / totalTime * percentScale + timeRounding);
        for (unsigned int i = 0; i < timeBonuses->GetChildCount(); ++i)
        {
            const XmlNode* entry = timeBonuses->GetChild(i);
            int floor = entry->GetXmlInt(floorPath, -1);
            int ceil = entry->GetXmlInt(ceilPath, -1);
            if (percent < ceil && percent >= floor)
            {
                if (difficulty == 1)
                    bonus = entry->GetXmlInt(intermediatePath, -1);
                else
                    bonus = entry->GetXmlInt(advancedPath, -1);
                break;
            }
        }
    }
    finalScore += bonus;

    Board* board = g_pConcentrationGame->board;
    avgFlips = static_cast<float>(clicks) / (static_cast<float>(board->layout->numLevels) * board->totalMatches);
    for (unsigned int i = 0; i < flipBonuses->GetChildCount(); ++i)
    {
        if (flipBonuses->GetChild(i)->GetXmlFloat(multiplierPath, 0.0f) >= avgFlips)
        {
            switch (difficulty)
            {
            case 0:
                flipBonus = flipBonuses->GetChild(i)->GetXmlInt(beginnerPath, -1);
                break;
            case 1:
                flipBonus = flipBonuses->GetChild(i)->GetXmlInt(intermediatePath, -1);
                break;
            case 2:
                flipBonus = flipBonuses->GetChild(i)->GetXmlInt(advancedPath, -1);
                break;
            }
            break;
        }
    }
    finalScore += flipBonus;

    const XmlNode* thresholds;
    switch (difficulty)
    {
    case 0:
        thresholds = ranks->XPathElementSearchSingle(beginnerUntimedPath);
        break;
    case 1:
        if (timed)
            thresholds = ranks->XPathElementSearchSingle(intermediateTimedPath);
        else
            thresholds = ranks->XPathElementSearchSingle(intermediateUntimedPath);
        break;
    case 2:
        if (timed)
            thresholds = ranks->XPathElementSearchSingle(advancedTimedPath);
        else
            thresholds = ranks->XPathElementSearchSingle(advancedUntimedPath);
        break;
    default:
        return;
    }
    if (thresholds)
    {
        for (unsigned int i = 0; i < thresholds->GetChildCount(); ++i)
        {
            const XmlNode* entry = thresholds->GetChild(i);
            if (finalScore >= static_cast<unsigned int>(entry->GetXmlInt(floorPath, -1)))
                rank = i;
        }
        rankNames->GetChild(rank)->GetXmlString(rankTitle, 128, titlePath);
    }
}

// FUNCTION: PURBLEPLACE 0x01060322
bool ConGeneralData::FromXml(const XmlNode* node)
{
    unsigned int loadedVersion = node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff);
    if (loadedVersion != 10)
    {
        Log(0x40001u,
            L"ConGeneralData::FromXml() - Tried to load settings from an invalid version. Required version: %u, Loaded version: %u",
            10u, loadedVersion);
        return false;
    }
    unsigned int diff = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (diff > 2)
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Invalid difficulty level in save file.");
        return false;
    }
    const XmlNode* highScoreNode = node->XPathElementSearchSingle(L"/HighScores");
    if (!highScoreNode)
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to find the high scores arrays.");
        return false;
    }
    unsigned int newScores[15];
    if (!FillUIntArray2(highScoreNode, reinterpret_cast<unsigned int (*)[5]>(newScores), 3u, 5u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the high scores array.");
        return false;
    }
    const XmlNode* scoreDateNode = node->XPathElementSearchSingle(L"/ScoreDates");
    if (!scoreDateNode)
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to find the high score date arrays.");
        return false;
    }
    unsigned __int64 newDates[15];
    if (!FillUInt64Array2(scoreDateNode, reinterpret_cast<unsigned __int64 (*)[5]>(newDates), 3u, 5u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the high score date array.");
        return false;
    }
    const XmlNode* playedNode = node->XPathElementSearchSingle(L"/GamesPlayed");
    if (!playedNode)
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to find the games played array.");
        return false;
    }
    unsigned int newPlayed[3];
    if (!SerializableData::FillUIntArray(playedNode, newPlayed, 3u))
    {
        Log(0x400001u, L"ConGeneralData::FromString() - Failed to parse the games played array.");
        return false;
    }
    const XmlNode* wonNode = node->XPathElementSearchSingle(L"/GamesWon");
    if (!wonNode)
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to find the games won array.");
        return false;
    }
    unsigned int newWon[3];
    if (!SerializableData::FillUIntArray(wonNode, newWon, 3u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    const XmlNode* turnedNode = node->XPathElementSearchSingle(L"/TilesTurned");
    unsigned int newTurned[3];
    if (!SerializableData::FillUIntArray(turnedNode, newTurned, 3u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    const XmlNode* percentNode = node->XPathElementSearchSingle(L"/PercWon");
    unsigned int newPercent[3];
    if (!SerializableData::FillUIntArray(percentNode, newPercent, 3u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    const XmlNode* turnNode = node->XPathElementSearchSingle(L"/TurnAvg");
    unsigned int newTurnAvg[3];
    if (!SerializableData::FillUIntArray(turnNode, newTurnAvg, 3u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    timed = node->GetXmlBool(L"/Timed", false);
    const XmlNode* matchedNode = node->XPathElementSearchSingle(L"/TilesMatched");
    unsigned int newMatched[3];
    if (!SerializableData::FillUIntArray(matchedNode, newMatched, 3u))
    {
        Log(0x40001u, L"ConGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (newWon[i] > newPlayed[i])
        {
            Log(0x40001u, L"ConGeneralData::FromXml() - Invalid number of games won in save file.");
            return false;
        }
    }
    difficulty = diff;
    version = 10;
    memcpy(highScores, newScores, sizeof(highScores));
    memcpy(scoreDates, newDates, sizeof(scoreDates));
    for (int i = 0; i < 3; ++i)
    {
        gamesPlayed[i] = newPlayed[i];
        gamesWon[i] = newWon[i];
        tilesMatched[i] = newMatched[i];
        tilesTurned[i] = newTurned[i];
        turnAverage[i] = newTurnAvg[i];
        percentWon[i] = newPercent[i];
    }
    return true;
}

unsigned int ConRoundData::GetDifficulty()
{
    return difficulty;
}

const wchar_t* ConRoundData::GetRankTitle() const
{
    return rankTitle;
}
