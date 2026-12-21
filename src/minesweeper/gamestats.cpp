#include <new>
#include "gamestats.h"
#include "serialxml.h"
#include "strings.h"
#include "../purbleplace/xmlnode.h"

// FUNCTION: MINESWEEPER 0x0101a3b0
GameStats::GameStats()
{
    for (int i = 0; i < 4; ++i)
    {
        GameStat* stat = new GameStat();
        stats.Add(stat);
    }
}

// FUNCTION: MINESWEEPER 0x0101a40f
void GameStats::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(strGamestats, true);
    xml->ToXML(stats, strIndividualstat);
    xml->WriteEndTag(strGamestats, true);
}

// FUNCTION: MINESWEEPER 0x0101a44a
bool GameStats::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(stats, node->XPathElementSearchSingle((Str(strSlash) + Str(strIndividualstat)).text)))
        return false;
    return true;
}

// FUNCTION: MINESWEEPER 0x0101a4ce
GameStats::~GameStats()
{
    for (int i = 0; i <= 3; ++i)
    {
        delete stats.data[i];
        stats.data[i] = 0;
    }
}

// FUNCTION: MINESWEEPER 0x0101a519
GameStat* GameStats::GetGameStat(EDifficulty difficulty)
{
    return stats.data[static_cast<int>(difficulty) - 1];
}

// FUNCTION: MINESWEEPER 0x0101a52c
bool GameStats::AddNewScore(EDifficulty difficulty, int time, bool won)
{
    if (static_cast<unsigned int>(static_cast<int>(difficulty) - 1) <= 2)
    {
        GameStat* stat = stats.data[static_cast<int>(difficulty) - 1];
        return stat->AddNewGameScore(time, won);
    }
    return false;
}

// FUNCTION: MINESWEEPER 0x0101a558
bool GameStats::IsEmpty()
{
    return stats.data[0]->IsEmpty() && stats.data[1]->IsEmpty() && stats.data[2]->IsEmpty();
}
