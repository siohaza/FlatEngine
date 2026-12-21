#include "tileinfo.h"
#include "../runtime/oberlib/str_ops.h"
#include "gamesolitaire.h"
#include <stdlib.h>
#include <math.h>
#include <windows.h>

extern "C" float __stdcall _floorf(float value);
wchar_t* LocalizeMessage(const wchar_t* source, ...);

// GLOBAL: MAHJONG 0x010758c0
bool TileInfo::_cachedTilesInit;
// GLOBAL: MAHJONG 0x010758c8
TileInfo TileInfo::_cachedTiles[42];
// GLOBAL: MAHJONG 0x01075a18
Str g_tileSetNames[4] = {Str(L"|47960|TileSetNames|Traditional Tiles"), Str(L"|63122|TileSetNames|Primary Color Tiles"),
                         Str(L"|63123|TileSetNames|Pastel Tiles"), Str(L"|63124|TileSetNames|Large Print Tiles")};
// GLOBAL: MAHJONG 0x01075bd0
int g_randomSeed;

Str __stdcall ToString(int value);
void __stdcall StrErrCat(Str message, int level, bool fatal);
void __cdecl Log(unsigned int level, const wchar_t* format, ...);
void __stdcall StrErr(Str message, int level, bool fatal);
void __stdcall StrErr(Str message, bool fatal);

// FUNCTION: MAHJONG 0x01020129
TileInfo::TileInfo()
{
    suit = static_cast<ETileSuit>(1);
    number = 1;
}

// FUNCTION: MAHJONG 0x01020134
Str __stdcall TileInfo::SuitToDescriptiveString(ETileSuit suit)
{
    wchar_t* text = 0;
    switch (suit)
    {
    case TileSuitCharacter:
        text = LocalizeMessage(L"|44284|Suit|Character // Character");
        break;
    case TileSuitBall:
        text = LocalizeMessage(L"|54342|Suit|Ball // Ball");
        break;
    case TileSuitBamboo:
        text = LocalizeMessage(L"|46062|Suit|Bamboo // Bamboo");
        break;
    case TileSuitDragon:
        if (GameSolitaire::G->m_options.tileAppearance == 2)
            text = LocalizeMessage(L"|63002|Suit|Fish // Fish");
        else
            text = LocalizeMessage(L"|56718|Suit|Dragon // Dragon");
        break;
    case TileSuitWind:
        text = LocalizeMessage(L"|47739|Suit|Wind // Wind");
        break;
    case TileSuitSeason:
        text = LocalizeMessage(L"|52119|Suit|Season // Season");
        break;
    case TileSuitFlower:
        text = LocalizeMessage(L"|53266|Suit|Flower // Flower");
        break;
    default:
        return Str(L"?");
    }
    if (!text)
        return Str(L"");
    Str result(text);
    LocalFree(text);
    return result;
}

// FUNCTION: MAHJONG 0x01020205
void __stdcall StrErrCat(Str message, int level, bool fatal)
{
    StrErr(message, level, fatal);
}

// FUNCTION: MAHJONG 0x01020245
void TileInfo::setFromId(int id)
{
    if (id < 9)
    {
        suit = static_cast<ETileSuit>(1);
    }
    else if ((id -= 9) < 9)
    {
        suit = static_cast<ETileSuit>(3);
    }
    else if ((id -= 9) < 9)
    {
        suit = static_cast<ETileSuit>(2);
    }
    else if ((id -= 9) < 4)
    {
        suit = static_cast<ETileSuit>(5);
    }
    else if ((id -= 4) < 3)
    {
        suit = static_cast<ETileSuit>(4);
    }
    else if ((id -= 3) < 4)
    {
        suit = static_cast<ETileSuit>(6);
    }
    else if ((id -= 4) < 4)
    {
        suit = static_cast<ETileSuit>(7);
    }
    else
    {
        StrErrCat(Str(L"Unknown tile ") + Str(L"'") + ToString(id) + Str(L"'"), 0x100000, true);
        return;
    }
    number = id + 1;
}
// FUNCTION: MAHJONG 0x01020363
TileInfo::TileInfo(int id)
{
    setFromId(id);
}

// FUNCTION: MAHJONG 0x0102037a
void TileInfo::initCachedTiles()
{
    for (int i = 0; i < 42; ++i)
        _cachedTiles[i] = TileInfo(i);
    _cachedTilesInit = true;
}

// FUNCTION: MAHJONG 0x010203ad
ETileSuit TileInfo::GetSuitFromId(int id)
{
    if (!_cachedTilesInit)
        initCachedTiles();
    return _cachedTiles[id].suit;
}

// FUNCTION: MAHJONG 0x010203ce
int TileInfo::GetNumberFromId(int id)
{
    if (!_cachedTilesInit)
        initCachedTiles();
    return _cachedTiles[id].number;
}

