#include "concentrationui.h"
#include "stringconstants.h"
#include "../runtime/oberlib/logging.h"
#include "engine.h"
#include "widgets.h"
#include "concentration.h"
#include "handlers.h"
#include "board.h"
#include "tips.h"
#include "conrounddata.h"
#include "comfycakes.h"
#include <stdlib.h>
#include "audio.h"

// FUNCTION: PURBLEPLACE 0x010682b1
Difficulty::~Difficulty()
{
    delete levels;
}

// FUNCTION: PURBLEPLACE 0x0106830a
Level::~Level()
{
    delete next;
}
// FUNCTION: PURBLEPLACE 0x0106832a
void Level::Init(const XmlNode* node)
{
    totalTime = 30 * node->GetXmlInt(L"/TotalTime", -1);
    numCardTypes = node->GetXmlInt(L"/NumCardTypes", -1);
    node->GetXmlString(cardPairs, 0x80u, L"/CardPairs");
}

// FUNCTION: PURBLEPLACE 0x010683da
void Difficulty::Init(const XmlNode* node)
{
    numStartTokens = node->GetXmlInt(L"/NumStartTokens", -1);
    numCols = node->GetXmlInt(L"/NumCols", -1);
    numRows = node->GetXmlInt(L"/NumRows", -1);
    xSpacing = node->GetXmlInt(L"/XSpacing", -1);
    ySpacing = node->GetXmlInt(L"/YSpacing", -1);
    numTricky = node->GetXmlInt(L"/NumTricky", -1);
    numTrickier = node->GetXmlInt(L"/NumTrickier", -1);
    const XmlNode* levelsNode = node->XPathElementSearchSingle(L"/Levels");
    if (levelsNode)
    {
        int count = levelsNode->GetChildCount();
        numLevels = count;
        Level* level = levels;
        for (int i = 0; i < count; ++i)
        {
            const XmlNode* child = levelsNode->GetChild(i);
            level->Init(child);
            level->levelIndex = i;
            if (i + 1 >= count)
                break;
            Level* nextLevel = new Level();
            level->next = nextLevel;
            level = nextLevel;
        }
    }
}
