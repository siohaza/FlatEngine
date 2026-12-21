#include "tilegrid.h"
#include "../runtime/oberlib/str_ops.h"
#include "gamesolitaire.h"
#include "solitairetileinfo.h"
#include "tileinfo.h"
#include "../purbleplace/nodebase.h"
#include "support.h"
#include <windows.h>
#undef PlaySound
#include <stdlib.h>
#include <math.h>
#include "../purbleplace/widgets.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/engine.h"
#include "tilesolver.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"
#include "../purbleplace/state.h"
#include "../purbleplace/widgets.h"

Str __stdcall ToString(int value);
wchar_t* LocalizeMessage(const wchar_t* source, ...);
#include "../runtime/oberlib/logging.h"

extern Str g_backgroundModes[5];

extern HWND g_hWnd;
extern "C" float __stdcall _floorf(float value);
int __stdcall GetRandom(int min, int max);
bool __stdcall Engine_IsMediaCenter();
void __stdcall Engine_RegisterSecondTimer(void(__stdcall*)());

// FUNCTION: MAHJONG 0x010164e8
void TileGrid::ClearSelectedTile()
{
    unsigned int selected = m_selectedTile;
    if (selected != static_cast<unsigned int>(-1))
    {
        m_selectedTile = static_cast<unsigned int>(-1);
        m_modified = true;
        UpdateTile(selected);
    }
}

// FUNCTION: MAHJONG 0x01017097
void TileGrid::SelectFirstAvailableTile()
{
    m_hoveredTile = 0;
    if (m_availableMatches.count > 0)
        g_pUserInterface->SetFocus(m_tiles.data[m_availableMatches.data[0]->tile1]->m_mainSprite);
}

// FUNCTION: MAHJONG 0x0101b0e6
void TileGrid::CacheSounds()
{
    if (GameSolitaire::G->m_options.effectiveSound)
    {
        if (GameSolitaire::G->m_options.tileAppearance == 2)
        {
            GameAudio::Pin(3);
            GameAudio::Pin(4);
            GameAudio::Unpin(2);
            GameAudio::Unpin(1);
        }
        else
        {
            GameAudio::Pin(2);
            GameAudio::Pin(1);
            GameAudio::Unpin(3);
            GameAudio::Unpin(4);
        }
        GameAudio::Pin(0);
        GameAudio::Pin(6);
        GameAudio::Pin(7);
        GameAudio::Pin(10);
        if (GameSolitaire::G->m_state)
            GameAudio::Unpin(5);
        else
            GameAudio::Pin(5);
    }
    else
    {
        GameAudio::Unpin(2);
        GameAudio::Unpin(1);
        GameAudio::Unpin(3);
        GameAudio::Unpin(4);
        GameAudio::Unpin(5);
    }
}

// FUNCTION: MAHJONG 0x0101b17f
int TileGrid::GetScore() const
{
    return m_score - m_undoCount;
}

// FUNCTION: MAHJONG 0x0101b18c
void TileGrid::IncrementTimeElapsed(float elapsed)
{
    if (!m_timerStopped)
        m_elapsed += elapsed;
    InvalidateRect(g_hWnd, 0, 0);
}

// FUNCTION: MAHJONG 0x0101b1ba
void TileGrid::TakeHintPenalty()
{
    if (!m_timerStopped)
        m_elapsed += 20.0;
}

// FUNCTION: MAHJONG 0x0101b1d4
void TileGrid::GeneratePurtyBrownBorder(NodeBase* parent)
{
    NodeBase* sprites[16];
    int parentWidth = parent->width;
    int parentHeight = parent->height;
    for (unsigned int i = 0; i < 16; ++i)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(NodeBase::Create(L"UI\\Board\\BorderSprite.xml", parent));
        sprites[i] = sprite;
        sprite->SetCurrentFrame(i);
        sprite->animating = false;
    }

    NodeBase* first = sprites[0];
    int spriteWidth = first->width;
    int spriteHeight = first->height;
    int x = spriteWidth;
    int maxX = parentWidth - spriteWidth;
    if (x < maxX)
    {
        int y = -spriteHeight;
        int edgeY = parentHeight;
        do
        {
            NodeSprite* top = (static_cast<NodeSprite*>(sprites[2]))->Copy();
            top->SetPosition(x, top->y);
            top->SetPosition(top->x, y);
            NodeSprite* bottom = (static_cast<NodeSprite*>(sprites[10]))->Copy();
            bottom->SetPosition(x, bottom->y);
            bottom->SetPosition(bottom->x, edgeY);
            x += spriteWidth;
        } while (x < maxX);
    }

    x = spriteHeight;
    int maxY = parentHeight - spriteHeight;
    if (x < maxY)
    {
        int edgeX = -spriteWidth;
        do
        {
            NodeSprite* left = (static_cast<NodeSprite*>(sprites[6]))->Copy();
            left->SetPosition(parentWidth, left->y);
            left->SetPosition(left->x, x);
            NodeSprite* right = (static_cast<NodeSprite*>(sprites[14]))->Copy();
            right->SetPosition(edgeX, right->y);
            right->SetPosition(right->x, x);
            x += spriteHeight;
        } while (x < maxY);
    }

    int negativeWidth = -spriteWidth;
    int negativeHeight = -spriteHeight;
    int nearRight = parentWidth - spriteWidth;
    int nearBottom = parentHeight - spriteHeight;
    NodeBase* s15 = sprites[15];
    s15->SetPosition(negativeWidth, s15->y);
    s15->SetPosition(s15->x, 0);
    NodeBase* s0 = sprites[0];
    s0->SetPosition(negativeWidth, s0->y);
    s0->SetPosition(s0->x, negativeHeight);
    NodeBase* s1 = sprites[1];
    s1->SetPosition(0, s1->y);
    s1->SetPosition(s1->x, negativeHeight);
    NodeBase* s3 = sprites[3];
    s3->SetPosition(nearRight, s3->y);
    s3->SetPosition(s3->x, negativeHeight);
    NodeBase* s4 = sprites[4];
    s4->SetPosition(parentWidth, s4->y);
    s4->SetPosition(s4->x, negativeHeight);
    NodeBase* s5 = sprites[5];
    s5->SetPosition(parentWidth, s5->y);
    s5->SetPosition(s5->x, 0);
    NodeBase* s7 = sprites[7];
    s7->SetPosition(parentWidth, s7->y);
    s7->SetPosition(s7->x, nearBottom);
    NodeBase* s8 = sprites[8];
    s8->SetPosition(parentWidth, s8->y);
    s8->SetPosition(s8->x, parentHeight);
    NodeBase* s9 = sprites[9];
    s9->SetPosition(nearRight, s9->y);
    s9->SetPosition(s9->x, parentHeight);
    NodeBase* s11 = sprites[11];
    s11->SetPosition(0, s11->y);
    s11->SetPosition(s11->x, parentHeight);
    NodeBase* s12 = sprites[12];
    s12->SetPosition(negativeWidth, s12->y);
    s12->SetPosition(s12->x, parentHeight);
    NodeBase* s13 = sprites[13];
    s13->SetPosition(negativeWidth, s13->y);
    s13->SetPosition(s13->x, nearBottom);

    for (unsigned int i = 0; i < 16; ++i)
    {
        if (sprites[i])
        {
            sprites[i]->DeleteSelf();
            sprites[i] = 0;
        }
    }
}

// FUNCTION: MAHJONG 0x0101b52d
SolitaireTileInfo* TileGrid::GetTileFromXYZ(int x, int y, int z)
{
    if (x >= 36 || y >= 30 || z >= 10 || x < 0 || y < 0 || z < 0)
        return 0;
    int index = m_tileIndices[x][y][z];
    if (index == -1)
        return 0;
    return m_tiles.data[index];
}

// FUNCTION: MAHJONG 0x0101b8a4
TileGrid::TileGrid()
    : m_hintVisible(false), m_hintIndex(0), m_noPartnerHint(false), m_hintTileIndex(0), m_effectsEnabled(true),
      m_animationMgr(), m_won(false), m_lost(false), m_backgroundNode(0), m_skipAnimationNode(0), m_selectedTile(-1),
      m_tilesRemaining(0), m_score(0), m_undoCount(0), m_elapsed(0.0f), m_autoSolveDelay(0.0f), m_timerStopped(false),
      m_newGameButton(0), m_exitGameButton(0), m_newGameLabel(0), m_exitGameLabel(0), m_hoveredTile(0),
      m_modified(false), m_timerEnabled(false), m_autoFinishTipShown(false), m_autoSolveAttempted(false)
{
}

// FUNCTION: MAHJONG 0x0101ba04
void TileGrid::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"TileGrid", true);
    xml->ToXML(m_tiles, L"TileArray");
    xml->WriteStartTag(L"TileGrid", false);
    for (unsigned int i = 0; i < 36; ++i)
    {
        for (unsigned int j = 0; j < 30; ++j)
        {
            for (unsigned int k = 0; k < 10; ++k)
            {
                if (i == 35 && j == 29 && k == 9)
                {
                    xml->WriteInt(m_tileIndices[i][j][k]);
                }
                else
                {
                    xml->WriteInt(m_tileIndices[i][j][k]);
                    xml->WriteStr(L",");
                }
            }
        }
    }
    xml->WriteEndTag(L"TileGrid", false);
    xml->ToXML(static_cast<unsigned int>(m_selectedTile), L"SelectedTile");
    xml->ToXML(static_cast<unsigned int>(m_tilesRemaining), L"TileRemaining");
    xml->ToXML(m_elapsed, L"Time");
    xml->ToXML(static_cast<unsigned int>(m_score), L"Score");
    xml->ToXML(static_cast<unsigned int>(m_undoCount), L"NumUndos");
    xml->WriteEndTag(L"TileGrid", true);
}

