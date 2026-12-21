#include "ai.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0102c5a6
unsigned __int64 AI::Hash::GenerateKey()
{
    unsigned __int64 a = DXUTGetRandom();
    unsigned __int64 b = DXUTGetRandom();
    unsigned __int64 c = DXUTGetRandom();
    unsigned __int64 d = DXUTGetRandom();
    unsigned __int64 e = DXUTGetRandom();
    return a ^ ((b ^ ((c ^ ((d ^ (e << 15)) << 15)) << 15)) << 15);
}

// FUNCTION: CHESS 0x0102c61a
void AI::Hash::ResetHash()
{
    currentHash = 0;
}

// FUNCTION: CHESS 0x0102c629
void AI::Hash::InitHash()
{
    for (int side = 0; side < 3; ++side)
        for (int type = 0; type < 7; ++type)
            for (int square = 0; square < 128; ++square)
                pieceKeys[side][type][square] = GenerateKey();
    turnKey = GenerateKey();
}

// FUNCTION: CHESS 0x0102c67e
void AI::Hash::FlipPiece(int side, int pieceType, int square)
{
    if (static_cast<unsigned int>(side) <= 1 && static_cast<unsigned int>(pieceType - 1) <= 5 &&
        static_cast<unsigned int>(square) <= 0x7f)
        currentHash ^= pieceKeys[side + 1][pieceType][square];
}

// FUNCTION: CHESS 0x0102c6c0
void AI::Hash::FlipTurn()
{
    currentHash ^= turnKey;
}

// FUNCTION: CHESS 0x0102c6d8
AI::Hash::Hash()
{
    currentHash = 0;
    InitHash();
}
