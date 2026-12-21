#include <new>
#include "highscore.h"
#include "serialxml.h"
#include "strings.h"
#include "../purbleplace/xmlnode.h"
#include <time.h>

// FUNCTION: MINESWEEPER 0x0101a596
void HighScore::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(strHighscore, true);
    xml->ToXML(score, strScore);
    xml->ToXML(time, strTime_0);
    xml->WriteEndTag(strHighscore, true);
}

// FUNCTION: MINESWEEPER 0x0101a5e4
HighScore::HighScore(int scoreValue)
{
    score = scoreValue;
    _time64(&time);
}

// FUNCTION: MINESWEEPER 0x0101a60a
HighScore::~HighScore() {}

// FUNCTION: MINESWEEPER 0x0101a611
Str HighScore::GetFormattedScore()
{
    return Str::FromNumber(score);
}

// FUNCTION: MINESWEEPER 0x0101a62d
bool HighScore::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(score, node->XPathElementSearchSingle((Str(strSlash) + Str(strScore)).text)))
        return false;
    if (!xml->FromXML(time, node->XPathElementSearchSingle((Str(strSlash) + Str(strTime_0)).text)))
        return false;
    return true;
}