// FUNCTION: MAHJONG 0x0101bb29
bool TileGrid::Load(const XmlNode* node, NodeBase* parent)
{
    CleanUp();
    if (!UICanvas::Load(node, parent))
        return false;

    Str animationPath(L"UI/Board/animations/tileAlphaAnimDefine.xml");
    m_tileAlphaAnimation = ResourceAnimation::Create(animationPath.text, animationPath.length + 1);
    animationPath = L"UI/Board/animations/tileHideDelayDefine.xml";
    m_tileHideDelayAnimation = ResourceAnimation::Create(animationPath.text, animationPath.length + 1);

    if (m_newGameLabel)
    {
        m_newGameLabel->DeleteSelf();
        m_newGameLabel = 0;
    }
    if (m_newGameButton)
    {
        m_newGameButton->DeleteSelf();
        m_newGameButton = 0;
    }
    if (m_exitGameLabel)
    {
        m_exitGameLabel->DeleteSelf();
        m_exitGameLabel = 0;
    }
    if (m_exitGameButton)
    {
        m_exitGameButton->DeleteSelf();
        m_exitGameButton = 0;
    }
    if (m_skipAnimationNode)
    {
        m_skipAnimationNode->DeleteSelf();
        m_skipAnimationNode = 0;
    }

    m_skipAnimationNode = NodeBase::CreateFromType(L"Base", parent, true);
    m_skipAnimationNode->SetAccessName(L"|51056|Accessibility|Skip Animation");
    m_skipAnimationNode->SetAccessDefaultAction(L"|50769|Accessibility|Press");
    m_skipAnimationNode->SetAccessRole(0x2bu);
    m_skipAnimationNode->SetAccessDescription(L"|43572|Accessibility|Cancels current animation");
    m_skipAnimationNode->SetAccessible(true, 0x2bu);
    m_skipAnimationNode->AddListener(this);
    CacheSounds();

    if (Engine_IsMediaCenter() == true)
    {
        m_newGameLabel = NodeBase::Create(L"UI/Board/NewGameLabel.xml", parent);
        m_newGameLabel->hitTestEnabled = false;
        m_newGameButton = NodeBase::Create(L"UI/Board/NewGameButton.xml", parent);
        if (!IsRTL())
        {
            m_newGameButton->SetPosition(0, m_newGameButton->y);
            m_newGameLabel->SetPosition(0, m_newGameLabel->y);
        }
        else
        {
            m_newGameButton->SetPosition(800 - m_newGameButton->width, m_newGameButton->y);
            m_newGameLabel->SetPosition(800 - m_newGameButton->width, m_newGameLabel->y);
        }
        m_newGameButton->SetPosition(m_newGameButton->x, -51);
        (static_cast<NodeSprite*>(m_newGameButton))->ForceLoadResources(true);

        m_exitGameLabel = NodeBase::Create(L"UI/Board/ExitGameLabel.xml", parent);
        m_exitGameLabel->hitTestEnabled = false;
        m_exitGameButton = NodeBase::Create(L"UI/Board/ExitGameButton.xml", parent);
        if (!IsRTL())
        {
            m_exitGameButton->SetPosition(m_newGameButton->width, m_exitGameButton->y);
            m_exitGameLabel->SetPosition(m_newGameButton->width, m_exitGameLabel->y);
        }
        else
        {
            m_exitGameButton->SetPosition(800 - m_exitGameButton->width - m_newGameButton->width, m_exitGameButton->y);
            m_exitGameLabel->SetPosition(800 - m_exitGameButton->width - m_newGameButton->width, m_exitGameLabel->y);
        }
        m_exitGameButton->SetPosition(m_exitGameButton->x, -51);
        m_newGameButton->AddListener(this);
        m_newGameButton->handlesDirectionalFocus = true;
        m_exitGameButton->AddListener(this);
        m_exitGameButton->handlesDirectionalFocus = true;
    }
    return true;
}

// FUNCTION: MAHJONG 0x0101bdd6
int TileGrid::AssignPickPlayableTile()
{
    Array<int> positions;
    Array<int> shuffled;
    for (unsigned int i = 0; i < m_playableIndices.count; ++i)
        positions.Add(i);
    while (positions.count > 0)
    {
        int pos = GetRandom(0, positions.count - 1);
        shuffled.Add(positions.data[pos]);
        positions.Remove(pos);
    }
    for (unsigned int i = 0; i < shuffled.count; ++i)
    {
        int pos = shuffled.data[i];
        if (pos < static_cast<int>(m_playableIndices.count))
        {
            int tileIndex = m_playableIndices.data[pos];
            SolitaireTileInfo* tile = m_tiles.data[tileIndex];
            tile->m_playable = false;
            m_playableIndices.Remove(pos);
            return tile->index;
        }
    }
    return -1;
}

// FUNCTION: MAHJONG 0x0101beae
void TileGrid::AssignAddTileToPlayable(int tileIndex)
{
    m_playableIndices.Add(tileIndex);
    m_tiles.data[tileIndex]->m_playable = true;
}

// FUNCTION: MAHJONG 0x0101bed9
void TileGrid::AssignAllTilesInLayerToPlayable(unsigned int layer)
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        if (!tile->m_assigned && !tile->m_playable && layer == tile->zPos)
            AssignAddTileToPlayable(tile->index);
    }
}

// FUNCTION: MAHJONG 0x0101bf22
void TileGrid::UpdateAccessibility()
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
        m_tiles.data[i]->UpdateAccessibility();
}

// FUNCTION: MAHJONG 0x0101bf4c
void TileGrid::UpdateStatusBar(bool force)
{
    if (GameSolitaire::G && !Engine_IsMediaCenter())
    {
        if (GameSolitaire::G->m_state &&
            (m_availableMatches.count || (m_tilesRemaining != 144 && (m_tilesRemaining || m_score))))
        {
            wchar_t* timeText = LocalizeMessage(L"|53625|StatusBar|Time: %1!d! ", static_cast<int>(_floorf(m_elapsed)));
            if (!m_statusTimeText.length || !m_statusTimeText.Equals(Str(timeText)))
            {
                Engine_SetStatusBarText(4, timeText);
                m_statusTimeText = timeText;
            }
            LocalFree(timeText);

            wchar_t* matchesText =
                LocalizeMessage(L"|44945|StatusBar|Available Matches: %1!d! ", m_availableMatches.count);
            if (!m_statusMatchesText.length || !m_statusMatchesText.Equals(Str(matchesText)))
            {
                if (force || m_availableMatches.count > 5)
                    Engine_SetStatusBarText(1, matchesText);
                else
                    Engine_SetStatusBarText(0x301, matchesText);
                m_statusMatchesText = matchesText;
            }
            LocalFree(matchesText);

            wchar_t* tilesText = LocalizeMessage(L"|63017|StatusBar|Tiles Remaining: %1!d! ", m_tilesRemaining);
            if (!m_statusTilesText.length || !m_statusTilesText.Equals(Str(tilesText)))
            {
                Engine_SetStatusBarText(2, tilesText);
                m_statusTilesText = tilesText;
            }
            LocalFree(tilesText);

            wchar_t* scoreText = LocalizeMessage(L"|56557|StatusBar|Score: %1!d! ", m_score - m_undoCount);
            if (!m_statusScoreText.length || !m_statusScoreText.Equals(Str(scoreText)))
            {
                if (force)
                    Engine_SetStatusBarText(3, scoreText);
                else
                    Engine_SetStatusBarText(0x303, scoreText);
                m_statusScoreText = scoreText;
            }
            LocalFree(scoreText);
        }
        else
        {
            Engine_SetStatusBarText(1, L"");
            Engine_SetStatusBarText(2, L"");
            Engine_SetStatusBarText(3, L"");
            Engine_SetStatusBarText(4, L"");
            m_statusTimeText = L"";
            m_statusMatchesText = L"";
            m_statusTilesText = L"";
            m_statusScoreText = L"";
        }
    }
}

// FUNCTION: MAHJONG 0x0101c256
bool TileGrid::AssignPlaceTile()
{
    if (m_playableIndices.count >= 2 && m_firstFaces.count > 0 && m_secondFaces.count > 0)
    {
        int tileA = AssignPickPlayableTile();
        int tileB = AssignPickPlayableTile();
        int index = GetRandom(0, m_firstFaces.count - 1);
        m_tiles.data[tileA]->id = m_firstFaces.data[index];
        m_tiles.data[tileB]->id = m_secondFaces.data[index];
        m_tiles.data[tileB]->m_assigned = true;
        m_tiles.data[tileA]->m_assigned = true;
        m_firstFaces.Remove(index);
        m_secondFaces.Remove(index);
        for (unsigned int i = 0; i < 10; ++i)
        {
            if (m_playableIndices.count >= 2)
                break;
            AssignAllTilesInLayerToPlayable(i);
        }
        return true;
    }
    return false;
}

// FUNCTION: MAHJONG 0x0101c346
int __cdecl TileGrid::SortByXAndY(const void* first, const void* second)
{
    SolitaireTileInfo* tileA = *static_cast<SolitaireTileInfo* const*>(first);
    SolitaireTileInfo* tileB = *static_cast<SolitaireTileInfo* const*>(second);
    if (static_cast<double>(abs(tileA->index - tileB->index)) / static_cast<double>(tileA->yPos) <=
        static_cast<double>(abs(static_cast<int>(tileA->xPos) - static_cast<int>(tileB->xPos))) /
            static_cast<double>(tileA->zPos))
    {
        if (tileA->xPos < tileB->xPos)
            return -1;
        if (tileA->xPos > tileB->xPos)
            return 1;
        if (tileA->index < tileB->index)
            return -1;
        if (tileA->index > tileB->index)
            return 1;
        return 0;
    }
    else
    {
        if (tileA->index < tileB->index)
            return -1;
        if (tileA->index > tileB->index)
            return 1;
        if (tileA->xPos < tileB->xPos)
            return -1;
        if (tileA->xPos > tileB->xPos)
            return 1;
        return 0;
    }
}

