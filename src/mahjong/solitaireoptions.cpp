#include "solitaireoptions.h"
#include "../runtime/oberlib/str_ops.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"

bool __stdcall Engine_IsMediaCenter();

// FUNCTION: MAHJONG 0x01016506
SolitaireOptions::SolitaireOptions()
{
    randomAppearance = false;
    autoloadFromSave = false;
    firstPlay = true;
    autoSaveGameOnExit = false;
    effectiveAnimations = true;
    effectiveSound = true;
    soundEnabled = true;
    animationsEnabled = true;
    showTips = !Engine_IsMediaCenter();
}

// FUNCTION: MAHJONG 0x01016540
void SolitaireOptions::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"SolitaireOptions", true);
    xml->ToXML(tileAppearance, L"TileAppearance");
    xml->ToXML(backgroundAppearance, L"BackgroundAppearance");
    xml->ToXML(soundEnabled, L"SoundEnabled");
    xml->ToXML(animationsEnabled, L"AnimationsEnabled");
    xml->ToXML(randomAppearance, L"RandomAppearance");
    xml->ToXML(autoloadFromSave, L"AutoloadFromSave");
    xml->ToXML(showTips, L"ShowTips");
    xml->ToXML(firstPlay, L"FirstPlay");
    xml->ToXML(autoSaveGameOnExit, L"AutoSaveGameOnExit");
    xml->WriteEndTag(L"SolitaireOptions", true);
}

// FUNCTION: MAHJONG 0x010169ce
bool SolitaireOptions::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(tileAppearance, node->XPathElementSearchSingle((Str(L"/") + Str(L"TileAppearance")).text)))
        return false;
    if (!xml->FromXML(backgroundAppearance,
                      node->XPathElementSearchSingle((Str(L"/") + Str(L"BackgroundAppearance")).text)))
        return false;
    if (!xml->FromXML(soundEnabled, node->XPathElementSearchSingle((Str(L"/") + Str(L"SoundEnabled")).text)))
        return false;
    if (!xml->FromXML(animationsEnabled, node->XPathElementSearchSingle((Str(L"/") + Str(L"AnimationsEnabled")).text)))
        return false;
    if (!xml->FromXML(randomAppearance, node->XPathElementSearchSingle((Str(L"/") + Str(L"RandomAppearance")).text)))
        return false;
    if (!xml->FromXML(autoloadFromSave, node->XPathElementSearchSingle((Str(L"/") + Str(L"AutoloadFromSave")).text)))
        return false;
    if (!xml->FromXML(showTips, node->XPathElementSearchSingle((Str(L"/") + Str(L"ShowTips")).text)))
        return false;
    if (!xml->FromXML(firstPlay, node->XPathElementSearchSingle((Str(L"/") + Str(L"FirstPlay")).text)))
        return false;
    if (!xml->FromXML(autoSaveGameOnExit,
                      node->XPathElementSearchSingle((Str(L"/") + Str(L"AutoSaveGameOnExit")).text)))
        return false;
    return true;
}
