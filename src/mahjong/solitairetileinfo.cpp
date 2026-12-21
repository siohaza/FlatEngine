#include "solitairetileinfo.h"
#include "../runtime/oberlib/str_ops.h"
#include "serialxml.h"
#include "../purbleplace/xmlnode.h"
#include "tileinfo.h"
#include "../purbleplace/nodebase.h"
#include "tilegrid.h"
#include "../purbleplace/state.h"
#include "support.h"
#include "tileanimationmgr.h"
#include "gamesolitaire.h"
#include <windows.h>
#undef PlaySound

wchar_t* LocalizeMessage(const wchar_t* source, ...);

// FUNCTION: MAHJONG 0x010191a7
SolitaireTileInfo::SolitaireTileInfo() {}

// FUNCTION: MAHJONG 0x010191d2
bool SolitaireTileInfo::FromXML(SerialXML* xml, const XmlNode* node)
{
    id = 0;
    m_playable = false;
    m_assigned = false;
    removed = false;
    m_focused = false;
    if (!xml->FromXML(index, node->XPathElementSearchSingle((Str(L"/") + Str(L"Index")).text)))
        return false;
    if (!xml->FromXML(xPos, node->XPathElementSearchSingle((Str(L"/") + Str(L"XPos")).text)))
        return false;
    if (!xml->FromXML(yPos, node->XPathElementSearchSingle((Str(L"/") + Str(L"YPos")).text)))
        return false;
    if (!xml->FromXML(zPos, node->XPathElementSearchSingle((Str(L"/") + Str(L"ZPos")).text)))
        return false;
    if (!xml->FromXML(spriteName, node->XPathElementSearchSingle((Str(L"/") + Str(L"SpriteName")).text)))
        return false;
    if (!xml->FromXML(id, node->XPathElementSearchSingle((Str(L"/") + Str(L"Id")).text)))
        return false;
    if (!xml->FromXML(removed, node->XPathElementSearchSingle((Str(L"/") + Str(L"Removed")).text)))
        return false;
    ResetSpritePtr();
    m_assigned = true;
    return true;
}

// FUNCTION: MAHJONG 0x010196a7
void SolitaireTileInfo::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"SolitaireTileInfo", true);
    xml->ToXML(static_cast<unsigned int>(index), L"Index");
    xml->ToXML(xPos, L"XPos");
    xml->ToXML(yPos, L"YPos");
    xml->ToXML(zPos, L"ZPos");
    xml->ToXML(spriteName, L"SpriteName");
    xml->ToXML(static_cast<unsigned int>(id), L"Id");
    xml->ToXML(removed, L"Removed");
    xml->WriteEndTag(L"SolitaireTileInfo", true);
}

// FUNCTION: MAHJONG 0x0101b5cb
void SolitaireTileInfo::ResetSpritePtr()
{
    TileGrid* grid = GameSolitaire::G->m_tileGrid;
    m_shadowSprite = static_cast<NodeSprite*>(grid->GetWidget((Str(L"Shadow") + Str(spriteName.text)).text));
    m_mainSprite = static_cast<NodeSprite*>(grid->GetWidget(spriteName.text));
    m_selectSprite = static_cast<NodeSprite*>(grid->GetWidget((Str(L"Select") + Str(spriteName.text)).text));
    m_overSprite = static_cast<NodeSprite*>(grid->GetWidget((Str(L"Over") + Str(spriteName.text)).text));
    m_hintSprite = static_cast<NodeSprite*>(grid->GetWidget((Str(L"Hint") + Str(spriteName.text)).text));
    m_mainSprite->RemoveAllListeners();
    m_mainSprite->AddListener(this);
    m_mainSprite->interactive = true;
    m_mainSprite->handlesDirectionalFocus = true;
}

// FUNCTION: MAHJONG 0x0101b79b
void SolitaireTileInfo::UpdateAccessibility()
{
    m_mainSprite->SetAccessible(true, 0x2b);
    unsigned int height = m_mainSprite->height;
    unsigned int width = m_mainSprite->width;
    int y = m_mainSprite->y;
    int x = m_mainSprite->x;
    m_mainSprite->SetOverriddenBoundingBox(x + 5, y + 5, width - 15, height - 15);
    m_mainSprite->useOriginalBoundsForHitTest = true;
    Str tileName = TileInfo::IdToDescriptiveString(id);
    const wchar_t* hint = L"";
    if (m_hintSprite->visible)
        hint = LocalizeMessage(L"|54650|TileButton|- Hinted");
    wchar_t* name =
        LocalizeMessage(L"|63257|TileButton|Tile Column %1!d! Row %2!d! Height %3!d!: %4 %5// TileButton Name",
                        (xPos >> 1) + 1, (yPos >> 1) + 1, zPos + 1, tileName.text, hint);
    m_mainSprite->SetAccessName(name);
    LocalFree(name);
    wchar_t* description =
        LocalizeMessage(L"|63257|TileButton|Tile Column %1!d! Row %2!d! Height %3!d!: %4 %5// TileButton Name",
                        (xPos >> 1) + 1, (yPos >> 1) + 1, zPos + 1, tileName.text, hint);
    m_mainSprite->SetAccessDescription(description);
    LocalFree(description);
    wchar_t* action = LocalizeMessage(L"|51438|TileButton|Push//TileButton Default Action");
    m_mainSprite->SetAccessDefaultAction(action);
    LocalFree(action);
}