// FUNCTION: MAHJONG 0x0101c3de
bool TileGrid::CanUndo()
{
    return GameSolitaire::G->m_state && m_undoMatches.count > 0;
}

// FUNCTION: MAHJONG 0x0101c3f5
bool TileGrid::IsFree(SolitaireTileInfo* tile, EBlockType* blockType)
{
    if (!tile || tile->removed)
    {
        if (blockType)
            *blockType = BlockTypeInvalid;
        return false;
    }
    unsigned int z = tile->zPos;
    if (z < 9)
    {
        unsigned int y = tile->yPos;
        unsigned int x = tile->xPos;
        SolitaireTileInfo* t1 = GetTileFromXYZ(x, y, z + 1);
        if (t1 && !t1->removed && t1->m_assigned)
        {
            if (blockType)
                *blockType = BlockTypeCovered;
            return false;
        }
        t1 = GetTileFromXYZ(x + 1, y, z + 1);
        if (t1 && !t1->removed && t1->m_assigned)
        {
            if (blockType)
                *blockType = BlockTypeCovered;
            return false;
        }
        t1 = GetTileFromXYZ(x, y + 1, z + 1);
        if (t1 && !t1->removed && t1->m_assigned)
        {
            if (blockType)
                *blockType = BlockTypeCovered;
            return false;
        }
        t1 = GetTileFromXYZ(x + 1, y + 1, z + 1);
        if (t1 && !t1->removed && t1->m_assigned)
        {
            if (blockType)
                *blockType = BlockTypeCovered;
            return false;
        }
    }
    unsigned int x = tile->xPos;
    bool leftBlocked = false;
    bool rightBlocked = false;
    if (x != 0)
    {
        unsigned int y = tile->yPos;
        unsigned int z2 = tile->zPos;
        SolitaireTileInfo* t1 = GetTileFromXYZ(x - 1, y, z2);
        if (t1 && !t1->removed)
            leftBlocked = t1->m_assigned != 0;
        t1 = GetTileFromXYZ(x - 1, y + 1, z2);
        if (t1 && !t1->removed && t1->m_assigned)
            leftBlocked = true;
    }
    if (x < 35)
    {
        unsigned int y = tile->yPos;
        unsigned int z2 = tile->zPos;
        int nx = x + 2;
        SolitaireTileInfo* t1 = GetTileFromXYZ(nx, y, z2);
        if (t1 && !t1->removed && t1->m_assigned)
            rightBlocked = true;
        t1 = GetTileFromXYZ(nx, y + 1, z2);
        if (t1 && !t1->removed && t1->m_assigned)
            rightBlocked = true;
    }
    if (leftBlocked && rightBlocked)
    {
        if (blockType)
            *blockType = BlockTypeBlocked;
        return false;
    }
    if (blockType)
        *blockType = BlockTypeFree;
    return true;
}

// FUNCTION: MAHJONG 0x0101c6f8
void TileGrid::FindAvailableMatches(SolitaireTileInfo* tile, Array<int>& matches, Array<int>& processed)
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        if (processed.Find(i) == static_cast<unsigned int>(-1))
        {
            if (m_tiles.data[i] != tile)
            {
                if (IsFree(m_tiles.data[i], 0))
                {
                    if (tile->id == m_tiles.data[i]->id ||
                        (TileInfo::GetSuitFromId(tile->id) == 6 || TileInfo::GetSuitFromId(m_tiles.data[i]->id) == 7) &&
                            TileInfo::GetSuitFromId(tile->id) == TileInfo::GetSuitFromId(m_tiles.data[i]->id))
                    {
                        matches.Add(m_tiles.data[i]->index);
                    }
                }
            }
        }
    }
}

// FUNCTION: MAHJONG 0x0101c7d1
void TileGrid::PlayTileFlashAnimation(unsigned int index)
{
    SolitaireTileInfo* tile = m_tiles.data[index];
    NodeSprite* node = static_cast<NodeSprite*>(
        NodeBase::Create(L"UI/Board/animations/tileAlphaAnim.xml", tile->m_mainSprite->parent));
    node->MoveToFront();
    node->SetPosition(tile->m_mainSprite->x - 6, node->y);
    node->SetPosition(node->x, tile->m_mainSprite->y - 6);
    node->SetName(L"bad_match");
    node->SetVisible(true);
    node->animating = false;
    node->looping = false;
    node->hitTestEnabled = false;
    node->SetCurrentFrame(1);
    node->interactive = true;
    node->AddListener(this);
    node->SetMaterial(1);
    node->SetColor(0xFF0000);
    m_flashNodes.Add(node);
    unsigned int animation;
    if (GameSolitaire::G->m_options.effectiveAnimations)
        animation = node->AddAnimation(m_tileAlphaAnimation, false);
    else
        animation = node->AddAnimation(m_tileHideDelayAnimation, false);
    node->ResumeAnimation(animation);
}

// FUNCTION: MAHJONG 0x0101c8b0
unsigned int TileGrid::GetBlockingTileCount(unsigned int index)
{
    int count = 0;
    SolitaireTileInfo* tile = m_tiles.data[index];
    int x = tile->xPos;
    int y = tile->yPos;
    unsigned int z = tile->zPos;
    int xAfter = x + 2;
    if (!GetTileFromXYZ(xAfter, y, z))
        return 0;
    int xBefore = x - 1;
    if (!GetTileFromXYZ(xBefore, y, z))
        return 0;
    int currentY = y;
    for (int i = xBefore; i >= 0; i -= 2)
    {
        SolitaireTileInfo* t1 = GetTileFromXYZ(i, currentY, z);
        SolitaireTileInfo* t2 = GetTileFromXYZ(i, currentY + 1, z);
        bool open = true;
        if (t1 && t1->removed)
        {
            ++count;
            open = false;
        }
        if (t2 && t2 != t1 && t2->removed)
        {
            ++count;
            open = false;
        }
        if (open)
            i = -1;
        if (t1)
        {
            if (!t2)
                --currentY;
        }
        else if (t2)
        {
            currentY += 2;
        }
    }
    int currentX = xAfter;
    currentY = y;
    while (currentX < 36)
    {
        SolitaireTileInfo* t1 = GetTileFromXYZ(currentX, currentY, z);
        SolitaireTileInfo* t2 = GetTileFromXYZ(currentX, currentY + 1, z);
        bool open = true;
        if (t1 && t1->removed)
        {
            ++count;
            open = false;
        }
        if (t2 && t2 != t1 && t2->removed)
        {
            ++count;
            open = false;
        }
        if (open)
            currentX = 36;
        if (t1)
        {
            if (!t2)
            {
                --currentY;
                currentX += 2;
                continue;
            }
        }
        else if (!t2)
        {
            currentX += 2;
            continue;
        }
        else
        {
            currentY += 2;
        }
        currentX += 2;
    }
    for (int currentZ = z; ++currentZ < 10;)
    {
        SolitaireTileInfo* t1 = GetTileFromXYZ(x, y, currentZ);
        if ((t1 && t1->removed) || ((t1 = GetTileFromXYZ(x + 1, y, currentZ)) && t1->removed && t1->m_assigned) ||
            ((t1 = GetTileFromXYZ(x, y + 1, currentZ)) && t1->removed) ||
            ((t1 = GetTileFromXYZ(x + 1, y + 1, currentZ)) && t1->removed))
        {
            ++count;
        }
        else
        {
            currentZ = 10;
        }
    }
    return count;
}

// FUNCTION: MAHJONG 0x0101ca76
int TileGrid::ScoreMatch(SolitaireMatch* match)
{
    int blockingA = GetBlockingTileCount(match->tile1);
    int blockingB = GetBlockingTileCount(match->tile2);
    Log(0x40u, (L"Blocking tiles for tileA: " + ToString(blockingA)).text);
    Log(0x40u, (L"Blocking tiles for tileB: " + ToString(blockingB)).text);
    int baseScore = blockingB + blockingA + 2;
    SolitaireTileInfo* tileA = m_tiles.data[match->tile1];
    bool aborted = false;
    int suitA = TileInfo::GetSuitFromId(tileA->id);
    unsigned int basic = 0;
    unsigned int special = 0;
    int remaining = m_undoMatches.count;
    while (--remaining >= 0 && !aborted)
    {
        SolitaireMatch* previous = m_undoMatches.data[remaining];
        SolitaireTileInfo* prevTile = m_tiles.data[previous->tile1];
        if (!prevTile || !prevTile->removed)
        {
            aborted = true;
            continue;
        }
        int suit = TileInfo::GetSuitFromId(prevTile->id);
        if ((suitA == 5 && suit == 5) || ((suitA == 6 || suitA == 7) && (suit == 6 || suit == 7)))
        {
            ++special;
            Log(0x40u, L"Special Combo!");
        }
        else
        {
            if (tileA->id != prevTile->id)
            {
                aborted = true;
                continue;
            }
            ++basic;
            Log(0x40u, L"Basic Combo!");
        }
    }
    int multiplier = 1;
    if (special >= 3)
    {
        multiplier = 16;
    }
    else if (special >= 2)
    {
        multiplier = 8;
    }
    else if (special == 1)
    {
        multiplier = 4;
    }
    else if (basic > 0)
    {
        multiplier = 2;
    }
    if (multiplier > 1)
        Log(0x40u, (L"Combo Multiplier: " + ToString(multiplier)).text);
    int scoreChange = baseScore * multiplier;
    Log(0x40u, (L"Score Change: " + ToString(scoreChange)).text);
    m_score += scoreChange;
    UpdateStatusBar(false);
    return scoreChange;
}
// FUNCTION: MAHJONG 0x0101ccb3
bool TileGrid::IsTileMovementAnimating()
{
    return m_movementAnimations.count > 0;
}

