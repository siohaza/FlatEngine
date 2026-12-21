#include "conrounddata.h"

// FUNCTION: PURBLEPLACE 0x0105f96d
void ConGeneralData::ResetToDefault()
{
    version = 10;
    for (unsigned int mode = 0; mode < 3; ++mode)
    {
        for (unsigned int place = 0; place < 5; ++place)
        {
            highScores[mode][place] = 0;
            scoreDates[mode][place] = 0;
        }
        turnAverage[mode] = 0;
        gamesPlayed[mode] = 0;
        gamesWon[mode] = 0;
        percentWon[mode] = 0;
        tilesMatched[mode] = 0;
        tilesTurned[mode] = 0;
    }
    timed = true;
    difficulty = 0;
}

// FUNCTION: PURBLEPLACE 0x0105fe88
ConGeneralData::ConGeneralData()
{
    ResetToDefault();
}
