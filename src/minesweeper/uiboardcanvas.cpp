#include <new>
#include <math.h>
#include <wchar.h>
#include <windows.h>
#include "uiboardcanvas.h"
#include "uitile.h"
#include "board.h"
#include "delayedexplosion.h"
#include "util.h"
#include "strings.h"
#include "error.h"
#include "globals.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/tips.h"
#include "../purbleplace/timer.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/xmlnode.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"

// FUNCTION: MINESWEEPER 0x0101c525
int Game::GetUnflaggedMineCount()
{
    if (gameState == GameStateWon)
        return 0;
    return board->mineCount - board->flagCount;
}

// FUNCTION: MINESWEEPER 0x0101c538
UITileConstructionInfo::UITileConstructionInfo() {}

// FUNCTION: MINESWEEPER 0x0101c5c5
UITileConstructionInfo::~UITileConstructionInfo() {}

// FUNCTION: MINESWEEPER 0x0101c657
void UIBoardCanvas::PlayTileRevealSound(int numTilesRevealed)
{
    if (numTilesRevealed >= 10 && Game::G->soundEnabled)
        GameAudio::PlaySoundProto(3, false, 0);
}

// FUNCTION: MINESWEEPER 0x0101c67c
void UIBoardCanvas::ToggleFlag(UITile* tile)
{
    board->ToggleFlag(tile->column, tile->row);
    needsRefresh = true;
}

// FUNCTION: MINESWEEPER 0x0101c6a1
void UIBoardCanvas::ShowTipMessage(wchar_t* message)
{
    Log(0x1000000u, strShowtipmessage, message);
    if (Game::G->tipsEnabled)
        tipManager->ShowTipIfEnabled(message, false, false);
}

// FUNCTION: MINESWEEPER 0x0101c6e3
void UIBoardCanvas::HideTip()
{
    tipManager->HideTip(false);
}

// FUNCTION: MINESWEEPER 0x0101c6f1
void UIBoardCanvas::ClearHighlightTile()
{
    if (highlightedTile)
    {
        highlightedTile->SetHighlight(false);
        highlightedTile->focusNode->SetColor(0xffffff);
    }
}

// FUNCTION: MINESWEEPER 0x0101c718
void UIBoardCanvas::SetHighlightTile(UITile* tile)
{
    ClearHighlightTile();
    if (!Game::G->IsReadyForInput())
    {
        highlightedTile = 0;
        return;
    }
    highlightedTile = tile;
    if (tile->covered)
        tile->SetHighlight(true);
    else if (Game::G->userPrefersKeyboard)
        tile->focusNode->SetColor(0xd8d8d8);
}

// FUNCTION: MINESWEEPER 0x0101c772
void __stdcall PlayNewBoardSound()
{
    if (Game::G->soundEnabled)
        GameAudio::PlaySoundProto(4, false, 0);
}

// FUNCTION: MINESWEEPER 0x0101c942
UIBoardCanvas::UIBoardCanvas()
{
    showMines = false;
    highlightedTile = 0;
    secondaryRevealPreviewTile = 0;
    scanBarAnimationHandle = 0;
    explodeTile = 0;
    board = 0;
    boardOrigin = 0;
    boardRoot = 0;
    overlayRoot = 0;
    customBackRoot = 0;
    baseXml = 0;
    tipManager = 0;
    statusPanel = 0;
    tipsRoot = 0;
    scanBar = 0;
    timeLabelBack = 0;
    minesLabelBack = 0;
    mineImage = 0;
    timeImage = 0;
    timeLabel = 0;
    minesLabel = 0;
    font = 0;
    minBoardHeight = maxBoardHeight = 0;
    minBoardWidth = maxBoardWidth = 0;
    minMines = maxMines = maxMinesPercent = 0;
    tileSize = 0;
    loseTileColor = 0xff0000;
    largeBoardLoseSound = false;
    wchar_t* fontName = LocalizeMessage(strA50781UiSegoeUi);
    g_pTextRenderer->CreateDXFont(&font, 12, fontName, false, false, false);
    LocalFree(fontName);
    scanBarAnimation = 0;
    needsRefresh = false;
    g_pUserInterface->AddGlobalKeyHandler(this);
    g_pUserInterface->AddGlobalMouseHandler(this);
    explosionStartTime = 0.0;
}

// FUNCTION: MINESWEEPER 0x0101ca32
bool UIBoardCanvas::DoRevealAction(UITile* tile)
{
    Game::G->boardChanged = true;
    bool result = false;
    int count = Game::G->AttemptReveal(tile->column, tile->row);
    if (count <= 0)
    {
        explodeTile = tile;
        result = true;
    }
    else
    {
        PlayTileRevealSound(count);
    }
    needsRefresh = true;
    return result;
}