// FUNCTION: MAHJONG 0x0101ccc0
void TileGrid::PositionOverlaysBasedOnMainTile(SolitaireTileInfo* tile)
{
    NodeSprite* main = tile->m_mainSprite;
    int x = main->x;
    int y = main->y;
    switch (GameSolitaire::G->m_options.tileAppearance)
    {
    case 0:
        tile->m_overSprite->SetPosition(x - 8, tile->m_overSprite->y);
        tile->m_overSprite->SetPosition(tile->m_overSprite->x, y - 8);
        tile->m_selectSprite->SetPosition(x - 7, tile->m_selectSprite->y);
        tile->m_selectSprite->SetPosition(tile->m_selectSprite->x, y - 6);
        tile->m_hintSprite->SetPosition(x - 7, tile->m_hintSprite->y);
        tile->m_hintSprite->SetPosition(tile->m_hintSprite->x, y - 6);
        break;
    case 1:
        tile->m_overSprite->SetPosition(x - 7, tile->m_overSprite->y);
        tile->m_overSprite->SetPosition(tile->m_overSprite->x, y - 7);
        tile->m_selectSprite->SetPosition(x - 7, tile->m_selectSprite->y);
        tile->m_selectSprite->SetPosition(tile->m_selectSprite->x, y - 5);
        tile->m_hintSprite->SetPosition(x - 7, tile->m_hintSprite->y);
        tile->m_hintSprite->SetPosition(tile->m_hintSprite->x, y - 6);
        break;
    case 2:
        tile->m_overSprite->SetPosition(x - 7, tile->m_overSprite->y);
        tile->m_overSprite->SetPosition(tile->m_overSprite->x, y - 7);
        tile->m_selectSprite->SetPosition(x - 7, tile->m_selectSprite->y);
        tile->m_selectSprite->SetPosition(tile->m_selectSprite->x, y - 5);
        tile->m_hintSprite->SetPosition(x - 7, tile->m_hintSprite->y);
        tile->m_hintSprite->SetPosition(tile->m_hintSprite->x, y - 6);
        break;
    case 3:
        tile->m_overSprite->SetPosition(x - 8, tile->m_overSprite->y);
        tile->m_overSprite->SetPosition(tile->m_overSprite->x, y - 8);
        tile->m_selectSprite->SetPosition(x - 7, tile->m_selectSprite->y);
        tile->m_selectSprite->SetPosition(tile->m_selectSprite->x, y - 6);
        tile->m_hintSprite->SetPosition(x - 7, tile->m_hintSprite->y);
        tile->m_hintSprite->SetPosition(tile->m_hintSprite->x, y - 6);
        break;
    }
    tile->m_shadowSprite->SetPosition(x - 10, tile->m_shadowSprite->y);
    tile->m_shadowSprite->SetPosition(tile->m_shadowSprite->x, y - 8);
}

// FUNCTION: MAHJONG 0x0101cda6
void TileGrid::UpdateTile(unsigned int index)
{
    SolitaireTileInfo* tile = m_tiles.data[index];
    if (!tile)
        return;
    if (tile->removed || !tile->m_assigned)
    {
        tile->m_shadowSprite->SetVisible(false);
        tile->m_mainSprite->SetVisible(false);
        tile->m_selectSprite->SetVisible(false);
        tile->m_overSprite->SetVisible(false);
        tile->m_hintSprite->SetVisible(false);
        tile->UpdateAccessibility();
        return;
    }
    if (tile->zPos != 0)
    {
        if (IsCompletelyCovered(tile))
        {
            tile->m_shadowSprite->SetVisible(false);
        }
        else if (tile->zPos > 0 && HasLowerRightNeighbor(tile))
        {
            tile->m_shadowSprite->SetAnimation(0, true, true);
            tile->m_shadowSprite->SetVisible(true);
        }
        else
        {
            tile->m_shadowSprite->SetAnimation(1, true, true);
            tile->m_shadowSprite->SetVisible(true);
        }
    }
    else
    {
        tile->m_shadowSprite->SetAnimation(1, true, true);
        tile->m_shadowSprite->SetVisible(true);
    }
    tile->m_mainSprite->SetVisible(true);
    tile->m_mainSprite->SetColor(0xFFFFFFFF);
    if (tile == m_hoveredTile)
    {
        tile->m_selectSprite->SetVisible(tile->m_focused);
        if (tile->m_focused)
            tile->m_mainSprite->SetColor(0xFFFFFCDA);
    }
    else if (tile->index != static_cast<unsigned int>(m_selectedTile))
    {
        tile->m_selectSprite->SetVisible(false);
        tile->m_overSprite->SetVisible(false);
        tile->m_hintSprite->SetVisible(false);
        tile->UpdateAccessibility();
        if (tile->m_focused)
        {
            tile->m_overSprite->SetVisible(true);
            tile->m_mainSprite->SetColor(0xFFFFFCDA);
        }
    }
    else
    {
        tile->m_selectSprite->SetVisible(true);
        tile->m_mainSprite->SetColor(0xFFFFFCDA);
    }
    tile->m_mainSprite->SetCurrentFrame(tile->id);
    if (m_hintVisible)
    {
        unsigned int matchCount = m_availableMatches.count;
        if (matchCount > 0)
        {
            unsigned int hintIndex = m_hintIndex;
            if (hintIndex < matchCount)
            {
                SolitaireMatch* match = m_availableMatches.data[hintIndex];
                if (match->tile1 == static_cast<int>(index) || match->tile2 == static_cast<int>(index))
                {
                    tile->m_hintSprite->SetVisible(true);
                    tile->m_overSprite->SetVisible(false);
                    tile->UpdateAccessibility();
                }
            }
        }
    }
}

// FUNCTION: MAHJONG 0x0101cf23
void TileGrid::UpdateAllTileFrames()
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        tile->m_mainSprite->SetCurrentFrame(tile->id);
    }
}

// FUNCTION: MAHJONG 0x0101cf53
void TileGrid::UpdateTileAppearance()
{
    bool isMediaCenter = Engine_IsMediaCenter();
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        if (tile)
        {
            tile->m_mainSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance, false, false);
            if (isMediaCenter)
            {
                tile->m_overSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance + 12, false, false);
                tile->m_selectSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance + 16, false, false);
                tile->m_hintSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance + 20, false, false);
            }
            else
            {
                tile->m_overSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance, false, false);
                tile->m_selectSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance + 4, false, false);
                tile->m_hintSprite->SetAnimation(GameSolitaire::G->m_options.tileAppearance + 8, false, false);
            }
            PositionOverlaysBasedOnMainTile(tile);
        }
    }
}

// FUNCTION: MAHJONG 0x0101d02f
void TileGrid::UpdateBackgroundAppearance(bool createBackground, bool applyStyle)
{
    if (createBackground)
    {
        if (m_backgroundNode)
        {
            m_backgroundNode->DeleteSelf();
            m_backgroundNode = 0;
        }
        Engine_SetBackMode(static_cast<BackStyle>(1),
                           g_backgroundModes[GameSolitaire::G->m_options.backgroundAppearance].text, applyStyle);
        Engine_ResetTimer();
        Log(0x10000u, L"Update background");
    }
    else if (!m_backgroundNode)
    {
        NodeBase* node = NodeBase::Create(L"UI\\Board\\spriteChooseLayout.xml", 0);
        m_backgroundNode = node;
        if (node)
        {
            Engine_SetBackMode(static_cast<BackStyle>(1), 0, true);
            GeneratePurtyBrownBorder(m_backgroundNode);
            g_pRenderManager->SetBackground(true, 0x260E01u);
            m_backgroundNode->MoveToBack();
        }
    }
}

// FUNCTION: MAHJONG 0x0101d0cc
void __stdcall TileGrid::OnSecondElapsed()
{
    GameSolitaire* game = GameSolitaire::G;
    if (game)
    {
        if (game->m_tileGrid)
        {
            int state = game->m_state;
            if (state == 1 || state == 2)
            {
                game->m_tileGrid->IncrementTimeElapsed(1.0f);
                game->m_tileGrid->UpdateStatusBar(true);
            }
        }
    }
}

// FUNCTION: MAHJONG 0x0101d104
bool TileGrid::IsAutoFinishable()
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        if (tile)
        {
            if (!tile->removed && !IsFree(tile, 0))
                return false;
        }
    }
    return true;
}

// FUNCTION: MAHJONG 0x0101d147
void TileGrid::AddTileToGrid(NodeSprite* shadow, NodeSprite* mainSprite, NodeSprite* selectSprite,
                             NodeSprite* overSprite, NodeSprite* hintSprite, unsigned int depth)
{
    float fx = static_cast<float>(static_cast<double>(mainSprite->x - m_originX) / 20.0);
    float fy = static_cast<float>(static_cast<double>(mainSprite->y - m_originY) / 28.0);
    SolitaireTileInfo* tile = new SolitaireTileInfo();
    tile->id = 0;
    tile->m_shadowSprite = shadow;
    tile->m_selectSprite = selectSprite;
    tile->m_overSprite = overSprite;
    tile->m_playable = false;
    tile->m_assigned = false;
    tile->m_mainSprite = mainSprite;
    tile->m_hintSprite = hintSprite;
    tile->removed = false;
    tile->xPos = static_cast<unsigned int>(_floorf(fx));
    tile->yPos = static_cast<unsigned int>(_floorf(fy));
    tile->zPos = depth;
    const wchar_t* widgetName = GetWidgetName(mainSprite);
    if (widgetName)
        tile->spriteName = widgetName;
    unsigned int index = m_tiles.Add(tile);
    tile->index = index;
    int gridIndex = 10 * (tile->yPos + 30 * tile->xPos) + depth;
    int* base = &m_tileIndices[0][0][0];
    base[gridIndex] = index;
    base[gridIndex + 300] = index;
    base[gridIndex + 10] = index;
    base[gridIndex + 310] = index;
    mainSprite->RemoveAllListeners();
    mainSprite->AddListener(tile);
    mainSprite->interactive = true;
    mainSprite->handlesDirectionalFocus = true;
    g_pUserInterface->RegisterNodeForFocus(mainSprite);
}

