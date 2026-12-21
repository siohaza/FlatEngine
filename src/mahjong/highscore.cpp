#include "highscore.h"
#include "../runtime/oberlib/str_ops.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"
#include <time.h>

// FUNCTION: MAHJONG 0x01018380
void HighScore::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"HighScore", true);
    xml->ToXML(time, L"Time");
    xml->ToXML(static_cast<unsigned int>(score), L"Score");
    xml->ToXML(date, L"Date");
    xml->WriteEndTag(L"HighScore", true);
}

// FUNCTION: MAHJONG 0x010183e1
HighScore::HighScore(int scoreValue, float timeValue)
{
    score = scoreValue;
    time = timeValue;
    _time64(&date);
}

// FUNCTION: MAHJONG 0x0101840d
HighScore::~HighScore() {}

// FUNCTION: MAHJONG 0x01018414
bool HighScore::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(time, node->XPathElementSearchSingle((Str(L"/") + Str(L"Time")).text)))
        return false;
    if (!xml->FromXML(score, node->XPathElementSearchSingle((Str(L"/") + Str(L"Score")).text)))
        return false;
    if (!xml->FromXML(date, node->XPathElementSearchSingle((Str(L"/") + Str(L"Date")).text)))
        return false;
    return true;
}