// FUNCTION: MINESWEEPER 0x0101ca84
UITile* UIBoardCanvas::FindTileWithBack(NodeBase* node)
{
    UITile* result = 0;
    for (unsigned int i = 0; !result && i < tiles.count; ++i)
    {
        for (unsigned int j = 0; !result && j < tiles.data[i]->count; ++j)
        {
            if (tiles.data[i]->data[j]->focusNode == node)
                result = tiles.data[i]->data[j];
        }
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x0101cace
void UIBoardCanvas::DoDisarmAction()
{
    scanBar->SetVisible(true);
    scanBar->interactive = true;
    scanBar->SetSize(tileSize * board->width, scanBar->height);
    scanBar->SetPosition(boardOrigin->x, scanBar->y);
    scanBar->SetPosition(scanBar->x, boardOrigin->y + tileSize * board->height);
    scanBarAnimationHandle = scanBar->AddAnimation(scanBarAnimation, false);
    scanBar->AddListener(this);
    scanBar->ResumeAnimation(scanBarAnimationHandle);
    for (unsigned int i = 0; i < tiles.count; ++i)
    {
        for (unsigned int j = 0; j < tiles.data[i]->count; ++j)
            tiles.data[i]->data[j]->QuickFadeOutFlag();
    }
    if (!Game::G->canSetAnimations)
        Game::G->RequestSkipAnimation();
}

// FUNCTION: MINESWEEPER 0x0101cb9c
void UIBoardCanvas::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::MouseDown:
    case Event::KeyDown:
        if (event->type == Event::MouseDown)
            Game::G->userPrefersKeyboard = false;
        if (event->type == Event::KeyDown)
        {
            unsigned short key = static_cast<Event_Key*>(event)->key;
            if (key == VK_LEFT || key == VK_RIGHT || key == VK_UP || key == VK_DOWN)
                Game::G->userPrefersKeyboard = true;
        }
        if (event->sender == 0)
        {
            if (event->type == Event::MouseDown && tipManager && tipManager->tipActive)
            {
                bool overTopLevel = false;
                if (g_pRenderManager && g_pUserInterface)
                {
                    for (unsigned int i = g_pRenderManager->topLevelNodes.count; i-- > 0;)
                    {
                        NodeBase* node = g_pRenderManager->topLevelNodes.data[i];
                        if (node && node->HitTest(g_pUserInterface->mouseX, g_pUserInterface->mouseY, true))
                        {
                            overTopLevel = true;
                            break;
                        }
                    }
                }
                if (overTopLevel)
                    return;
                tipManager->HideTip(false);
            }
            Game::G->RequestSkipAnimation();
            if (board && board->animations.count > 0)
            {
                board->FinishAnimations(this);
                GameAudio::StopSound(4, 0);
                if (event->type == Event::MouseDown)
                    static_cast<Event_Mouse*>(event)->handled = true;
            }
        }
        break;
    case Event::AnimationFrame:
    {
        Event_AnimationFrame* anim = static_cast<Event_AnimationFrame*>(event);
        if (anim->animationId == scanBarAnimationHandle)
        {
            scanBar->StopAnimation(scanBarAnimationHandle);
            scanBar->SetVisible(false);
            scanBar->interactive = false;
            scanBar->RemoveListener(this);
            Log(0x1000000u, strScanbarAnimati);
            scanBarAnimationHandle = 0;
        }
        break;
    }
    }
}

// FUNCTION: MINESWEEPER 0x0101cc71
bool UIBoardCanvas::IsDisarmComplete()
{
    return animatingTiles.count == 0 && scanBarAnimationHandle == 0;
}

// FUNCTION: MINESWEEPER 0x0101cc82
bool UIBoardCanvas::IsMineTripComplete()
{
    return delayedExplosions.count == 0 && delayedExplosionChecks.count == 0 && animatingTiles.count == 0;
}

// FUNCTION: MINESWEEPER 0x0101cc9e
void UIBoardCanvas::disarmTilesAtYPos(int y)
{
    if (y < 0 || y >= board->height)
        return;
    for (int x = 0; x < board->width; ++x)
    {
        UITile* tile = tiles.data[x]->data[y];
        if (board->mines->data[x]->data[y] && !tile->disarmAnimationBase)
        {
            tile->StartDisarmAnimation();
            animatingTiles.Add(tile);
        }
    }
}

// FUNCTION: MINESWEEPER 0x0101cd08
void UIBoardCanvas::RefreshLabels()
{
    int remaining = Game::G->GetUnflaggedMineCount();
    Str minesText;
    if (remaining < -99)
        minesText = Str::FromNumber(-99);
    else if (remaining > 999)
        minesText = Str::FromNumber(999);
    else
        minesText = Str::FromNumber(remaining);
    int elapsed = static_cast<int>(_floorf(Game::G->board->timeElapsed));
    Str timeText;
    if (elapsed < -99)
        timeText = Str::FromNumber(-99);
    else if (elapsed > 999)
        timeText = Str::FromNumber(999);
    else
        timeText = Str::FromNumber(elapsed);
    minesLabel->SetText(minesText.text);
    timeLabel->SetText(timeText.text);
    wchar_t* minesDesc = LocalizeMessage(strA43727AccMinesR, minesText.text);
    minesLabel->SetAccessDescription(minesDesc);
    LocalFree(minesDesc);
    wchar_t* timeDesc = LocalizeMessage(strA43410AccTimeEl, timeText.text);
    timeLabel->SetAccessDescription(timeDesc);
    LocalFree(timeDesc);
}

// FUNCTION: MINESWEEPER 0x0101ce5d
void UIBoardCanvas::GetBoardExtents(int& x1, int& x2, int& y1, int& y2)
{
    x1 = boardOrigin->x;
    x2 = x1 + tileSize * board->width;
    y1 = boardOrigin->y;
    y2 = y1 + tileSize * board->height;
}

// FUNCTION: MINESWEEPER 0x0101cea4
void UIBoardCanvas::doDelayedMineExplosion(int x, int y)
{
    float delay = static_cast<float>(GetRandom(0, 40)) * 0.01f;
    DelayedExplosion* explosion = new DelayedExplosion(x, y);
    explosion->timerId = g_pTimer->CreateTimedEvent(explosion, delay, this);
    explosion->timerActive = true;
    tiles.data[x]->data[y]->explosionQueued = true;
    delayedExplosions.Add(explosion);
}

// FUNCTION: MINESWEEPER 0x0101cf24
void UIBoardCanvas::removeDelayedExplosionChecker(DelayedExplosionCheck* checker)
{
    delayedExplosionChecks.FindRemove(checker);
}

// FUNCTION: MINESWEEPER 0x0101cf60
void UIBoardCanvas::removeDelayedExplosion(DelayedExplosion* explosion)
{
    delayedExplosions.FindRemove(explosion);
}

// FUNCTION: MINESWEEPER 0x0101cf9c
void UIBoardCanvas::removeAnimatingTile(UITile* tile)
{
    animatingTiles.FindRemove(tile);
}

// FUNCTION: MINESWEEPER 0x0101cfd8
void UIBoardCanvas::addExplosionChecker(int x, int y, int distance)
{
    if (delayedExplosionChecks.count < 100)
    {
        float delay = static_cast<float>(GetRandom(0, 3)) * 0.07f + 0.15f;
        DelayedExplosionCheck* checker = new DelayedExplosionCheck(x, y, distance);
        checker->timerId = g_pTimer->CreateTimedEvent(checker, delay, this);
        checker->timerActive = true;
        delayedExplosionChecks.Add(checker);
    }
}