// FUNCTION: MAHJONG 0x0101d28f
bool TileGrid::CreateLayout(bool autoSolve)
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        tile->id = 0;
        tile->m_playable = false;
        tile->m_assigned = false;
        tile->removed = false;
        tile->m_focused = false;
    }
    m_firstFaces.count = 0;
    m_secondFaces.count = 0;
    for (int repeat = 2; repeat; --repeat)
    {
        for (unsigned int j = 0; j < 34; ++j)
        {
            m_firstFaces.Add(j);
            m_secondFaces.Add(j);
        }
    }
    for (unsigned int k = 34; k < 42; k += 2)
    {
        m_firstFaces.Add(k);
        m_secondFaces.Add(k + 1);
    }
    AssignAllTilesInLayerToPlayable(0);
    while (AssignPlaceTile())
        ;
    if (autoSolve)
        return GameSolitaire::G->m_solver->SolveLayout(false);
    return true;
}

// FUNCTION: MAHJONG 0x0101d362
void TileGrid::InitSolitaireTiles()
{
    Array<NodeSprite*> shadow[10];
    Array<NodeSprite*> hint[10];
    Array<NodeSprite*> select[10];
    Array<NodeSprite*> over[10];
    Array<NodeSprite*> main[10];
    m_animationMgr.Init(this);
    memset(m_tileIndices, 0xFF, sizeof(m_tileIndices));
    for (unsigned int layer = 0; layer < 10; ++layer)
    {
        Str name;
        name.Format(L"Layer%dTiles", layer);
        NodeBase* node = GetWidget(name.text);
        if (node)
        {
            for (unsigned int j = 0; j < node->children.count; ++j)
            {
                NodeBase* child = node->GetChild(j);
                if (child)
                {
                    Str widgetName(GetWidgetName(child));
                    if (widgetName.SubString(0, 6).Equals(Str(L"Shadow")))
                        shadow[layer].Add(static_cast<NodeSprite*>(child));
                    else if (widgetName.SubString(0, 6).Equals(Str(L"Select")))
                        select[layer].Add(static_cast<NodeSprite*>(child));
                    else if (widgetName.SubString(0, 4).Equals(Str(L"Over")))
                        over[layer].Add(static_cast<NodeSprite*>(child));
                    else if (widgetName.SubString(0, 4).Equals(Str(L"Hint")))
                        hint[layer].Add(static_cast<NodeSprite*>(child));
                    else
                        main[layer].Add(static_cast<NodeSprite*>(child));
                }
            }
        }
    }
    m_originX = 0x7fffffff;
    m_originY = 0x7fffffff;
    for (unsigned int layer = 0; layer < 10; ++layer)
    {
        Array<NodeSprite*>& array = main[layer];
        for (unsigned int j = 0; j < array.count; ++j)
        {
            NodeSprite* sprite = array.data[j];
            if (sprite->x < m_originX)
                m_originX = sprite->x;
            if (sprite->y < m_originY)
                m_originY = sprite->y;
        }
    }
    for (unsigned int layer = 0; layer < 10; ++layer)
    {
        if (main[layer].count)
            main[layer].data[0]->SortSiblings(SortByXAndY);
    }
    for (unsigned int layer = 0; layer < 10; ++layer)
    {
        for (unsigned int j = 0; j < main[layer].count; ++j)
        {
            shadow[layer].data[j]->MoveToBack();
            select[layer].data[j]->MoveToFront();
            over[layer].data[j]->MoveToFront();
            hint[layer].data[j]->MoveToFront();
        }
    }
    unsigned int depth = 0;
    for (unsigned int layer = 0; layer < 10; ++layer)
    {
        for (unsigned int j = 0; j < main[layer].count; ++j)
        {
            AddTileToGrid(shadow[layer].data[j], main[layer].data[j], select[layer].data[j], over[layer].data[j],
                          hint[layer].data[j], depth);
        }
        ++depth;
    }
}
// FUNCTION: MAHJONG 0x0101d824
void TileGrid::FindAllAvailableMatches(Array<SolitaireMatch*>& matches, bool updateMenu)
{
    for (unsigned int i = 0; i < matches.count; ++i)
    {
        delete matches.data[i];
        matches.data[i] = 0;
    }
    matches.count = 0;
    m_hintIndex = 0;
    Array<int> processed;
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        SolitaireTileInfo* tile = m_tiles.data[i];
        if (tile && IsFree(tile, 0))
        {
            Array<int> tileMatches;
            FindAvailableMatches(tile, tileMatches, processed);
            for (unsigned int j = 0; j < tileMatches.count; ++j)
            {
                SolitaireMatch* match = new SolitaireMatch;
                if (match)
                {
                    int otherIndex = tileMatches.data[j];
                    match->tile1 = tile->index;
                    match->tile2 = otherIndex;
                    match->score = 0;
                }
                else
                {
                    match = 0;
                }
                matches.Add(match);
            }
        }
        processed.Add(i);
    }
    if (updateMenu)
    {
        GetMenu(g_hWnd);
        if (!GameSolitaire::G->m_state)
        {
            EnableMenuItem(g_hMainMenu, 0x9C56u, MF_GRAYED | MF_DISABLED);
            EnableMenuItem(g_hContextMenu, 0x9C56u, MF_GRAYED | MF_DISABLED);
        }
        else
        {
            EnableMenuItem(g_hMainMenu, 0x9C56u, MF_ENABLED);
            EnableMenuItem(g_hContextMenu, 0x9C56u, MF_ENABLED);
        }
        if (GameSolitaire::G->CanUndo())
        {
            EnableMenuItem(g_hMainMenu, 0x9C55u, MF_ENABLED);
            EnableMenuItem(g_hContextMenu, 0x9C55u, MF_ENABLED);
        }
        else
        {
            EnableMenuItem(g_hMainMenu, 0x9C55u, MF_GRAYED | MF_DISABLED);
            EnableMenuItem(g_hContextMenu, 0x9C55u, MF_GRAYED | MF_DISABLED);
        }
    }
}

// FUNCTION: MAHJONG 0x0101d9c9
void TileGrid::ShowAllTiles(bool show)
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
    {
        m_tiles.data[i]->m_mainSprite->RemoveAllListeners();
        if (show)
        {
            m_tiles.data[i]->m_mainSprite->AddListener(m_tiles.data[i]);
            UpdateTile(i);
        }
        else
        {
            m_tiles.data[i]->m_shadowSprite->SetVisible(false);
            m_tiles.data[i]->m_mainSprite->SetVisible(false);
            m_tiles.data[i]->m_selectSprite->SetVisible(false);
            m_tiles.data[i]->m_overSprite->SetVisible(false);
            m_tiles.data[i]->m_hintSprite->SetVisible(false);
        }
    }
}

// FUNCTION: MAHJONG 0x0101da86
void TileGrid::FinishMovementAnimations()
{
    for (unsigned int i = 0; i < m_movementAnimations.count; ++i)
    {
        TileAnimationInfo* info = m_movementAnimations.data[i];
        SolitaireTileInfo* tile = m_tiles.data[info->tileIndex];
        tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, info->toY);
        PositionOverlaysBasedOnMainTile(tile);
        tile->m_shadowSprite->SetAlpha(255);
        tile->m_mainSprite->SetAlpha(255);
        tile->m_selectSprite->SetAlpha(255);
        tile->m_overSprite->SetAlpha(255);
        tile->m_hintSprite->SetAlpha(255);
        delete info;
    }
    m_movementAnimations.count = 0;
}

// FUNCTION: MAHJONG 0x0101db24
bool TileGrid::UpdateTileMovementAnimation(unsigned int index, float elapsed)
{
    if (0.0f == elapsed)
        return true;
    TileAnimationInfo* info = m_movementAnimations.data[index];
    if (info->delay <= 0.0f)
    {
        SolitaireTileInfo* tile = m_tiles.data[info->tileIndex];
        if (0.0f == info->accelerationY && 0.0f == info->velocityY)
        {
            tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, info->toY);
            PositionOverlaysBasedOnMainTile(tile);
            tile->m_shadowSprite->SetAlpha(255);
            tile->m_mainSprite->SetAlpha(255);
            return false;
        }
        if (info->delay < 0.0f)
        {
            elapsed = elapsed - info->delay;
            info->delay = 0.0f;
        }
        int targetY = info->toY;
        float vy = info->accelerationY * elapsed + info->velocityY;
        info->velocityY = vy;
        float y = vy * elapsed + info->currentY;
        info->currentY = y;
        if (static_cast<double>(targetY) < y)
        {
            float speed = fabs(vy);
            if (speed >= 50.0f)
            {
                if (speed > 500.0f)
                    m_playFallSound = true;
                double target = static_cast<double>(targetY);
                float overshoot = static_cast<float>(y - target);
                float newY = static_cast<float>(target - overshoot * 0.15);
                info->currentY = newY;
                tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, static_cast<int>(newY));
                info->velocityY = static_cast<float>(vy * -0.15);
            }
            else
            {
                tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, targetY);
                PositionOverlaysBasedOnMainTile(tile);
                info->velocityY = 0.0f;
                info->accelerationY = 0.0f;
                info->currentY = static_cast<float>(targetY);
            }
        }
        tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, static_cast<int>(info->currentY));
        PositionOverlaysBasedOnMainTile(tile);
        float alpha = static_cast<float>((info->currentY + 100.0) / static_cast<double>(info->toY));
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (alpha > 1.0f)
            alpha = 1.0f;
        int alphaValue = static_cast<int>(alpha * 255.0f);
        tile->m_shadowSprite->SetAlpha(alphaValue);
        tile->m_mainSprite->SetAlpha(alphaValue);
        tile->m_selectSprite->SetAlpha(alphaValue);
        tile->m_overSprite->SetAlpha(alphaValue);
        tile->m_hintSprite->SetAlpha(alphaValue);
        return true;
    }
    else
    {
        info->delay = info->delay - elapsed;
        return true;
    }
}
// FUNCTION: MAHJONG 0x0101dd41
void TileGrid::AnimateFrom(int tileIndex, float delay, int startX, int startY)
{
    SolitaireTileInfo* tile = m_tiles.data[tileIndex];
    TileAnimationInfo* info =
        new TileAnimationInfo(tileIndex, delay, startX, startY, tile->m_mainSprite->x, tile->m_mainSprite->y);
    tile->m_mainSprite->SetPosition(tile->m_mainSprite->x, startY);
    PositionOverlaysBasedOnMainTile(tile);
    tile->m_shadowSprite->SetAlpha(0);
    tile->m_mainSprite->SetAlpha(0);
    tile->m_selectSprite->SetAlpha(0);
    tile->m_overSprite->SetAlpha(0);
    tile->m_hintSprite->SetAlpha(0);
    m_movementAnimations.Add(info);
}

