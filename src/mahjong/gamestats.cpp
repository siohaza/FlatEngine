#include "support.h"
#include "../runtime/oberlib/str_ops.h"
#include "gamestats.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"

// FUNCTION: MAHJONG 0x01018176
GameStats::GameStats()
{
    for (int i = 0; i < 6; ++i)
    {
        GameStat* stat = new GameStat();
        stats.Add(stat);
    }
}

// FUNCTION: MAHJONG 0x010181d5
void GameStats::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"GameStats", true);
    xml->ToXML(stats, L"SolitaireStats");
    xml->WriteEndTag(L"GameStats", true);
}

// FUNCTION: MAHJONG 0x01018210
bool GameStats::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(stats, node->XPathElementSearchSingle((Str(L"/") + Str(L"SolitaireStats")).text)))
        return false;
    return true;
}

// FUNCTION: MAHJONG 0x01018294
GameStats::~GameStats()
{
    for (int i = 0; i < 6; ++i)
    {
        GameStat* stat = stats.data[i];
        if (stat)
            delete stat;
        stats.data[i] = 0;
    }
}

// FUNCTION: MAHJONG 0x010182df
GameStat* GameStats::GetSolitaireGameStat(ELayout layout)
{
    if (layout < stats.count)
        return stats.data[layout];
    return 0;
}

// FUNCTION: MAHJONG 0x010182fa
bool GameStats::IsEmpty()
{
    for (int i = 0; i < 6; ++i)
    {
        if (!stats.data[i]->IsEmpty())
            return false;
    }
    return true;
}
// FUNCTION: MAHJONG 0x01018323
bool GameStats::AddNewSolitaireScore(ELayout layout, int score, float time, bool won)
{
    GameStat* stat = GetSolitaireGameStat(layout);
    if (!stat)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        return stat->AddNewGameScore(score, time, won);
    }
    return false;
}

// FUNCTION: MAHJONG 0x01018358
void GameStats::ResetSolitaireGameStat(ELayout layout)
{
    GameStat* stat = GetSolitaireGameStat(layout);
    if (!stat)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        stat->Reset(true);
    }
}