// FUNCTION: MINESWEEPER 0x0101d055
bool UIBoardCanvas::IsMineUnexplodedDuringEnd()
{
    for (int x = 0; x < tiles.count; ++x)
    {
        Array<UITile*>* column = tiles.data[x];
        for (int y = 0; y < column->count; ++y)
        {
            if (board->mines->data[x]->data[y])
            {
                if (!column->data[y]->explosionQueued && column->data[y] != explodeTile)
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION: MINESWEEPER 0x0101d0cb
UITile* UIBoardCanvas::getTile(unsigned int x, unsigned int y)
{
    return tiles.data[x]->data[y];
}

// FUNCTION: MINESWEEPER 0x0101d0e6
void UIBoardCanvas::ShowHideUnrevealedNeighborTop(unsigned int x, unsigned int y, bool visible)
{
    ETileStatus status = board->tiles->data[x]->data[y];
    if (status == Covered || status == Question)
        getTile(x, y)->SetTopVisible(visible);
}

// FUNCTION: MINESWEEPER 0x0101d124
NodeSprite* UIBoardCanvas::createChildPanelBackSprite(Str& path)
{
    const wchar_t* name = path.text;
    NodeSprite* sprite = static_cast<NodeSprite*>(NodeBase::Create(name, customBackRoot));
    sprite->SetPosition(0, sprite->y);
    sprite->SetPosition(sprite->x, 0);
    sprite->animating = false;
    sprite->SetMaterial(g_pRenderManager->materials[1]);
    sprite->interactive = false;
    return sprite;
}

// FUNCTION: MINESWEEPER 0x0101d177
void UIBoardCanvas::setCanvasNodeAttributes(NodeBase* node, int x, int y, EDifficulty difficulty)
{
    if (minBoardWidth)
    {
        double shift = static_cast<double>(tileSize * (board->width - minBoardWidth) / 2);
        unsigned int parentWidth = customBackRoot->width;
        int centerOffset = x + parentWidth / 2;
        double offset;
        if (centerOffset > static_cast<int>(parentWidth) / 2)
            offset = shift * 0.699999988079071;
        else
            offset = shift * -0.699999988079071;
        int newX = centerOffset + static_cast<int>(offset);
        node->SetPosition(newX, node->y);
        node->SetPosition(node->x, y + customBackRoot->height);
    }
    node->interactive = false;
    node->SetMaterial(g_pRenderManager->materials[1]);
}

// FUNCTION: MINESWEEPER 0x0101d20f
void UIBoardCanvas::ClearAnimations()
{
    Log(0x1000000u, strClearAnimation);
    UITile::ClearRumble();
    if (scanBarAnimationHandle)
    {
        scanBar->RemoveAllAnimations();
        scanBar->SetVisible(false);
        scanBar->RemoveListener(this);
        scanBarAnimationHandle = 0;
    }
    for (unsigned int i = 0; i < delayedExplosionChecks.count; ++i)
    {
        DelayedExplosionCheck* checker = delayedExplosionChecks.data[i];
        if (!checker->handled)
        {
            delete delayedExplosionChecks.data[i];
            delayedExplosionChecks.data[i] = 0;
        }
    }
    delayedExplosionChecks.count = 0;
    for (unsigned int i = 0; i < delayedExplosions.count; ++i)
    {
        DelayedExplosion* explosion = delayedExplosions.data[i];
        if (!explosion->handled)
        {
            delete delayedExplosions.data[i];
            delayedExplosions.data[i] = 0;
        }
    }
    delayedExplosions.count = 0;
    for (unsigned int i = 0; i < animatingTiles.count; ++i)
    {
        animatingTiles.data[i]->RemoveExplosionAnimation();
        animatingTiles.data[i]->RemoveDisarmAnimation();
    }
    animatingTiles.count = 0;
}

// FUNCTION: MINESWEEPER 0x0101d2fb
bool UIBoardCanvas::DoSecondaryRevealAction(UITile* tile)
{
    bool result = true;
    const int column = tile->column;
    const int row = tile->row;
    bool invalidMove = false;
    bool flagsCorrect = false;
    int count = board->AttemptSecondaryReveal(column, row, invalidMove, flagsCorrect);
    if (!invalidMove)
    {
        if (!flagsCorrect)
        {
            for (int x = column - 1; !explodeTile && x <= column + 1; ++x)
            {
                for (int y = row - 1; !explodeTile && y <= row + 1; ++y)
                {
                    if (x >= 0 && x < board->width && y >= 0 && y < board->height && (x != column || y != row) &&
                        board->tiles->data[x]->data[y] != Flagged && board->mines->data[x]->data[y])
                        explodeTile = getTile(x, y);
                }
            }
            if (!explodeTile)
            {
                StrErr(Str(strCouldnTFindUnf), true);
            }
            else
            {
                result = false;
                DoRevealAction(explodeTile);
            }
        }
        needsRefresh = true;
    }
    else
    {
        if (Game::G->soundEnabled)
            GameAudio::PlaySoundProto(0, false, 0);
        if (Game::G->canSetAnimations)
            tile->StartInvalidMoveAnimation();
    }
    PlayTileRevealSound(count);
    return result;
}

// FUNCTION: MINESWEEPER 0x0101d454
void UIBoardCanvas::CheckForMineDisarm()
{
    if (scanBarAnimationHandle)
    {
        int y = (scanBar->y - boardOrigin->y) / tileSize;
        disarmTilesAtYPos(y);
    }
}

// FUNCTION: MINESWEEPER 0x0101d474
void UIBoardCanvas::SetAllTilesTopAlpha(unsigned int alpha)
{
    for (unsigned int x = 0; x < tiles.count; ++x)
    {
        for (unsigned int y = 0; y < tiles.data[x]->count; ++y)
            getTile(x, y)->SetTopAlpha(alpha);
    }
}

// FUNCTION: MINESWEEPER 0x0101d4bc
void UIBoardCanvas::Refresh(bool force)
{
    if (needsRefresh || force)
    {
        Log(0x1000000u, force ? strRefreshForced : strRefresh);
        int gameState = Game::G->gameState;
        unsigned int dirtyCount = 0;
        for (unsigned int x = 0; x < tiles.count; ++x)
        {
            for (unsigned int y = 0; y < tiles.data[x]->count; ++y)
            {
                if (!getTile(x, y)->dirty)
                    continue;
                ++dirtyCount;
                ETileStatus status = board->tiles->data[x]->data[y];
                if (!gameState && Game::G->canSetAnimations)
                    status = Empty;
                bool isMine = board->mines->data[x]->data[y];
                getTile(x, y)->Refresh(status, isMine, showMines, static_cast<EGameState>(gameState));
            }
        }
        RefreshLabels();
        if (board->height * board->width == board->mineCount + board->revealedCount)
            Game::G->DisarmBoard();
        Log(0x1000000u, strRefreshDoneDir, dirtyCount);
    }
    needsRefresh = false;
}

// FUNCTION: MINESWEEPER 0x0101d5f6
void UIBoardCanvas::MakeAllTilesDirty()
{
    for (unsigned int x = 0; x < tiles.count; ++x)
    {
        for (unsigned int y = 0; y < tiles.data[x]->count; ++y)
            getTile(x, y)->dirty = true;
    }
}

// FUNCTION: MINESWEEPER 0x0101d630
void UIBoardCanvas::SetShowMines(bool show)
{
    showMines = show;
    MakeAllTilesDirty();
}

// FUNCTION: MINESWEEPER 0x0101d644
void UIBoardCanvas::ShowTopsOnAllCoveredSquaresExcept(UITile* except)
{
    for (int x = 0; x < tiles.count; ++x)
    {
        for (int y = 0; y < tiles.data[x]->count; ++y)
        {
            UITile* tile = getTile(x, y);
            if (tile->covered)
                tile->SetTopVisible(tile != except || board->tiles->data[x]->data[y] == Flagged);
        }
    }
}

// FUNCTION: MINESWEEPER 0x0101d6b1
void UIBoardCanvas::cleanupTiles()
{
    highlightedTile = 0;
    secondaryRevealPreviewTile = 0;
    explodeTile = 0;
    for (int x = 0; x < tiles.count; ++x)
    {
        for (int y = 0; y < tiles.data[x]->count; ++y)
        {
            delete tiles.data[x]->data[y];
            tiles.data[x]->data[y] = 0;
        }
        delete tiles.data[x];
        tiles.data[x] = 0;
    }
    tiles.count = 0;
}

// FUNCTION: MINESWEEPER 0x0101d746
void UIBoardCanvas::cleanupBoardObjects()
{
    UITile::ClearRumble();
    HideTip();
    if (tipsRoot)
    {
        tipsRoot->DeleteSelf();
        tipsRoot = 0;
    }
    if (boardOrigin)
    {
        boardOrigin->DeleteSelf();
        boardOrigin = 0;
    }
    if (scanBar)
    {
        scanBar->DeleteSelf();
        scanBar = 0;
    }
    if (timeLabelBack)
    {
        timeLabelBack->DeleteSelf();
        timeLabelBack = 0;
    }
    if (minesLabelBack)
    {
        minesLabelBack->DeleteSelf();
        minesLabelBack = 0;
    }
    if (timeImage)
    {
        timeImage->DeleteSelf();
        timeImage = 0;
    }
    if (mineImage)
    {
        mineImage->DeleteSelf();
        mineImage = 0;
    }
    if (timeLabel)
    {
        timeLabel->DeleteSelf();
        timeLabel = 0;
    }
    if (minesLabel)
    {
        minesLabel->DeleteSelf();
        minesLabel = 0;
    }
    if (statusPanel)
    {
        statusPanel->DeleteSelf();
        statusPanel = 0;
    }
    for (unsigned int i = 0; i < customBackPieces.count; ++i)
        customBackPieces.data[i]->DeleteSelf();
    customBackPieces.count = 0;
    if (customBackRoot)
    {
        customBackRoot->DeleteSelf();
        customBackRoot = 0;
    }
    if (tipManager)
    {
        delete tipManager;
        tipManager = 0;
    }
}

// FUNCTION: MINESWEEPER 0x0101d834
void UIBoardCanvas::doMineExplosion(int x, int y, bool startChain)
{
    UITile* tile = tiles.data[x]->data[y];
    tile->StartExplosionAnimation();
    animatingTiles.Add(tile);
    int volume = 100;
    if (!startChain)
    {
        int random;
        if (GetRandom(0, 14) == 0)
            random = GetRandom(0, 20);
        else
            random = GetRandom(75, 90);
        volume = 100 - random;
    }
    if (!largeBoardLoseSound)
        Game::G->PlaySound(static_cast<ESound>(5), volume);
    if (startChain)
        addExplosionChecker(x, y, 1);
}

// FUNCTION: MINESWEEPER 0x0101d8bd
void UIBoardCanvas::disarmAnimationCompleted(UITile* tile)
{
    removeAnimatingTile(tile);
}

// FUNCTION: MINESWEEPER 0x0101d8c8
void UIBoardCanvas::clearExplosionCheckers()
{
    for (unsigned int i = 0; i < delayedExplosionChecks.count; ++i)
    {
        DelayedExplosionCheck* checker = delayedExplosionChecks.data[i];
        if (!checker->handled)
        {
            delete delayedExplosionChecks.data[i];
            delayedExplosionChecks.data[i] = 0;
        }
    }
    delayedExplosionChecks.count = 0;
}

// FUNCTION: MINESWEEPER 0x0101d90e
void UIBoardCanvas::ShowHideUnrevealedNeighborTops(UITile* tile, bool visible)
{
    int x = tile->column;
    int y = tile->row;
    int height = board->width;
    int width = board->height;
    if (x > 0)
    {
        if (y > 0)
            ShowHideUnrevealedNeighborTop(x - 1, y - 1, visible);
        ShowHideUnrevealedNeighborTop(x - 1, y, visible);
        if (y < width - 1)
            ShowHideUnrevealedNeighborTop(x - 1, y + 1, visible);
    }
    if (y > 0)
        ShowHideUnrevealedNeighborTop(x, y - 1, visible);
    ShowHideUnrevealedNeighborTop(x, y, visible);
    if (y < width - 1)
        ShowHideUnrevealedNeighborTop(x, y + 1, visible);
    if (x < height - 1)
    {
        if (y > 0)
            ShowHideUnrevealedNeighborTop(x + 1, y - 1, visible);
        ShowHideUnrevealedNeighborTop(x + 1, y, visible);
        if (y < width - 1)
            ShowHideUnrevealedNeighborTop(x + 1, y + 1, visible);
    }
}

// FUNCTION: MINESWEEPER 0x0101d9f1
bool UIBoardCanvas::attachCustomBack(unsigned int tileSizeValue)
{
    Log(0x1000000u, strAttachCustomBa);
    Str bottomCenter = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus));
    Str bottomLeftHorz = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_6));
    Str bottomLeftVert = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_7));
    Str bottomRightHorz = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_2));
    Str bottomRightVert = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_3));
    Str topCenter = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_0));
    Str topLeftHorz = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_9));
    Str topLeftVert = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_1));
    Str topRightHorz = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_8));
    Str topRightVert = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_4));
    Str centerLeft = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_10));
    Str centerRight = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelcus_5));

    NodeBase* topCenterSprite = createChildPanelBackSprite(topCenter);
    NodeBase* bottomCenterSprite = createChildPanelBackSprite(bottomCenter);
    NodeBase* centerLeftSprite = createChildPanelBackSprite(centerLeft);
    NodeBase* centerRightSprite = createChildPanelBackSprite(centerRight);
    NodeBase* bottomLeftHorzSprite = createChildPanelBackSprite(bottomLeftHorz);
    NodeBase* bottomLeftVertSprite = createChildPanelBackSprite(bottomLeftVert);
    NodeBase* bottomRightHorzSprite = createChildPanelBackSprite(bottomRightHorz);
    NodeBase* bottomRightVertSprite = createChildPanelBackSprite(bottomRightVert);
    NodeBase* topLeftHorzSprite = createChildPanelBackSprite(topLeftHorz);
    NodeBase* topLeftVertSprite = createChildPanelBackSprite(topLeftVert);
    NodeBase* topRightHorzSprite = createChildPanelBackSprite(topRightHorz);
    NodeBase* topRightVertSprite = createChildPanelBackSprite(topRightVert);

    if (!bottomCenterSprite || !bottomLeftHorzSprite || !bottomLeftVertSprite || !bottomRightHorzSprite ||
        !bottomRightVertSprite || !topCenterSprite || !topLeftHorzSprite || !topLeftVertSprite || !topRightHorzSprite ||
        !topRightVertSprite || !centerLeftSprite || !centerRightSprite)
    {
        StrErr(Str(strCouldnTLoadCus), true);
        return false;
    }
    customBackPieces.Add(bottomCenterSprite);
    customBackPieces.Add(bottomLeftHorzSprite);
    customBackPieces.Add(bottomLeftVertSprite);
    customBackPieces.Add(bottomRightHorzSprite);
    customBackPieces.Add(bottomRightVertSprite);
    customBackPieces.Add(topCenterSprite);
    customBackPieces.Add(topLeftHorzSprite);
    customBackPieces.Add(topLeftVertSprite);
    customBackPieces.Add(topRightHorzSprite);
    customBackPieces.Add(topRightVertSprite);
    customBackPieces.Add(centerLeftSprite);
    customBackPieces.Add(centerRightSprite);

    int boardWidth = tileSizeValue * board->width;
    int boardHeight = tileSizeValue * board->height;
    int extraHeight = bottomCenterSprite->height + topCenterSprite->height;
    int totalWidth = boardWidth + centerLeftSprite->width + centerRightSprite->width;
    int totalHeight = boardHeight + extraHeight;
    customBackRoot->SetSize(totalWidth, customBackRoot->height);
    customBackRoot->SetSize(customBackRoot->width, totalHeight);
    bottomCenterSprite->SetPosition(bottomLeftHorzSprite->width + bottomLeftVertSprite->width, bottomCenterSprite->y);
    bottomCenterSprite->SetPosition(bottomCenterSprite->x, totalHeight - bottomCenterSprite->height);
    bottomLeftHorzSprite->SetPosition(bottomLeftVertSprite->width, bottomLeftHorzSprite->y);
    bottomLeftHorzSprite->SetPosition(bottomLeftHorzSprite->x, totalHeight - bottomLeftHorzSprite->height);
    bottomLeftVertSprite->SetPosition(0, bottomLeftVertSprite->y);
    bottomLeftVertSprite->SetPosition(bottomLeftVertSprite->x, totalHeight - bottomLeftVertSprite->height);
    bottomRightHorzSprite->SetPosition(totalWidth - bottomRightVertSprite->width - bottomRightHorzSprite->width,
                                       bottomRightHorzSprite->y);
    bottomRightHorzSprite->SetPosition(bottomRightHorzSprite->x, totalHeight - bottomRightHorzSprite->height);
    bottomRightVertSprite->SetPosition(totalWidth - bottomRightVertSprite->width, bottomRightVertSprite->y);
    bottomRightVertSprite->SetPosition(bottomRightVertSprite->x, totalHeight - bottomRightVertSprite->height);
    topCenterSprite->SetPosition(topLeftHorzSprite->width, topCenterSprite->y);
    topCenterSprite->SetPosition(topCenterSprite->x, 0);
    topLeftHorzSprite->SetPosition(0, topLeftHorzSprite->y);
    topLeftHorzSprite->SetPosition(topLeftHorzSprite->x, 0);
    topLeftVertSprite->SetPosition(0, topLeftVertSprite->y);
    topLeftVertSprite->SetPosition(topLeftVertSprite->x, topLeftHorzSprite->height);
    topRightHorzSprite->SetPosition(totalWidth - topRightHorzSprite->width, topRightHorzSprite->y);
    topRightHorzSprite->SetPosition(topRightHorzSprite->x, 0);
    topRightVertSprite->SetPosition(totalWidth - topRightVertSprite->width, topRightVertSprite->y);
    topRightVertSprite->SetPosition(topRightVertSprite->x, topRightHorzSprite->height);
    centerLeftSprite->SetPosition(0, centerLeftSprite->y);
    centerLeftSprite->SetPosition(centerLeftSprite->x, topLeftHorzSprite->height + topLeftVertSprite->height);
    centerRightSprite->SetPosition(totalWidth - centerRightSprite->width, centerRightSprite->y);
    centerRightSprite->SetPosition(centerRightSprite->x, topRightHorzSprite->height + topRightVertSprite->height);
    topCenterSprite->SetSize(topRightHorzSprite->x - topCenterSprite->x, topCenterSprite->height);
    bottomCenterSprite->SetSize(bottomRightHorzSprite->x - bottomCenterSprite->x, bottomCenterSprite->height);
    centerLeftSprite->SetSize(centerLeftSprite->width, bottomLeftVertSprite->y - centerLeftSprite->y);
    centerRightSprite->SetSize(centerRightSprite->width, bottomRightVertSprite->y - centerRightSprite->y);
    return true;
}