// FUNCTION: MAHJONG 0x0101dde6
void TileGrid::UpdateAllTiles()
{
    for (unsigned int i = 0; i < m_tiles.count; ++i)
        UpdateTile(i);
}

// FUNCTION: MAHJONG 0x0101de0a
void TileGrid::SetTimerEnabled(bool enabled)
{
    if (enabled != m_timerEnabled)
    {
        m_timerEnabled = enabled;
        if (enabled)
            Engine_RegisterSecondTimer(OnSecondElapsed);
        else
            Engine_RegisterSecondTimer(0);
    }
}

// FUNCTION: MAHJONG 0x0101de34
void TileGrid::ToggleHints()
{
    if (!GameSolitaire::G->m_state)
        return;
    unsigned int count = m_availableMatches.count;
    if (!count)
    {
        GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
        GameSolitaire::G->ShowTip(Str(L"HintNoHint"));
        return;
    }
    if (m_hintVisible)
    {
        ++m_hintIndex;
        if (m_hintIndex >= count)
            m_hintIndex = 0;
    }
    else
    {
        m_selectedTile = -1;
        m_hintVisible = true;
        m_hintIndex = 0;
    }
    TakeHintPenalty();
    GameSolitaire::G->PlaySound(static_cast<ESoundId>(7));
    SolitaireTileInfo* tileA = m_tiles.data[m_availableMatches.data[m_hintIndex]->tile1];
    if (g_pUserInterface->GetCurrentFocus() != tileA->m_mainSprite)
    {
        SolitaireTileInfo* tileB = m_tiles.data[m_availableMatches.data[m_hintIndex]->tile2];
        if (g_pUserInterface->GetCurrentFocus() != tileB->m_mainSprite)
            g_pUserInterface->SetFocus(m_tiles.data[m_availableMatches.data[m_hintIndex]->tile1]->m_mainSprite);
    }
    UpdateAllTiles();
}

// FUNCTION: MAHJONG 0x0101df32
bool TileGrid::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(m_tiles, node->XPathElementSearchSingle((Str(L"/") + Str(L"TileArray")).text)))
        return false;

    const XmlNode* gridNode = node->XPathElementSearchSingle((Str(L"/") + Str(L"TileGrid")).text);
    if (gridNode)
    {
        wchar_t* values = gridNode->GetNodeValue();
        if (values)
        {
            unsigned int length = static_cast<unsigned int>(wcslen(values));
            unsigned int pos = 0;
            unsigned int row = 0;
            bool done = false;
            wchar_t buffer[262];
            do
            {
                for (unsigned int i = 0; i < 30; ++i)
                {
                    for (unsigned int j = 0; j < 10; ++j)
                    {
                        if (!done)
                        {
                            wchar_t* out = buffer;
                            if (pos >= length)
                            {
                                done = true;
                            }
                            else
                            {
                                int count = 0;
                                do
                                {
                                    if ((count & 0xfffffffe) >= 510)
                                        break;
                                    wchar_t ch = values[pos];
                                    if (ch == L',')
                                        break;
                                    ++pos;
                                    *out++ = ch;
                                    count += 2;
                                } while (pos < length);
                                if (pos < length)
                                {
                                    if (values[pos] == L',')
                                        ++pos;
                                }
                                else
                                {
                                    done = true;
                                }
                            }
                            *out = 0;
                            m_tileIndices[row / 30][i][j] = static_cast<int>(_wtol(buffer));
                        }
                    }
                }
                row += 30;
            } while (row < 0x438);
            delete[] values;
        }
    }

    if (!xml->FromXML(m_selectedTile, node->XPathElementSearchSingle((Str(L"/") + Str(L"SelectedTile")).text)))
        return false;
    if (!xml->FromXML(m_tilesRemaining, node->XPathElementSearchSingle((Str(L"/") + Str(L"TileRemaining")).text)))
        return false;
    if (!xml->FromXML(m_elapsed, node->XPathElementSearchSingle((Str(L"/") + Str(L"Time")).text)))
        return false;
    if (!xml->FromXML(m_score, node->XPathElementSearchSingle((Str(L"/") + Str(L"Score")).text)))
        return false;
    if (!xml->FromXML(m_undoCount, node->XPathElementSearchSingle((Str(L"/") + Str(L"NumUndos")).text)))
        return false;
    FindAllAvailableMatches(m_availableMatches, true);
    UpdateAllTiles();
    return true;
}
// FUNCTION: MAHJONG 0x0101e447
TileGrid::~TileGrid()
{
    SetTimerEnabled(false);
    FinishMovementAnimations();
    unsigned int i = 0;
    while (i < m_tiles.count)
    {
        if (m_tiles.data[i]->m_mainSprite)
        {
            m_tiles.data[i]->m_mainSprite->RemoveAllListeners();
            if (g_pUserInterface)
                g_pUserInterface->UnRegisterNodeForFocus(m_tiles.data[i]->m_mainSprite);
        }
        delete m_tiles.data[i];
        m_tiles.data[i] = 0;
        ++i;
    }
    for (unsigned int i = 0; i < m_availableMatches.count; ++i)
    {
        delete m_availableMatches.data[i];
        m_availableMatches.data[i] = 0;
    }
    for (unsigned int i = 0; i < m_undoMatches.count; ++i)
    {
        delete m_undoMatches.data[i];
        m_undoMatches.data[i] = 0;
    }
    if (m_backgroundNode)
    {
        m_backgroundNode->DeleteSelf();
        m_backgroundNode = 0;
    }
    if (m_skipAnimationNode)
    {
        m_skipAnimationNode->DeleteSelf();
        m_skipAnimationNode = 0;
    }
    if (m_newGameButton)
    {
        m_newGameButton->DeleteSelf();
        m_newGameButton = 0;
    }
    if (m_exitGameButton)
    {
        m_exitGameButton->DeleteSelf();
        m_exitGameButton = 0;
    }
    if (m_newGameLabel)
    {
        m_newGameLabel->DeleteSelf();
        m_newGameLabel = 0;
    }
    if (m_exitGameLabel)
    {
        m_exitGameLabel->DeleteSelf();
        m_exitGameLabel = 0;
    }
    GameAudio::Unpin(2);
    GameAudio::Unpin(1);
    GameAudio::Unpin(3);
    GameAudio::Unpin(4);
}
// FUNCTION: MAHJONG 0x0101e654
void TileGrid::SetSolitaireState(ESolitaireState state)
{
    if (!state)
    {
        m_animationMgr.KillAllAnimations(true);
        ShowAllTiles(false);
        UpdateBackgroundAppearance(false, false);
        g_pUserInterface->ClearFocusAndLastFocus();
    }
    else
    {
        ShowAllTiles(true);
        UpdateBackgroundAppearance(true, true);
        if (m_effectsEnabled)
        {
            GameAudio::ForceLoadResource(0xC, false);
            GameAudio::ForceLoadResource(0xD, false);
            GameAudio::ForceLoadResource(0xE, false);
        }
    }
    CacheSounds();
    if (m_newGameButton)
    {
        m_newGameButton->SetVisible(state != 0);
        m_newGameLabel->SetVisible(state != 0);
    }
    if (m_exitGameButton)
    {
        m_exitGameButton->SetVisible(state != 0);
        m_exitGameLabel->SetVisible(state != 0);
    }
    UpdateStatusBar(true);
}
// FUNCTION: MAHJONG 0x0101e716
bool TileGrid::FindSolvableLayout()
{
    bool result = false;
    unsigned int count = 0;
    while (!result)
    {
        if (count >= 100)
            break;
        result = CreateLayout(true);
        ++count;
    }
    if (result)
        Log(0x40u, (L"Found solvable layout in " + ToString(count) + L" tries.").text);
    else
        Log(0x40u, (L"Was unable to find solvable layout in " + ToString(count) + L" tries.").text);
    return result;
}
// FUNCTION: MAHJONG 0x0101e828
bool TileGrid::AttemptMatch(SolitaireMatch* match, bool playSound, bool updateMenu)
{
    GameSolitaire::G->HideCurrentTip();
    if (!IsFree(m_tiles.data[match->tile1], 0) || !IsFree(m_tiles.data[match->tile2], 0))
        return false;
    SolitaireTileInfo* tileA = m_tiles.data[match->tile1];
    SolitaireTileInfo* tileB = m_tiles.data[match->tile2];
    int suitA = TileInfo::GetSuitFromId(tileA->id);
    int suitB = TileInfo::GetSuitFromId(tileB->id);
    bool invalid = false;
    Str tip;
    if ((suitA == 6 || suitB == 6) && suitA != suitB)
    {
        invalid = true;
        if (!playSound)
            return false;
        bool manga = GameSolitaire::G->m_options.tileAppearance == 2;
        tip = manga ? Str(L"InvalidMatchSeason_Manga") : Str(L"InvalidMatchSeason");
        GameSolitaire::G->ShowTip(tip);
    }
    else if ((suitA == 7 || suitB == 7) && suitA != suitB)
    {
        invalid = true;
        if (!playSound)
            return false;
        bool manga = GameSolitaire::G->m_options.tileAppearance == 2;
        tip = manga ? Str(L"InvalidMatchFlower_Manga") : Str(L"InvalidMatchFlower");
        GameSolitaire::G->ShowTip(tip);
    }
    else if (suitA != 6 && suitA != 7 && tileA->id != tileB->id)
    {
        invalid = true;
        if (!playSound)
            return false;
        tip = L"InvalidMatchRegular";
        GameSolitaire::G->ShowTip(tip);
    }
    if (playSound && invalid)
    {
        GameSolitaire::G->PlaySound(static_cast<ESoundId>(0xA));
        for (unsigned int i = 0; i < m_flashNodes.count; ++i)
            m_flashNodes.data[i]->DeleteSelf();
        m_flashNodes.count = 0;
        PlayTileFlashAnimation(match->tile1);
        PlayTileFlashAnimation(match->tile2);
    }
    if (invalid)
        return false;
    tileB->removed = true;
    tileA->removed = true;
    UpdateAllTiles();
    if (playSound)
    {
        int sound;
        if (TileInfo::GetSuitFromId(tileA->id) == 4)
        {
            if (GameSolitaire::G->m_options.tileAppearance == 2)
                sound = 3;
            else
                sound = 2;
        }
        else
        {
            if (TileInfo::GetSuitFromId(tileA->id) == 7)
                sound = 4;
            else
                sound = 1;
        }
        GameSolitaire::G->PlaySound(static_cast<ESoundId>(sound));
        m_animationMgr.PlayTileRemoveAnimation(match->tile1);
        m_animationMgr.PlayTileRemoveAnimation(match->tile2);
        if (g_pUserInterface->IsLastInputKeyboard() && m_tilesRemaining)
        {
            Event* event = Event::CreateGameEvent(Event::FocusGetNodeAtDir);
            Event_FocusGetNodeAtDir* focus = static_cast<Event_FocusGetNodeAtDir*>(event);
            focus->direction = Event_FocusGetNodeAtDir::Down;
            focus->tabIndex = -1;
            bool done = false;
            if (tileB)
            {
                while (!done)
                {
                    tileB->HandleEvent(event);
                    if (focus->tabIndex != -1)
                        break;
                    int direction = static_cast<int>(focus->direction);
                    if (direction)
                    {
                        if (direction == static_cast<int>(Event_FocusGetNodeAtDir::Up))
                            focus->direction = Event_FocusGetNodeAtDir::Left;
                        else if (direction == static_cast<int>(Event_FocusGetNodeAtDir::Left))
                            focus->direction = Event_FocusGetNodeAtDir::Right;
                        else
                            done = true;
                    }
                    else
                    {
                        focus->direction = Event_FocusGetNodeAtDir::Up;
                    }
                }
            }
            if (focus->tabIndex != -1)
            {
                NodeBase* node = g_pUserInterface->GetNodeFromTabIndex(focus->tabIndex);
                if (node)
                    g_pUserInterface->SetFocus(node);
            }
            event->Delete();
        }
        int score = ScoreMatch(match);
        match->score = score;
        SolitaireMatch* undo = new SolitaireMatch;
        if (undo)
        {
            undo->tile1 = match->tile1;
            undo->tile2 = match->tile2;
            undo->score = match->score;
        }
        else
        {
            undo = 0;
        }
        m_undoMatches.Add(undo);
    }
    m_tilesRemaining -= 2;
    FindAllAvailableMatches(m_availableMatches, updateMenu);
    if (playSound)
    {
        UpdateStatusBar(false);
        if (!m_tilesRemaining)
        {
            m_won = true;
            m_timerStopped = true;
            GameSolitaire::G->ScoreGame();
            return true;
        }
        if (!IsAutoFinishable() || m_autoFinishTipShown)
        {
            if (!m_availableMatches.count)
                m_lost = true;
        }
        else
        {
            if (!Engine_IsMediaCenter())
                GameSolitaire::G->ShowTip(L"GameAutoFinish");
            m_autoFinishTipShown = true;
        }
    }
    m_hintVisible = false;
    return false;
}
// FUNCTION: MAHJONG 0x0101ec0e
void TileGrid::UndoMatch(SolitaireMatch* match)
{
    if (!m_won)
    {
        GameSolitaire::G->HideCurrentTip();
        m_tiles.data[match->tile2]->removed = false;
        m_tiles.data[match->tile1]->removed = false;
        UpdateAllTiles();
        int score = m_score - match->score;
        if (score < 0)
            score = 0;
        ++m_undoCount;
        m_tilesRemaining += 2;
        m_score = score;
        FindAllAvailableMatches(m_availableMatches, true);
        UpdateStatusBar(false);
        m_hintVisible = false;
    }
}