// FUNCTION: MAHJONG 0x010203ef
Str __stdcall TileInfo::IdToDescriptiveString(int id)
{
    ETileSuit suit = GetSuitFromId(id);
    int number = GetNumberFromId(id);
    Str result = SuitToDescriptiveString(suit);
    switch (suit)
    {
    case TileSuitCharacter:
    case TileSuitBall:
    case TileSuitBamboo:
        result += L" ";
        result += ToString(number);
        break;
    case TileSuitDragon:
        result = DragonToDescriptiveString(number);
        break;
    case TileSuitWind:
        result = WindToDescriptiveString(number);
        break;
    case TileSuitSeason:
        result = SeasonToDescriptiveString(number);
        break;
    case TileSuitFlower:
        result = FlowerToDescriptiveString(number);
        break;
    default:
        result += L"?";
        break;
    }
    return result;
}

// FUNCTION: MAHJONG 0x01022cdb
Str __stdcall DragonToDescriptiveString(int number)
{
    wchar_t* text = 0;
    if (GameSolitaire::G->m_options.tileAppearance == 2)
    {
        switch (number)
        {
        case 1:
            text = LocalizeMessage(L"|53665|Fish|Blue Fish // Blue Fish");
            break;
        case 2:
            text = LocalizeMessage(L"|48283|Fish|Pink Fish // Pink Fish");
            break;
        case 3:
            text = LocalizeMessage(L"|52484|Fish|Yellow Fish // Yellow Fish");
            break;
        default:
            return Str(L"?");
        }
    }
    else
    {
        switch (number)
        {
        case 1:
            text = LocalizeMessage(L"|56731|Dragon|Green Dragon // Green Dragon");
            break;
        case 2:
            text = LocalizeMessage(L"|60295|Dragon|Red Dragon // Red Dragon");
            break;
        case 3:
            text = LocalizeMessage(L"|63145|Dragon|White Dragon // White Dragon");
            break;
        default:
            return Str(L"?");
        }
    }
    if (!text)
        return Str(L"");
    Str result(text);
    LocalFree(text);
    return result;
}

// FUNCTION: MAHJONG 0x01022d8f
Str __stdcall WindToDescriptiveString(int number)
{
    wchar_t* text = 0;
    switch (number)
    {
    case 1:
        text = LocalizeMessage(L"|56208|Wind|Wind East // Wind East");
        break;
    case 2:
        text = LocalizeMessage(L"|55831|Wind|Wind South // Wind South");
        break;
    case 3:
        text = LocalizeMessage(L"|59190|Wind|Wind West // Wind West");
        break;
    case 4:
        text = LocalizeMessage(L"|42461|Wind|Wind North // Wind North");
        break;
    default:
        return Str(L"?");
    }
    if (!text)
        return Str(L"");
    Str result(text);
    LocalFree(text);
    return result;
}

// FUNCTION: MAHJONG 0x01022e24
Str __stdcall SeasonToDescriptiveString(int number)
{
    wchar_t* text = 0;
    switch (number)
    {
    case 1:
        text = LocalizeMessage(L"|51176|Season|Season Spring // Season Spring");
        break;
    case 2:
        text = LocalizeMessage(L"|51658|Season|Season Summer // Season Summer");
        break;
    case 3:
        text = LocalizeMessage(L"|56984|Season|Season Winter // Season Winter");
        break;
    case 4:
        text = LocalizeMessage(L"|55212|Season|Season Autumn // Season Autumn");
        break;
    default:
        return Str(L"?");
    }
    if (!text)
        return Str(L"");
    Str result(text);
    LocalFree(text);
    return result;
}

// FUNCTION: MAHJONG 0x01022eb9
Str __stdcall FlowerToDescriptiveString(int number)
{
    wchar_t* text = 0;
    switch (number)
    {
    case 1:
        text = LocalizeMessage(L"|42430|Flower|Plum // Plum");
        break;
    case 2:
        text = LocalizeMessage(L"|41884|Flower|Orchid // Orchid");
        break;
    case 3:
        text = LocalizeMessage(L"|60769|Flower|Chrysanthemum // Chrysanthemum");
        break;
    case 4:
        text = LocalizeMessage(L"|65479|Flower|Bamboo // Bamboo");
        break;
    default:
        return Str(L"?");
    }
    if (!text)
        return Str(L"");
    Str result(text);
    LocalFree(text);
    return result;
}

// FUNCTION: MAHJONG 0x01022f4e
Str __stdcall ToString(int value)
{
    Str result(L"");
    result.Format(L"%d", value);
    return result;
}

// FUNCTION: MAHJONG 0x01022f98
int __stdcall GetRandom(int min, int max)
{
    float count = static_cast<float>(max - min + 1);
    float value = rand() / 32767.0 * count;
    value = _floorf(value);
    int result = min + static_cast<int>(value);
    if (result > max)
        return max;
    if (result < min)
        return min;
    return result;
}

// FUNCTION: MAHJONG 0x01022feb
void __stdcall SetRandomSeed(int seed)
{
    srand(seed);
    g_randomSeed = seed;
}

// FUNCTION: MAHJONG 0x01023007
void __stdcall StrErr(Str message, int level, bool fatal)
{
    Str text = L"!!! " + message;
    Log(static_cast<unsigned int>(level | 0x20000), text.text);
}

// FUNCTION: MAHJONG 0x01023060
void __stdcall StrErr(Str message, bool fatal)
{
    StrErr(message, 0x30000, fatal);
}