// FUNCTION: MINESWEEPER 0x0101e141
UIBoardCanvas::~UIBoardCanvas()
{
    Log(0x1000000u, strDestroyCanvas);
    g_pUserInterface->RemoveGlobalKeyHandler(this);
    g_pUserInterface->RemoveGlobalMouseHandler(this);
    ClearAnimations();
    cleanupBoardObjects();
    clearExplosionCheckers();
    cleanupTiles();
    UITile::DestroyBaseNodes();
    boardRoot->DeleteSelf();
    overlayRoot->DeleteSelf();
}

// FUNCTION: MINESWEEPER 0x0101e1f6
void UIBoardCanvas::Update()
{
    if (Game::G->gameState != GameStatePlaying)
        return;
    if (explodeTile)
    {
        showMines = true;
        needsRefresh = true;
        MakeAllTilesDirty();
        explodeTile->top->SetColor(loseTileColor);
    }
    if (needsRefresh)
    {
        Log(0x1000000u, strRefresh);
        int gameState = Game::G->gameState;
        unsigned int dirtyCount = 0;
        for (unsigned int x = 0; x < tiles.count; ++x)
        {
            for (unsigned int y = 0; y < tiles.data[x]->count; ++y)
            {
                if (!getTile(x, y)->dirty)
                    continue;
                ++dirtyCount;
                ETileStatus status = board->tiles->data[x]->data[y];
                if (!gameState && Game::G->canSetAnimations)
                    status = Empty;
                bool isMine = board->mines->data[x]->data[y];
                getTile(x, y)->Refresh(status, isMine, showMines, static_cast<EGameState>(gameState));
            }
        }
        RefreshLabels();
        if (board->height * board->width == board->mineCount + board->revealedCount)
            Game::G->DisarmBoard();
        Log(0x1000000u, strRefreshDoneDir, dirtyCount);
    }
    bool hasExplosion = explodeTile != 0;
    needsRefresh = false;
    if (hasExplosion)
    {
        g_pRenderManager->Render(true);
        Game::G->ExplodeBoard();
    }
}