// FUNCTION: MAHJONG 0x0101ec8f
void TileGrid::SelectTile(SolitaireTileInfo* tile, bool select)
{
    GameSolitaire::G->HideCurrentTip();
    if (select)
    {
        EBlockType blockType;
        if (IsFree(tile, &blockType))
        {
            if (m_selectedTile == -1)
            {
                if (m_hintVisible)
                {
                    unsigned int hintIndex = m_hintIndex;
                    if (hintIndex < m_availableMatches.count)
                    {
                        SolitaireMatch* match = m_availableMatches.data[hintIndex];
                        if (tile->index == match->tile1 || tile->index == match->tile2)
                        {
                            m_modified = true;
                            AttemptMatch(match, true, true);
                            m_hintVisible = false;
                            UpdateAllTiles();
                            return;
                        }
                    }
                }
                m_selectedTile = tile->index;
            }
            else
            {
                if (m_selectedTile != tile->index)
                {
                    SolitaireMatch match;
                    match.tile1 = m_selectedTile;
                    match.tile2 = tile->index;
                    match.score = 0;
                    AttemptMatch(&match, true, true);
                    ClearSelectedTile();
                    m_hintVisible = false;
                    UpdateAllTiles();
                    return;
                }
                ClearSelectedTile();
            }
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(0));
            m_hintVisible = false;
            UpdateAllTiles();
            return;
        }
        if (blockType)
        {
            if (blockType == BlockTypeCovered)
            {
                GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
                GameSolitaire::G->ShowTip(Str(L"InvalidTileCovered"));
            }
        }
        else
        {
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
            GameSolitaire::G->ShowTip(Str(L"InvalidTileEdgeBlocked"));
        }
        UpdateAllTiles();
        return;
    }
    if (!m_hintVisible || (++m_hintIndex, m_hintIndex >= m_availableMatches.count))
        m_hintIndex = 0;
    m_hintVisible = false;
    int initialHint = m_hintIndex;
    int hintIndex = m_hintIndex;
    bool found = false;
    if (static_cast<unsigned int>(hintIndex) < m_availableMatches.count)
    {
        for (;;)
        {
            SolitaireMatch* match = m_availableMatches.data[hintIndex];
            unsigned int tileIndex = tile->index;
            if (m_tiles.data[match->tile1]->index == tileIndex || m_tiles.data[match->tile2]->index == tileIndex)
            {
                found = true;
                break;
            }
            int next = hintIndex + 1;
            bool valid = static_cast<unsigned int>(next) < m_availableMatches.count;
            m_hintIndex = next;
            if (!valid)
                m_hintIndex = 0;
            hintIndex = m_hintIndex;
            if (hintIndex == initialHint || static_cast<unsigned int>(hintIndex) >= m_availableMatches.count)
                break;
        }
    }
    if (!found)
    {
        if (IsFree(tile, 0))
        {
            m_noPartnerHint = true;
            m_hintTileIndex = tile->index;
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
            PlayTileFlashAnimation(m_hintTileIndex);
            GameSolitaire::G->ShowTip(Str(L"HintNoMatch"));
        }
        else
        {
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
            GameSolitaire::G->ShowTip(Str(L"HintBlockedTile"));
        }
        UpdateAllTiles();
        return;
    }
    m_hintVisible = true;
    SolitaireMatch* match = m_availableMatches.data[hintIndex];
    SolitaireTileInfo* tileA = m_tiles.data[match->tile1];
    if (g_pUserInterface->GetCurrentFocus() != tileA->m_mainSprite)
    {
        SolitaireTileInfo* tileB = m_tiles.data[match->tile2];
        if (g_pUserInterface->GetCurrentFocus() != tileB->m_mainSprite)
            g_pUserInterface->SetFocus(tileA->m_mainSprite);
    }
    TakeHintPenalty();
    GameSolitaire::G->PlaySound(static_cast<ESoundId>(7));
    m_noPartnerHint = false;
    ClearSelectedTile();
    UpdateAllTiles();
}

// FUNCTION: MAHJONG 0x0101ef11
void TileGrid::StartNewGameFallInMovementAnimations()
{
    if (GameSolitaire::G->m_options.effectiveAnimations)
    {
        for (unsigned int i = 0; i < m_tiles.count; ++i)
        {
            SolitaireTileInfo* tile = m_tiles.data[i];
            NodeSprite* sprite = tile->m_mainSprite;
            float dx = static_cast<float>(static_cast<double>(sprite->x - m_originX) / 20.0);
            float dy = static_cast<float>(static_cast<double>(sprite->y - m_originY) / 28.0);
            float delay =
                static_cast<float>(static_cast<int>((dx + 2.0) * (dx + 2.0) * (dy + 2.0) + 73711.0) % 37) * 0.0045f +
                ((14.0 - dy) * 0.15f + dx * 0.017f);
            AnimateFrom(tile->index, delay, sprite->x, -120);
        }
        Engine_ResetTimer();
        Log(0x10000u, L"Starting fall animation");
    }
}

