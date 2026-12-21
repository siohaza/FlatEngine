#include "tilegrid.h"
#include "solitairetileinfo.h"

// FUNCTION: MAHJONG 0x0101b57f
SolitaireTileInfo* TileGrid::GetTopTileAtXY(int x, int y)
{
    for (int z = 9; z >= 0; --z)
    {
        SolitaireTileInfo* tile = GetTileFromXYZ(x, y, z);
        if (tile && !tile->removed)
            return tile;
    }
    return 0;
}

// FUNCTION: MAHJONG 0x0101c5ad
bool TileGrid::IsCompletelyCovered(SolitaireTileInfo* tile)
{
    if (!tile || tile->removed)
        return true;
    if (tile->zPos >= 9)
        return false;
    int y = tile->yPos;
    int x = tile->xPos;
    unsigned int z = tile->zPos + 1;
    SolitaireTileInfo* t = GetTileFromXYZ(x, y, z);
    if (!t || t->removed || !t->m_assigned)
        return false;
    t = GetTileFromXYZ(x + 1, y, z);
    if (!t || t->removed || !t->m_assigned)
        return false;
    t = GetTileFromXYZ(x, y + 1, z);
    if (!t || t->removed || !t->m_assigned)
        return false;
    t = GetTileFromXYZ(x + 1, y + 1, z);
    if (!t || t->removed || !t->m_assigned)
        return false;
    return true;
}

// FUNCTION: MAHJONG 0x0101c65c
bool TileGrid::HasLowerRightNeighbor(SolitaireTileInfo* tile)
{
    if (!tile || tile->removed)
        return false;
    unsigned int x = tile->xPos;
    if (x >= 0x22)
        return false;
    int z = static_cast<int>(tile->zPos) - 1;
    bool right = false;
    bool upper = false;
    if (z >= 0)
    {
        int y = tile->yPos;
        int nextX = x + 2;
        do
        {
            SolitaireTileInfo* t1 = GetTileFromXYZ(nextX, y, z);
            if (t1 && !t1->removed && t1->m_assigned)
                right = true;
            SolitaireTileInfo* t2 = GetTileFromXYZ(nextX, y + 1, z);
            if (t2 && !t2->removed && t2->m_assigned)
                upper = true;
        } while (--z >= 0);
    }
    return right && upper;
}
