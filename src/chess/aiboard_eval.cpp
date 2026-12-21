#include "aiboard.h"
#include "aiboard_tables.h"

// FUNCTION: CHESS 0x0102bfcd
int AI::Board::EvaluatePosition()
{
    int sideSign = 1 - 2 * m_side;
    int oppSign = 1 - 2 * (m_side ^ 1);
    int pawns1[8] = {0};
    int pawns0[8] = {0};
    int score = 0;
    int bishops0 = 0;
    int bishops1 = 0;
    int pieces0 = 0;
    int pieces1 = 0;

    for (int i = 0; i < 128; ++i)
    {
        int pieceType = m_pieceType[i];
        if (!pieceType)
            continue;
        int pieceSide = m_pieceSide[i];
        if (pieceSide == 0)
            ++pieces0;
        int tableIndex = i;
        if (pieceSide == 1)
        {
            ++pieces1;
            tableIndex = kMirrorSquare[tableIndex];
        }
        if (tableIndex > 0x7F)
            continue;
        int relativeSide = pieceSide ^ m_side;
        int sign = 1 - 2 * relativeSide;
        score += sign * kPieceValue[pieceType];
        switch (pieceType)
        {
        case 1:
            score += sign * kPawnPosition[tableIndex];
            if (pieceSide == 1)
                ++pawns1[i % 8];
            else
                ++pawns0[i % 8];
            break;
        case 2:
            score += sign * kKnightPosition[tableIndex];
            break;
        case 3:
            if (pieceSide == 1)
                ++bishops1;
            else
                ++bishops0;
            score += sign * kBishopPosition[tableIndex];
            break;
        case 4:
        {
            bool otherPiece = false;
            int file = i % 16;
            for (int rank = 0; rank < 8; ++rank)
            {
                int square = file + rank * 16;
                if (square != i && m_pieceType[square] != 0)
                    otherPiece = true;
            }
            score += sign * (otherPiece ? 5 : 10);
            break;
        }
        case 5:
            break;
        case 6:
            if (m_inEndgame)
                score += sign * kKingEndPosition[tableIndex];
            else
                score += sign * kKingMidPosition[tableIndex];
            break;
        }
    }

    if (m_castleStatus & 1)
        score += 10 * sideSign;
    if (m_castleStatus & 2)
        score += 10 * sideSign;
    if (m_castleStatus & 4)
        score += 10 * oppSign;
    if (m_castleStatus & 8)
        score += 10 * oppSign;

    if (!m_inEndgame)
    {
        int blackKing = m_kingSquare[1];
        if (blackKing == 0)
        {
            if (m_pieceType[16] == 1)
            {
                score += 12 * oppSign;
            }
            else
            {
                if (m_pieceType[1] == 1)
                    score += 6 * oppSign;
                if (m_pieceType[1] != 0)
                    score += -8 * oppSign;
            }
        }
        else if (blackKing > 0)
        {
            if (blackKing <= 2 || (blackKing > 4 && blackKing <= 6))
            {
                if (m_pieceType[blackKing + 16] == 1)
                    score += 12 * oppSign;
                if (m_pieceType[blackKing + 15] == 1 || m_pieceType[blackKing + 17] == 1)
                    score += 6 * oppSign;
                if (m_pieceType[blackKing - 1] != 0)
                    score += -8 * oppSign;
                if (m_pieceType[blackKing + 1] != 0)
                    score += -8 * oppSign;
            }
            else if (blackKing == 7)
            {
                if (m_pieceType[22] == 1)
                    score += 6 * oppSign;
                if (m_pieceType[23] == 1)
                    score += 12 * oppSign;
                if (m_pieceType[6] != 0)
                    score += -8 * oppSign;
            }
        }

        int whiteKing = m_kingSquare[0];
        if (whiteKing == 112)
        {
            if (m_pieceType[96] == 1)
            {
                score += 12 * sideSign;
            }
            else if (m_pieceType[97] == 1)
            {
                score += 6 * sideSign;
            }
            if (m_pieceType[113] != 0)
                score += -8 * sideSign;
        }
        else if (whiteKing > 112)
        {
            if (whiteKing <= 114 || (whiteKing > 116 && whiteKing <= 118))
            {
                if (m_pieceType[whiteKing - 16] == 1)
                    score += 12 * sideSign;
                if (m_pieceType[whiteKing - 15] == 1 || m_pieceType[whiteKing - 17] == 1)
                    score += 6 * sideSign;
                if (m_pieceType[whiteKing - 1] != 0)
                    score += -8 * sideSign;
                if (m_pieceType[whiteKing + 1] != 0)
                    score += -8 * sideSign;
            }
            else if (whiteKing == 119)
            {
                if (m_pieceType[102] == 1)
                    score += 6 * sideSign;
                if (m_pieceType[103] == 1)
                    score += 12 * sideSign;
                if (m_pieceType[118] != 0)
                    score += -8 * sideSign;
            }
        }
    }

    if (pieces1 == 1 || pieces0 == 1)
    {
        int king0 = m_kingSquare[0];
        int king1 = m_kingSquare[1];
        int dx = abs((king0 % 16) - (king1 % 16));
        int dy = abs((king0 >> 4) - (king1 >> 4));
        if (pieces1 == 1)
            score += 10 * oppSign * (dx + dy);
        else if (pieces0 == 1)
            score += 10 * sideSign * (dx + dy);
    }
    if (bishops1 == 2)
        score += 50 * oppSign;
    if (bishops0 == 2)
        score += 50 * sideSign;

    for (int i = 0; i < 8; ++i)
    {
        int count0 = pawns0[i];
        if (count0 > 0)
            score += -6 * sideSign * (count0 - 1) * (count0 - 1);
        int count1 = pawns1[i];
        if (count1 > 0)
            score += -6 * oppSign * (count1 - 1) * (count1 - 1);
        int ownAdjacent0 = 0;
        int enemyNearby0 = 0;
        if (count0 > 0)
        {
            if (i > 0)
                ownAdjacent0 = pawns0[i - 1] > 0;
            if (i < 6 && pawns0[i + 1] > 0)
                ++ownAdjacent0;
            if (count1 > 0)
                enemyNearby0 = 1;
            if (i > 0 && pawns1[i - 1] > 0)
                ++enemyNearby0;
            if (i < 6 && pawns1[i + 1] > 0)
                ++enemyNearby0;
            if (!ownAdjacent0)
                score += -8 * sideSign;
            if (!enemyNearby0)
                score += 6 * sideSign;
        }
        int ownAdjacent1 = 0;
        int enemyNearby1 = 0;
        if (count1 > 0)
        {
            if (i > 0)
                ownAdjacent1 = pawns1[i - 1] > 0;
            if (i < 6 && pawns1[i + 1] > 0)
                ++ownAdjacent1;
            if (pawns0[i] > 0)
                enemyNearby1 = 1;
            if (i > 0 && pawns0[i - 1] > 0)
                ++enemyNearby1;
            if (i < 6 && pawns0[i + 1] > 0)
                ++enemyNearby1;
            if (!ownAdjacent1)
                score += -8 * oppSign;
            if (!enemyNearby1)
                score += 6 * oppSign;
        }
    }

    int hash = static_cast<int>(m_hash->currentHash & 0xFFFFFFFF);
    if (m_evalNoise <= 0 || pieces1 <= 2 || pieces0 <= 2)
        score += 1 - hash % 2;
    else
        score += hash % (2 * m_evalNoise) - m_evalNoise;
    return score;
}