// FUNCTION: MAHJONG 0x0101f3fd
void SolitaireTileInfo::HandleEvent(Event* event)
{
    if (GameSolitaire::G->m_tileGrid->m_movementAnimations.count)
    {
        if (event->type == 4)
            GameSolitaire::G->m_tileGrid->FinishMovementAnimations();
        return;
    }

    switch (event->type)
    {
    case 18:
        m_focused = false;
        GameSolitaire::G->m_tileGrid->UpdateTile(index);
        return;
    case 4:
    {
        if (GameSolitaire::G->m_tileGrid->m_hoveredTile)
            return;
        if (static_cast<Event_Mouse*>(event)->button == 0)
        {
            if (!GameSolitaire::G->m_tileGrid->IsFree(this, 0))
                GameSolitaire::G->m_tileGrid->SelectTile(this, true);
            return;
        }
        GameSolitaire::G->m_tileGrid->SelectTile(this, false);
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        return;
    }
    case 7:
    {
        GameSolitaire::G->m_tileGrid->m_hoveredTile = 0;
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        g_pUserInterface->ProcessMouseMove(true);
        return;
    }
    case 16:
    {
        static_cast<Event_FocusCheck*>(event)->covered = GameSolitaire::G->m_tileGrid->IsCompletelyCovered(this);
        if ((GameSolitaire::G->m_tileGrid->m_hoveredTile && this != GameSolitaire::G->m_tileGrid->m_hoveredTile) ||
            GameSolitaire::G->m_tileGrid->m_animationMgr.IsAnimationPlaying(TileAnimationWin))
        {
            static_cast<Event_FocusCheck*>(event)->accepted = 0;
            static_cast<Event_FocusCheck*>(event)->blocked = 1;
        }
        else
        {
            bool free = GameSolitaire::G->m_tileGrid->IsFree(this, 0);
            static_cast<Event_FocusCheck*>(event)->accepted = free;
            static_cast<Event_FocusCheck*>(event)->blocked = !free;
        }
        return;
    }
    case 17:
        if (GameSolitaire::G->m_tileGrid->IsFree(this, 0))
        {
            m_focused = true;
            GameSolitaire::G->m_tileGrid->UpdateTile(index);
        }
        return;
    case 19:
        if (!GameSolitaire::G->m_tileGrid->IsFree(this, 0))
            return;
        GameSolitaire::G->m_tileGrid->m_hoveredTile = this;
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        return;
    case 20:
    {
        SolitaireTileInfo* hovered = GameSolitaire::G->m_tileGrid->m_hoveredTile;
        GameSolitaire::G->m_tileGrid->m_hoveredTile = 0;
        if (this != hovered || removed)
            return;
        if (!GameSolitaire::G->m_tileGrid->IsFree(this, 0))
        {
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(6));
            GameSolitaire::G->ShowTip(Str(L"InvalidTileEdgeBlocked"));
            return;
        }
        if ((GetKeyState(VK_CONTROL) & 0xff00) == 0)
        {
            GameSolitaire::G->m_tileGrid->SelectTile(this, true);
            Str message = Str(L"tile clicked: ") + spriteName + Str(L", xPos: ") + ToString(static_cast<int>(xPos)) +
                          Str(L", yPos: ") + ToString(static_cast<int>(yPos)) + Str(L", zPos: ") +
                          ToString(static_cast<int>(zPos));
            Log(0x40u, message.text);
            Str positionMessage =
                Str(L"    x = ") + ToString(m_mainSprite->x) + Str(L", y = ") + ToString(m_mainSprite->y);
            Log(0x40u, positionMessage.text);
            Str childMessage = Str(L"    my child index = ") + ToString(m_mainSprite->GetMyChildIndex());
            Log(0x40u, childMessage.text);
            GameSolitaire::G->m_tileGrid->UpdateAllTiles();
            return;
        }
        GameSolitaire::G->m_tileGrid->SelectTile(this, false);
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        return;
    }
    case 24:
    {
        GameSolitaire::G->m_tileGrid->SelectTile(this, true);
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        return;
    }
    case 21:
    {
        GameSolitaire::G->m_tileGrid->m_hintVisible = false;
        GameSolitaire::G->m_tileGrid->UpdateAllTiles();
        static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = -1;
        int direction = static_cast<Event_FocusGetNodeAtDir*>(event)->direction;
        int bestDistance = 36;

        if (direction == 0)
        {
            int y = static_cast<int>(yPos);
            while (true)
            {
                y += 2;
                if (y >= 30)
                    break;
                for (int x = 0; x < 36; ++x)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, y);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        int distance = abs(static_cast<int>(top->xPos) - static_cast<int>(xPos));
                        if (distance < bestDistance)
                        {
                            bestDistance = distance;
                            static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = top->m_mainSprite->GetTabIndex();
                        }
                    }
                }
                if (static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex != -1)
                    return;
            }
            for (int fallbackY = 0; fallbackY < static_cast<int>(yPos); fallbackY += 2)
            {
                for (int x = 0; x < 36; ++x)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, fallbackY);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        int distance = abs(static_cast<int>(top->xPos) - static_cast<int>(xPos));
                        if (distance < bestDistance)
                        {
                            bestDistance = distance;
                            static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = top->m_mainSprite->GetTabIndex();
                        }
                    }
                }
                if (static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex != -1)
                    return;
            }
            return;
        }

        if (direction == 1)
        {
            int y = static_cast<int>(yPos);
            while (true)
            {
                y -= 2;
                if (y < 0)
                    break;
                for (int x = 0; x < 36; ++x)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, y);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        int distance = abs(static_cast<int>(top->xPos) - static_cast<int>(xPos));
                        if (distance < bestDistance)
                        {
                            bestDistance = distance;
                            static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = top->m_mainSprite->GetTabIndex();
                        }
                    }
                }
                if (static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex != -1)
                    return;
            }

            NodeBase* target = GameSolitaire::G->m_tileGrid->m_newGameButton;
            if (target && target->visible)
            {
                target = GameSolitaire::G->m_tileGrid->m_exitGameButton;
                if (target && target->visible)
                {
                    if (xPos < 14)
                        target = GameSolitaire::G->m_tileGrid->m_newGameButton;
                    static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = target->GetTabIndex();
                    return;
                }
            }

            if (yPos <= 30)
            {
                for (int fallbackY = 30; fallbackY >= static_cast<int>(yPos); fallbackY -= 2)
                {
                    for (int x = 0; x < 36; ++x)
                    {
                        SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, fallbackY);
                        if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                        {
                            int distance = abs(static_cast<int>(top->xPos) - static_cast<int>(xPos));
                            if (distance < bestDistance)
                            {
                                bestDistance = distance;
                                static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex =
                                    top->m_mainSprite->GetTabIndex();
                            }
                        }
                    }
                    if (static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex != -1)
                        break;
                }
            }
            return;
        }

        if (direction == 2)
        {
            int x = static_cast<int>(xPos) - 1;
            SolitaireTileInfo* target = 0;
            if (x >= 0)
            {
                while (true)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos);
                    SolitaireTileInfo* top2 = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos + 1);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        target = top;
                        if (this != top)
                            break;
                    }
                    if (GameSolitaire::G->m_tileGrid->IsFree(top2, 0) && this != top2)
                    {
                        target = top2;
                        break;
                    }
                    if (--x < 0)
                        break;
                }
            }
            if (!target)
            {
                if (xPos >= 36)
                    return;
                x = 36;
                while (true)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos);
                    SolitaireTileInfo* top2 = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos + 1);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        target = top;
                        if (this != top)
                            break;
                    }
                    if (GameSolitaire::G->m_tileGrid->IsFree(top2, 0) && this != top2)
                    {
                        target = top2;
                        break;
                    }
                    if (static_cast<unsigned int>(--x) <= xPos)
                        return;
                }
            }
            if (target)
                static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = target->m_mainSprite->GetTabIndex();
            return;
        }

        if (direction == 3)
        {
            int x = static_cast<int>(xPos) + 1;
            SolitaireTileInfo* target = 0;
            if (static_cast<unsigned int>(x) < 36)
            {
                while (true)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos);
                    SolitaireTileInfo* top2 = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos + 1);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        target = top;
                        if (this != top)
                            break;
                    }
                    if (GameSolitaire::G->m_tileGrid->IsFree(top2, 0) && this != top2)
                    {
                        target = top2;
                        break;
                    }
                    if (static_cast<unsigned int>(++x) >= 36)
                        break;
                }
            }
            if (!target)
            {
                if (xPos == 0)
                    return;
                x = 0;
                while (true)
                {
                    SolitaireTileInfo* top = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos);
                    SolitaireTileInfo* top2 = GameSolitaire::G->m_tileGrid->GetTopTileAtXY(x, yPos + 1);
                    if (GameSolitaire::G->m_tileGrid->IsFree(top, 0))
                    {
                        target = top;
                        if (this != top)
                            break;
                    }
                    if (GameSolitaire::G->m_tileGrid->IsFree(top2, 0) && this != top2)
                    {
                        target = top2;
                        break;
                    }
                    if (static_cast<unsigned int>(++x) >= xPos)
                        return;
                }
            }
            if (target)
                static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = target->m_mainSprite->GetTabIndex();
        }
    }
    }
}