// FUNCTION: MINESWEEPER 0x0101e377
void UIBoardCanvas::DoMineExplodeAction()
{
    explosionStartTime = static_cast<double>(GetTickCount()) / 1000.0;
    doMineExplosion(explodeTile->column, explodeTile->row, true);
}

// FUNCTION: MINESWEEPER 0x0101e3ba
bool UIBoardCanvas::CreateAllTiles(UITileConstructionInfo& info, int width, int height)
{
    Log(0x1000000u, strCreateTiles);
    cleanupTiles();
    Str frameText = Str::FromNumber(info.tileSize);
    for (int x = 0; x < width; ++x)
    {
        tiles.Add(new Array<UITile*>(height));
        for (int y = 0; y < height; ++y)
            tiles.data[x]->Add(new UITile(info, x, y));
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101e47b
bool UIBoardCanvas::explodeMinesWithDist(int x, int y, int distance)
{
    bool result = true;
    int width = board->width;
    int height = board->height;
    if (!IsMineUnexplodedDuringEnd())
    {
        clearExplosionCheckers();
        result = false;
    }
    int minX = x - distance;
    int maxX = x + distance;
    int minY = y - distance;
    int maxY = y + distance;
    if (minX < 0)
        minX = 0;
    if (maxX >= width)
        maxX = width - 1;
    if (minY < 0)
        minY = 0;
    if (maxY >= height)
        maxY = height - 1;
    for (int i = minX; i <= maxX; ++i)
    {
        for (int j = minY; j <= maxY; ++j)
        {
            UITile* tile = tiles.data[i]->data[j];
            if (!tile->explosionQueued && board->mines->data[i]->data[j])
            {
                if (i != x || y != j)
                {
                    int dx = (i > x) ? (i - x) : (x - i);
                    int dy = (j > y) ? (j - y) : (y - j);
                    if (static_cast<double>(distance) > sqrt(static_cast<double>(dx * dx + dy * dy)))
                        doDelayedMineExplosion(i, j);
                }
            }
        }
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x0101e5c4
void UIBoardCanvas::UpdateSecondaryRevealPreview(UITile* tile)
{
    if (secondaryRevealPreviewTile)
        ShowHideUnrevealedNeighborTops(secondaryRevealPreviewTile, true);
    secondaryRevealPreviewTile = tile;
    if (tile)
        ShowHideUnrevealedNeighborTops(tile, false);
}

// FUNCTION: MINESWEEPER 0x0101e61b
bool UIBoardCanvas::Reset(Board* newBoard, const XmlNode* boardStyleXml, const XmlNode* gameStyleXml,
                          EDifficulty difficulty, const XmlNode* xml, bool reload)
{
    Log(0x1000000u, strResetUiBoardCa);
    bool artLoaded = false;
    if (reload)
    {
        ClearAnimations();
        explodeTile = 0;
        showMines = false;
        MakeAllTilesDirty();
        if (highlightedTile)
        {
            highlightedTile->highlight->SetVisible(false);
            highlightedTile = 0;
        }
        cleanupTiles();
        g_pUserInterface->ClearFocus();
    }
    board = newBoard;
    tileSize = baseXml->GetXmlInt(strSharedTilesize, 0);
    if (!xml)
    {
        Log(0x1000000u, strLoadArt);
        if (reload)
        {
            cleanupBoardObjects();
            UITile::DestroyBaseNodes();
        }
        minBoardHeight = baseXml->GetXmlInt(strSharedMinboard, 0);
        maxBoardHeight = baseXml->GetXmlInt(strSharedMaxboard, 0);
        minBoardWidth = baseXml->GetXmlInt(strSharedMinboard_0, 0);
        maxBoardWidth = baseXml->GetXmlInt(strSharedMaxboard_0, 0);
        minMines = baseXml->GetXmlInt(strSharedMinmines, 0);
        maxMines = baseXml->GetXmlInt(strSharedMaxmines, 0);
        maxMinesPercent = baseXml->GetXmlInt(strSharedMaxmines_0, 0);
        GameAudio::LoadGameAudio(gameStyleXml->XPathElementSearchSingle(strAudio), true);

        Str layoutPath(strLayouts);
        layoutPath += EDifficultyToStr(Custom);
        layoutPath += strLayout;

        Str scanBarPath = XmlUtil::GetStrFromXml(baseXml, Str(strSharedDisarmsc_0));
        Str numberPanelPath = XmlUtil::GetStrFromXml(boardStyleXml, Str(strNumberpanelspr));
        Str panelMinePath = XmlUtil::GetStrFromXml(gameStyleXml, Str(strPanelminesprit));
        Str panelClockPath = XmlUtil::GetStrFromXml(baseXml, Str(strSharedPanelclo));

        loseTileColor = boardStyleXml->GetXmlHex(strLosetilecolor, 0);
        NodeBase* origin = NodeBase::CreateFromType(strBase, boardRoot, true);
        boardOrigin = origin;
        origin->SetAccessible(false, 0x3b);
        scanBar = static_cast<NodeSprite*>(NodeBase::Create(scanBarPath.text, boardRoot));
        NodeBase* customRoot = NodeBase::CreateFromType(strBase, boardRoot, true);
        customBackRoot = customRoot;
        attachCustomBack(tileSize);
        NodeBase* panel = NodeBase::CreateFromType(strBase, boardRoot, true);
        statusPanel = panel;
        wchar_t* statusText = LocalizeMessage(strA51718AccStatus);
        panel->SetAccessible(true, 0x14);
        panel->SetAccessName(statusText);
        panel->SetAccessDescription(statusText);
        LocalFree(statusText);
        panel->interactive = false;
        panel->SetSize(customRoot->width, panel->height);
        panel->SetSize(panel->width, customRoot->height);
        timeLabelBack = NodeBase::Create(numberPanelPath.text, statusPanel);
        minesLabelBack = NodeBase::Create(numberPanelPath.text, statusPanel);
        timeImage = NodeBase::Create(panelClockPath.text, statusPanel);
        mineImage = NodeBase::Create(panelMinePath.text, statusPanel);
        timeLabel = static_cast<NodeLabel*>(NodeBase::CreateFromType(strLabel, statusPanel, true));
        minesLabel = static_cast<NodeLabel*>(NodeBase::CreateFromType(strLabel, statusPanel, true));
        wchar_t* timeName = LocalizeMessage(strA54387AccTimeAc);
        timeLabel->SetAccessName(timeName);
        LocalFree(timeName);
        wchar_t* minesName = LocalizeMessage(strA46872AccMinesR);
        minesLabel->SetAccessName(minesName);
        LocalFree(minesName);
        tipsRoot = NodeBase::CreateFromType(strBase, overlayRoot, true);
        tipManager = new TipManager(gameStyleXml->XPathElementSearchSingle(strTips), tipsRoot, true);
        tipManager->playAnimations = Game::G->canSetAnimations;

        Str scanBarAnimPath = XmlUtil::GetStrFromXml(baseXml, Str(strSharedDisarmsc));
        scanBarAnimation = ResourceAnimation::Create(scanBarAnimPath.text, scanBarAnimPath.length + 1);
        scanBar->SetVisible(false);
        scanBar->animating = false;
        scanBar->looping = false;
        scanBar->interactive = false;
        scanBar->SetCurrentFrame(0);
        scanBar->SetMaterial(g_pRenderManager->materials[1]);

        Str key(layoutPath);
        key = layoutPath;
        key += strTimelabelbackY;
        int y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strTimelabelbackX;
        int x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(timeLabelBack, x, y, difficulty);

        key = layoutPath;
        key += strMineslabelback_0;
        y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strMineslabelback;
        x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(minesLabelBack, x, y, difficulty);

        key = layoutPath;
        key += strTimeimageY;
        y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strTimeimageX;
        x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(timeImage, x, y, difficulty);

        key = layoutPath;
        key += strMineimageY;
        y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strMineimageX;
        x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(mineImage, x, y, difficulty);

        key = layoutPath;
        key += strTimelabelY;
        y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strTimelabelX;
        x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(timeLabel, x, y, difficulty);
        timeLabel->SetFont(font);
        key = layoutPath;
        key += strTimelabelWidth;
        timeLabel->SetSize(baseXml->GetXmlInt(key.text, 0), timeLabel->height);
        key = layoutPath;
        key += strTimelabelHeigh;
        timeLabel->SetSize(timeLabel->width, baseXml->GetXmlInt(key.text, 0));
        timeLabel->SetColor(boardStyleXml->GetXmlHex(strPanellabeltext, 0));
        timeLabel->SetJustify(64);

        key = layoutPath;
        key += strMineslabelY;
        y = baseXml->GetXmlInt(key.text, 0);
        key = layoutPath;
        key += strMineslabelX;
        x = baseXml->GetXmlInt(key.text, 0);
        setCanvasNodeAttributes(minesLabel, x, y, difficulty);
        minesLabel->SetFont(font);
        key = layoutPath;
        key += strMineslabelWidt;
        minesLabel->SetSize(baseXml->GetXmlInt(key.text, 0), minesLabel->height);
        key = layoutPath;
        key += strMineslabelHeig;
        minesLabel->SetSize(minesLabel->width, baseXml->GetXmlInt(key.text, 0));
        minesLabel->SetColor(boardStyleXml->GetXmlHex(strPanellabeltext, 0));
        minesLabel->SetJustify(64);

        key = layoutPath;
        key += strTilesetX;
        int originX = baseXml->GetXmlInt(key.text, -1);
        key = layoutPath;
        key += strTilesetY;
        int originY = baseXml->GetXmlInt(key.text, -1);
        boardOrigin->SetPosition(originX, originY);
        largeBoardLoseSound = gameStyleXml->GetXmlBool(strPlayonlyfirstl, false);
        customRoot->interactive = false;
        artLoaded = true;
    }

    UITileConstructionInfo info;
    info.parent = boardOrigin;
    info.canvas = this;
    info.rowCount = board->height;
    const XmlNode* boardStyle = boardStyleXml;
    const XmlNode* gameStyle = gameStyleXml;
    info.path0 = XmlUtil::GetStrFromXml(boardStyle, Str(strNormaltilespri));
    info.path1 = XmlUtil::GetStrFromXml(boardStyle, Str(strHilitetilespri));
    info.path2 = XmlUtil::GetStrFromXml(boardStyle, Str(strPressedtilespr));
    info.path3 = XmlUtil::GetStrFromXml(gameStyle, Str(strMinexml));
    info.path4 = XmlUtil::GetStrFromXml(boardStyle, Str(strFlagxml));
    info.path5 = XmlUtil::GetStrFromXml(boardStyle, Str(strXxml));
    info.path6 = XmlUtil::GetStrFromXml(boardStyle, Str(strQuestionmarkxm));
    info.path7 = XmlUtil::GetStrFromXml(boardStyle, Str(strNumbersxml));
    info.path8 = XmlUtil::GetStrFromXml(boardStyle, Str(strTileshadowuppe));
    info.path9 = XmlUtil::GetStrFromXml(boardStyle, Str(strTileshadowleft));
    info.mineExplodeXOffset = gameStyle->GetXmlInt(strMineexplodexof, 0);
    info.mineExplodeYOffset = gameStyle->GetXmlInt(strMineexplodeyof, 0);
    info.labelXOffset = baseXml->GetXmlInt(strSharedLabelxof, 0);
    info.labelYOffset = baseXml->GetXmlInt(strSharedLabelyof, 0);
    info.labelWidth = baseXml->GetXmlInt(strSharedLabelwid, 0);
    info.labelHeight = baseXml->GetXmlInt(strSharedLabelhei, 0);
    info.tileWidth = baseXml->GetXmlInt(strSharedMaxboard_0, 0);
    info.tileSize = tileSize;
    info.frameOffsetX = (maxBoardWidth - board->width) / 2;
    info.frameOffsetY = (maxBoardHeight - board->height) / 2;

    Str badGuessAnim = XmlUtil::GetStrFromXml(gameStyle, Str(strBadguessanimxm));
    Str disarmAnim = XmlUtil::GetStrFromXml(boardStyle, Str(strDisarmanimxml));
    Str disarmAnimSpec = XmlUtil::GetStrFromXml(boardStyle, Str(strDisarmanimspec));
    Str alphaPulseSpec = XmlUtil::GetStrFromXml(baseXml, Str(strSharedAlphaqui_0));
    Str alphaFadeOut = XmlUtil::GetStrFromXml(baseXml, Str(strSharedAlphaqui_1));
    Str badGuessAnimSpec = XmlUtil::GetStrFromXml(gameStyle, Str(strBadguessanimsp));
    Str alphaFadeIn = XmlUtil::GetStrFromXml(baseXml, Str(strSharedAlphaqui));
    Str scanBarPath = XmlUtil::GetStrFromXml(baseXml, Str(strSharedDisarmsc_0));

    UITile::ResetBase();
    UITile::InitBaseNodes(info, badGuessAnim, disarmAnim, disarmAnimSpec, alphaPulseSpec, alphaFadeIn, alphaFadeOut,
                          badGuessAnimSpec);
    CreateAllTiles(info, board->width, board->height);
    UITile::MoveBackRowsToBack(info);
    RefreshLabels();
    if (artLoaded)
    {
        if (Game::G->animationsEnabled && !board->revealsAttempted)
            SetAllTilesTopAlpha(255);
        Refresh(true);
        g_pRenderManager->Render(true);
        Engine_SetLayout(statusPanel->width, statusPanel->height, false);
        g_pRenderManager->Render(true);
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101f834
bool UIBoardCanvas::Initialize(const XmlNode* xml, NodeBase* scene, Board* newBoard, const XmlNode* boardStyleXml,
                               const XmlNode* gameStyleXml)
{
    Log(0x1000000u, strInitializingUi);
    needsRefresh = true;
    boardRoot = NodeBase::CreateFromType(strBase, scene, true);
    overlayRoot = NodeBase::CreateFromType(strBase, scene, true);
    boardRoot->SetAccessible(false, 0x3b);
    overlayRoot->SetAccessible(false, 0x3b);
    baseXml = xml;
    EDifficulty difficulty = newBoard->difficulty;
    if (Reset(newBoard, boardStyleXml, gameStyleXml, difficulty, 0, false))
        return true;
    return false;
}