// FUNCTION: MAHJONG 0x0101effe
void TileGrid::UpdateTileMovementAnimations(float elapsed)
{
    unsigned int i = 0;
    m_playFallSound = false;
    while (i < m_movementAnimations.count)
    {
        if (!UpdateTileMovementAnimation(i, elapsed))
        {
            TileAnimationInfo* info = m_movementAnimations.data[i];
            m_movementAnimations.Remove(i);
            delete info;
            --i;
        }
        ++i;
    }
    if (m_playFallSound)
    {
        int sound = rand() % 3;
        switch (sound)
        {
        case 0:
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(0xC));
            break;
        case 1:
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(0xD));
            break;
        default:
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(0xE));
            break;
        }
    }
}

// FUNCTION: MAHJONG 0x0101f08b
bool TileGrid::PerformHintMatch()
{
    bool result = false;
    if (GameSolitaire::G->m_state)
    {
        if (m_hintIndex < m_availableMatches.count)
        {
            m_modified = true;
            SolitaireMatch*& match = m_availableMatches.data[m_hintIndex];
            result = AttemptMatch(match, true, true);
            if (m_availableMatches.count > 0)
            {
                GameSolitaire::G->m_tileGrid->m_hoveredTile = 0;
                g_pUserInterface->SetFocus(m_tiles.data[m_availableMatches.data[0]->tile1]->m_mainSprite);
            }
        }
    }
    return result;
}

// FUNCTION: MAHJONG 0x0101f10d
void TileGrid::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case 1:
        if (event->sender == m_newGameButton)
            SendMessageW(g_hWnd, WM_COMMAND, 0x9C54u, 0);
        else if (event->sender == m_exitGameButton)
            SendMessageW(g_hWnd, WM_COMMAND, 0x9C42u, 0);
        return;
    case 0xD:
    {
        NodeBase* sender = event->sender;
        if (sender && sender->GetName() && wcscmp(sender->GetName(), L"bad_match") == 0)
        {
            for (unsigned int i = 0; i < m_flashNodes.count; ++i)
            {
                if (sender == m_flashNodes.data[i])
                    m_flashNodes.Remove(i);
            }
            sender->RemoveAllAnimations();
            sender->SetVisible(false);
            sender->DeleteSelf();
        }
        return;
    }
    case 0x13:
        if (event->sender != m_skipAnimationNode)
            UpdateAllTiles();
        return;
    }
    if (event->type != 21)
    {
        if (event->type == 24)
            StopAllAnimations(true, true);
        return;
    }
    Event_FocusGetNodeAtDir* focus = static_cast<Event_FocusGetNodeAtDir*>(event);
    int direction = focus->direction;
    if (!direction)
    {
        if (focus->sender == m_newGameButton || focus->sender == m_exitGameButton)
        {
            int best = 36;
            unsigned int y = 0;
            do
            {
                for (int x = 0; x < 36; ++x)
                {
                    TileGrid* grid = GameSolitaire::G->m_tileGrid;
                    SolitaireTileInfo* top = grid->GetTopTileAtXY(x, y);
                    if (grid->IsFree(top, 0))
                    {
                        int value = abs(static_cast<int>(top->xPos));
                        if (value < best)
                        {
                            best = value;
                            focus->tabIndex = top->m_mainSprite->GetTabIndex();
                        }
                    }
                }
                if (focus->tabIndex != -1)
                    break;
                y += 2;
            } while (y < 30);
        }
        return;
    }
    if (direction == 3)
    {
        if (!IsRTL() && focus->sender == m_newGameButton)
            focus->tabIndex = m_exitGameButton->GetTabIndex();
        else if (IsRTL() && focus->sender == m_exitGameButton)
            focus->tabIndex = m_newGameButton->GetTabIndex();
        return;
    }
    if (direction == 2)
    {
        if (!IsRTL() && focus->sender == m_exitGameButton)
            focus->tabIndex = m_newGameButton->GetTabIndex();
        else if (IsRTL() && focus->sender == m_newGameButton)
            focus->tabIndex = m_exitGameButton->GetTabIndex();
    }
}
// FUNCTION: MAHJONG 0x0101f362
bool TileGrid::DoAutoSolveSingle(bool first)
{
    unsigned int state = GameSolitaire::G->m_state;
    if (state != 1 && state != 2)
        return false;
    bool result = false;
    if (first && m_autoSolveDelay == 0.0f)
    {
        ClearSelectedTile();
        m_hintVisible = false;
        UpdateAllTiles();
        StopAllAnimations(false, true);
        m_autoSolveDelay = 0.5f;
    }
    if (IsAutoFinishable())
    {
        bool noTiles = m_tilesRemaining == 0;
        m_autoSolveAttempted = true;
        if (noTiles || (result = !PerformHintMatch(), !result))
            Log(1u, L"Failed to find a hint for game; is game already won?");
    }
    return result;
}

// FUNCTION: MAHJONG 0x0101fd16
bool TileGrid::Reset(bool chooseLayout, bool forceCreateLayout, bool findMatches)
{
    SetTimerEnabled(false);
    m_hintIndex = m_hintTileIndex;
    m_elapsed = 0.0f;
    m_selectedTile = -1;
    m_autoSolveDelay = 0.0f;
    m_timerStopped = false;
    m_tilesRemaining = 144;
    m_score = 0;
    m_undoCount = 0;
    m_hintVisible = false;
    m_noPartnerHint = false;
    m_lost = false;
    m_won = false;
    m_modified = false;
    m_autoFinishTipShown = false;
    m_autoSolveAttempted = false;
    if (m_flashNodes.count > 0)
    {
        for (unsigned int i = 0; i < m_flashNodes.count; ++i)
        {
            m_flashNodes.data[i]->RemoveAllAnimations();
            m_flashNodes.data[i]->SetVisible(false);
            m_flashNodes.data[i]->DeleteSelf();
        }
        m_flashNodes.count = 0;
        m_flashNodes.FreeExtra();
    }
    GameSolitaire::G->HideCurrentTip();
    m_animationMgr.KillAllAnimations(true);
    m_animationMgr.Reset();
    StopAllAnimations(true, false);
    for (unsigned int i = 0; i < m_availableMatches.count; ++i)
    {
        delete m_availableMatches.data[i];
        m_availableMatches.data[i] = 0;
    }
    m_availableMatches.count = 0;
    for (unsigned int i = 0; i < m_undoMatches.count; ++i)
    {
        delete m_undoMatches.data[i];
        m_undoMatches.data[i] = 0;
    }
    m_undoMatches.count = 0;
    m_playableIndices.count = 0;
    bool result;
    if (forceCreateLayout)
    {
        result = CreateLayout(true);
    }
    else if (chooseLayout)
    {
        Array<int>* seeds = GameSolitaire::G->m_seedBins[GameSolitaire::G->m_layoutIndex];
        if (!seeds || seeds->count <= 0)
        {
            result = FindSolvableLayout();
        }
        else
        {
            int random = GetRandom(0, seeds->count - 1);
            SetRandomSeed(seeds->data[random]);
            result = CreateLayout(false);
        }
    }
    else
    {
        result = true;
    }
    UpdateAccessibility();
    for (unsigned int i = 0; i < m_tiles.count; ++i)
        m_tiles.data[i]->removed = false;
    if (findMatches)
        FindAllAvailableMatches(m_availableMatches, true);
    if (GameSolitaire::G->m_initialGame)
        GameSolitaire::G->ShowTip(Str(L"GameState"));
    if (forceCreateLayout)
        UpdateStatusBar(true);
    UpdateTileAppearance();
    UpdateAllTileFrames();
    return result;
}

// FUNCTION: MAHJONG 0x0101ff42
void TileGrid::PerformUndo()
{
    if (CanUndo())
    {
        if (m_undoMatches.count > 0)
            m_undoMatches.count = m_undoMatches.count - 1;
        SolitaireMatch* match = m_undoMatches.data[m_undoMatches.count];
        UndoMatch(match);
        delete match;
        ClearSelectedTile();
        UpdateAllTiles();
        g_pUserInterface->ProcessMouseMove(true);
    }
    else
    {
        GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
    }
}

// FUNCTION: MAHJONG 0x0101ffa3
void TileGrid::Update(float elapsed)
{
    UpdateTileMovementAnimations(elapsed);
    if (!m_movementAnimations.count && GameSolitaire::G->m_state == 1)
    {
        SetTimerEnabled(true);
        if (GameSolitaire::G->m_options.firstPlay)
        {
            GameSolitaire::G->m_options.firstPlay = false;
            GameSolitaire::G->ShowTip(Str(L"GameStart"));
        }
    }
    m_animationMgr.UpdateAnimations(elapsed);
    if (m_autoSolveDelay <= 0.0f)
    {
        if (!m_animationMgr.IsAnyAnimationPlaying() &&
            (m_animationMgr.HasAnyAnimationPlayed() || !GameSolitaire::G->m_options.effectiveAnimations))
        {
            g_pRenderManager->Render(true);
            if (m_won)
            {
                m_timerStopped = true;
                if (!m_animationMgr.m_played[1] && GameSolitaire::G->m_options.effectiveAnimations)
                {
                    m_animationMgr.PlayWinAnimation();
                }
                else
                {
                    GameSolitaire::G->EndGame(true);
                    m_won = false;
                    m_timerStopped = false;
                }
            }
            else if (m_lost)
            {
                m_timerStopped = true;
                MahjongTaskDialogs::StartNoMoreMatchesDialog();
                m_lost = false;
                m_timerStopped = false;
            }
            else if (GameSolitaire::G->m_options.effectiveAnimations)
            {
                if (!g_pUserInterface->IsLastInputKeyboard())
                    g_pUserInterface->UpdateMouseOverFocus();
                m_animationMgr.m_played[0] = false;
                m_animationMgr.m_played[1] = false;
            }
        }
    }
    else
    {
        float remaining = m_autoSolveDelay - elapsed;
        m_autoSolveDelay = remaining;
        if (remaining <= 0.0f)
            m_autoSolveDelay = DoAutoSolveSingle(false) ? 0.5f : 0.0f;
    }
    UpdateStatusBar(true);
}
