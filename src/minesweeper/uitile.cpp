#include <new>
#include <wchar.h>
#include <windows.h>
#include "uitile.h"
#include "uiboardcanvas.h"
#include "util.h"
#include "strings.h"
#include "error.h"
#include "board.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/widgets.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/state.h"
#include "../purbleplace/timer.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/audio.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"

// GLOBAL: MINESWEEPER 0x010711c0
Array<NodeBase*> UITile::_backContainerRows;
// GLOBAL: MINESWEEPER 0x010711d0
Array<NodeSprite*> UITile::_backSpriteRowBases;
// GLOBAL: MINESWEEPER 0x010711e0
Array<NodeSprite*> UITile::_accessibilityGroups;

// GLOBAL: MINESWEEPER 0x010738a4
bool UITile::_bothButtonsWereDown;
// GLOBAL: MINESWEEPER 0x010738a5
bool UITile::_mouseDownWasCanceled;
// GLOBAL: MINESWEEPER 0x010738a8
UITile* UITile::_pMouseEnterNode;
// GLOBAL: MINESWEEPER 0x010738ac
int UITile::_leftRumbleCount;
// GLOBAL: MINESWEEPER 0x010738b0
int UITile::_rightRumbleCount;
// GLOBAL: MINESWEEPER 0x010738b4
int UITile::_tileWidth;
// GLOBAL: MINESWEEPER 0x010738b8
int UITile::_tileSize;
// GLOBAL: MINESWEEPER 0x010738bc
unsigned int UITile::_alphaQuickPulseAnimationId;
// GLOBAL: MINESWEEPER 0x010738c0
unsigned int UITile::_alphaQuickFadeOutAnimationId;
// GLOBAL: MINESWEEPER 0x010738c4
unsigned int UITile::_alphaQuickFadeInAnimationId;
// GLOBAL: MINESWEEPER 0x010738c8
unsigned int UITile::_disarmFrameControlAnimationId;
// GLOBAL: MINESWEEPER 0x010738cc
unsigned int UITile::_explosionControlAnimationId;
// GLOBAL: MINESWEEPER 0x010738d0
int UITile::_mineExplodeXOffset;
// GLOBAL: MINESWEEPER 0x010738d4
int UITile::_mineExplodeYOffset;
// GLOBAL: MINESWEEPER 0x010738d8
UITile* UITile::_mouseDragNode;
// GLOBAL: MINESWEEPER 0x010738dc
NodeSprite* UITile::_pExplosionAnimatedSpriteBase;
// GLOBAL: MINESWEEPER 0x010738e0
NodeSprite* UITile::_pDisarmAnimatedSpriteBase;
// GLOBAL: MINESWEEPER 0x010738e4
NodeSprite* UITile::_pHighlightSpriteBase;
// GLOBAL: MINESWEEPER 0x010738e8
NodeSprite* UITile::_pTopSpriteBase;
// GLOBAL: MINESWEEPER 0x010738ec
NodeSprite* UITile::_pFlagSpriteBase;
// GLOBAL: MINESWEEPER 0x010738f0
NodeSprite* UITile::_pMineSpriteBase;
// GLOBAL: MINESWEEPER 0x010738f4
NodeSprite* UITile::_pBadGuessSpriteBase;
// GLOBAL: MINESWEEPER 0x010738f8
NodeSprite* UITile::_pQuestionMarkSpriteBase;
// GLOBAL: MINESWEEPER 0x010738fc
NodeSprite* UITile::_pNumberSpriteBase;
// GLOBAL: MINESWEEPER 0x01073900
NodeSprite* UITile::_pUpperShadowBase;
// GLOBAL: MINESWEEPER 0x01073904
NodeSprite* UITile::_pLeftShadowBase;
// GLOBAL: MINESWEEPER 0x01073908
NodeBase* UITile::_pShadowLayerContainer;
// GLOBAL: MINESWEEPER 0x0107390c
NodeBase* UITile::_pLabelLayerContainer;
// GLOBAL: MINESWEEPER 0x01073910
NodeBase* UITile::_pTopLayerContainer;
// GLOBAL: MINESWEEPER 0x01073914
NodeBase* UITile::_pHighlightLayerContainer;
// GLOBAL: MINESWEEPER 0x01073918
NodeBase* UITile::_pFlagLayerContainer;
// GLOBAL: MINESWEEPER 0x0107391c
NodeBase* UITile::_pXLayerContainer;
// GLOBAL: MINESWEEPER 0x01073920
NodeBase* UITile::_pAnimLayerContainer;

// FUNCTION: MINESWEEPER 0x010214ed
NodeSprite* UITile::ShowMine()
{
    if (!mine)
    {
        mine = _pMineSpriteBase->Copy();
        mine->SetPosition(_tileSize * column, mine->y);
        mine->SetPosition(mine->x, _tileSize * row);
        mine->interactive = false;
        mine->SetVisible(true);
    }
    return mine;
}

// FUNCTION: MINESWEEPER 0x01021547
void UITile::RemoveMine()
{
    if (mine)
    {
        mine->DeleteSelf();
        mine = 0;
    }
}

// FUNCTION: MINESWEEPER 0x0102155e
NodeSprite* UITile::ShowFlag()
{
    if (!flag)
    {
        flag = _pFlagSpriteBase->Copy();
        flag->SetPosition(_tileSize * column, flag->y);
        flag->SetPosition(flag->x, _tileSize * row);
        flag->interactive = false;
        flag->SetVisible(true);
    }
    return flag;
}

// FUNCTION: MINESWEEPER 0x010215b8
void UITile::RemoveFlag()
{
    if (flag)
    {
        flag->DeleteSelf();
        flag = 0;
    }
}

// FUNCTION: MINESWEEPER 0x010215cf
NodeSprite* UITile::ShowBadGuess()
{
    if (!badGuess)
    {
        badGuess = _pBadGuessSpriteBase->Copy();
        badGuess->SetPosition(_tileSize * column + 1, badGuess->y);
        badGuess->SetPosition(badGuess->x, _tileSize * row + 1);
        badGuess->interactive = false;
        badGuess->SetVisible(true);
    }
    return badGuess;
}

// FUNCTION: MINESWEEPER 0x0102162b
void UITile::RemoveBadGuess()
{
    if (badGuess)
    {
        badGuess->DeleteSelf();
        badGuess = 0;
    }
}

// FUNCTION: MINESWEEPER 0x01021642
NodeSprite* UITile::ShowQuestionMark()
{
    if (!questionMark)
    {
        questionMark = _pQuestionMarkSpriteBase->Copy();
        questionMark->SetPosition(_tileSize * column, questionMark->y);
        questionMark->SetPosition(questionMark->x, _tileSize * row);
        questionMark->interactive = false;
        questionMark->SetVisible(true);
    }
    return questionMark;
}

// FUNCTION: MINESWEEPER 0x0102169c
void UITile::RemoveQuestionMark()
{
    if (questionMark)
    {
        questionMark->DeleteSelf();
        questionMark = 0;
    }
}

// FUNCTION: MINESWEEPER 0x010216b3
NodeSprite* UITile::ShowNumber(ETileStatus status)
{
    if (!number)
    {
        number = _pNumberSpriteBase->Copy();
        number->SetPosition(_tileSize * column + 5, number->y);
        number->SetPosition(number->x, _tileSize * row + 3);
        number->interactive = false;
        number->SetVisible(true);
        number->SetCurrentFrame(status - 1);
    }
    return number;
}

// FUNCTION: MINESWEEPER 0x01021726
void UITile::RemoveNumber()
{
    if (number)
    {
        number->DeleteSelf();
        number = 0;
    }
}

// FUNCTION: MINESWEEPER 0x0102173d
bool UITile::IsNumberVisible()
{
    return number && number->visible;
}

// FUNCTION: MINESWEEPER 0x01021751
NodeSprite* UITile::ShowLeftShadow(int alpha)
{
    if (!leftShadow)
    {
        leftShadow = _pLeftShadowBase->Copy();
        leftShadow->SetPosition(_tileSize * column, leftShadow->y);
        leftShadow->SetPosition(leftShadow->x, _tileSize * row);
        leftShadow->interactive = false;
        leftShadow->SetVisible(true);
        leftShadow->SetAlpha(alpha);
    }
    return leftShadow;
}

// FUNCTION: MINESWEEPER 0x010217bc
void UITile::RemoveLeftShadow()
{
    if (leftShadow)
    {
        leftShadow->DeleteSelf();
        leftShadow = 0;
    }
}

// FUNCTION: MINESWEEPER 0x010217d3
NodeSprite* UITile::ShowUpperShadow(int alpha)
{
    if (!upperShadow)
    {
        upperShadow = _pUpperShadowBase->Copy();
        upperShadow->SetPosition(_tileSize * column, upperShadow->y);
        upperShadow->SetPosition(upperShadow->x, _tileSize * row);
        upperShadow->interactive = false;
        upperShadow->SetVisible(true);
        upperShadow->SetAlpha(alpha);
    }
    return upperShadow;
}

// FUNCTION: MINESWEEPER 0x0102183e
void UITile::RemoveUpperShadow()
{
    if (upperShadow)
    {
        upperShadow->DeleteSelf();
        upperShadow = 0;
    }
}

// FUNCTION: MINESWEEPER 0x01021855
void __stdcall UITile::HandleEsc()
{
    if (_mouseDragNode || _bothButtonsWereDown)
    {
        _mouseDragNode = 0;
        _bothButtonsWereDown = false;
        _mouseDownWasCanceled = true;
        UIBoardCanvas* canvas = Game::G->canvas;
        if (!canvas)
        {
            SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
        }
        else
        {
            canvas->UpdateSecondaryRevealPreview(0);
            canvas->MakeAllTilesDirty();
            canvas->ShowTopsOnAllCoveredSquaresExcept(0);
            if (!Game::G->userPrefersKeyboard)
            {
                g_pUserInterface->SetFocus(0);
                g_pUserInterface->ProcessMouseMove(true);
            }
        }
    }
}

// FUNCTION: MINESWEEPER 0x010218d0
void __stdcall UITile::StartRumble(bool left)
{
    if (g_pCommonController)
    {
        if (left)
        {
            if (_leftRumbleCount)
            {
                ++_leftRumbleCount;
                return;
            }
            g_pCommonController->ActivateRumble(true, 0x8000);
        }
        else
        {
            if (_rightRumbleCount)
            {
                ++_rightRumbleCount;
                return;
            }
            g_pCommonController->ActivateRumble(false, 0x8000);
        }
        if (left)
            ++_leftRumbleCount;
        else
            ++_rightRumbleCount;
    }
}

// FUNCTION: MINESWEEPER 0x01021923
void __stdcall UITile::EndRumble(bool left)
{
    if (g_pCommonController)
    {
        if (left)
            --_leftRumbleCount;
        else
            --_rightRumbleCount;
        if (left)
        {
            if (!_leftRumbleCount)
                g_pCommonController->DeactivateRumble(true);
        }
        else if (!_rightRumbleCount)
        {
            g_pCommonController->DeactivateRumble(false);
        }
    }
}

// FUNCTION: MINESWEEPER 0x0102196a
void __stdcall UITile::ClearRumble()
{
    if (g_pCommonController)
    {
        g_pCommonController->DeactivateRumble(true);
        g_pCommonController->DeactivateRumble(false);
    }
    _leftRumbleCount = 0;
    _rightRumbleCount = 0;
}

// FUNCTION: MINESWEEPER 0x01021997
void UITile::RemoveExplosionAnimation()
{
    if (explosionAnimationBase)
    {
        explosionAnimationBase->RemoveListener(this);
        explosionAnimationBase->DeleteSelf();
        explosionAnimationBase = 0;
        explosionAnimationId = 0;
    }
}

// FUNCTION: MINESWEEPER 0x010219bb
void UITile::RemoveDisarmAnimation()
{
    if (disarmAnimationBase)
    {
        disarmAnimationBase->RemoveListener(this);
        disarmAnimationBase->DeleteSelf();
        disarmAnimationBase = 0;
        disarmAnimationId = 0;
    }
}

// FUNCTION: MINESWEEPER 0x010219df
void UITile::RemoveInvalidMoveAnimation()
{
    if (invalidMoveAnimationId)
    {
        if (badGuess)
        {
            badGuess->StopAnimation(invalidMoveAnimationId);
            badGuess->RemoveListener(this);
            RemoveBadGuess();
            invalidMoveAnimationId = 0;
        }
    }
}

// FUNCTION: MINESWEEPER 0x01021a0e
void UITile::QuickFadeOutFlag()
{
    if (flag)
    {
        unsigned int animation = flag->AddAnimation(_alphaQuickFadeOutAnimationId, false);
        flag->ResumeAnimation(animation);
    }
}

// FUNCTION: MINESWEEPER 0x01021a32
void UITile::SetHighlight(bool visible)
{
    highlight->SetVisible(visible);
}

// FUNCTION: MINESWEEPER 0x01021a40
void UITile::StartInvalidMoveAnimation()
{
    if (invalidMoveAnimationId)
        RemoveInvalidMoveAnimation();
    NodeSprite* bad = ShowBadGuess();
    invalidMoveAnimationId = bad->AddAnimation(_alphaQuickPulseAnimationId, false);
    bad->ResumeAnimation(invalidMoveAnimationId);
    bad->AddListener(this);
}

// FUNCTION: MINESWEEPER 0x01021a7f
NodeSprite* __stdcall UITile::createChildTileSprite(NodeBase* parent, Str& path)
{
    const wchar_t* name = path.text;
    NodeSprite* sprite = static_cast<NodeSprite*>(NodeBase::Create(name, parent));
    sprite->SetPosition(0, sprite->y);
    sprite->SetPosition(sprite->x, 0);
    sprite->animating = false;
    sprite->SetMaterial(g_pRenderManager->materials[1]);
    sprite->interactive = false;
    return sprite;
}

// FUNCTION: MINESWEEPER 0x01021ad2
void __stdcall UITile::ResetBase()
{
    _leftRumbleCount = 0;
    _rightRumbleCount = 0;
    _pMouseEnterNode = 0;
    _mouseDragNode = 0;
    _bothButtonsWereDown = false;
}

// FUNCTION: MINESWEEPER 0x01021aee
void UITile::StartDisarmAnimation()
{
    if (disarmAnimationBase)
        RemoveDisarmAnimation();
    disarmAnimationBase = _pDisarmAnimatedSpriteBase->Copy();
    disarmAnimationBase->SetPosition(_tileSize * (column - 1) + 1, disarmAnimationBase->y);
    disarmAnimationBase->SetPosition(disarmAnimationBase->x, _tileSize * (row - 4) + 4);
    disarmAnimationId = disarmAnimationBase->AddAnimation(_disarmFrameControlAnimationId, false);
    disarmAnimationBase->SetVisible(true);
    disarmAnimationBase->interactive = true;
    disarmAnimationBase->AddListener(this);
    disarmAnimationBase->ResumeAnimation(disarmAnimationId);
}

// FUNCTION: MINESWEEPER 0x01021bb9
Event* __stdcall Event_FocusUnSelect::Create()
{
    Event_FocusUnSelect* result = new Event_FocusUnSelect;
    if (!result)
        return 0;
    result->type = Event::FocusUnSelect;
    return result;
}

// FUNCTION: MINESWEEPER 0x01021bd6
UITile::~UITile()
{
    if (focusNode)
        focusNode->RemoveListener(this);
    RemoveExplosionAnimation();
    RemoveDisarmAnimation();
    RemoveInvalidMoveAnimation();
    g_pUserInterface->UnRegisterNodeForFocus(focusNode);
    RemoveUpperShadow();
    RemoveLeftShadow();
    RemoveMine();
    RemoveBadGuess();
    RemoveQuestionMark();
    RemoveFlag();
}

// FUNCTION: MINESWEEPER 0x01021c48
void UITile::SetTopVisible(bool visible)
{
    if (visible && top->alpha == 255)
        focusNode->SetAlpha(0);
    else
        focusNode->SetAlpha(255);
    if (top->visible == visible)
        return;
    dirty = true;
    top->SetVisible(visible);
    if (column < static_cast<int>(canvas->tiles.count) - 1)
    {
        UITile* neighbor = canvas->getTile(column + 1, row);
        if (visible && !neighbor->top->visible)
            neighbor->ShowLeftShadow(top->alpha);
        else
            neighbor->RemoveLeftShadow();
    }
    if (row < static_cast<int>(canvas->tiles.data[0]->count) - 1)
    {
        UITile* neighbor = canvas->getTile(column, row + 1);
        if (visible && !neighbor->top->visible)
            neighbor->ShowUpperShadow(top->alpha);
        else
            neighbor->RemoveUpperShadow();
    }
    if (!column)
    {
        if (visible)
            RemoveLeftShadow();
        else
            ShowLeftShadow(255);
    }
    else
    {
        UITile* neighbor = canvas->getTile(column - 1, row);
        if (neighbor->top->visible && !visible)
            ShowLeftShadow(neighbor->top->alpha);
        else
            RemoveLeftShadow();
    }
    if (!row)
    {
        if (visible)
            RemoveUpperShadow();
        else
            ShowUpperShadow(255);
        return;
    }
    UITile* neighbor = canvas->getTile(column, row - 1);
    if (neighbor->top->visible && !visible)
        ShowUpperShadow(neighbor->top->alpha);
    else
        RemoveUpperShadow();
}

// FUNCTION: MINESWEEPER 0x01021d8f
void UITile::SetTopAlpha(int alpha)
{
    if (top->alpha != alpha)
    {
        dirty = true;
        top->SetAlpha(alpha);
        SetTopVisible(top->visible);
    }
}

// FUNCTION: MINESWEEPER 0x01021dc3
void UITile::HandleEvent(Event* event)
{
    if (canvas->board->animations.count)
        return;
    if (Game::G->gameState != GameStatePlaying)
    {
        if (event->type == Event::AnimationFrame)
        {
            Event_AnimationFrame* anim = static_cast<Event_AnimationFrame*>(event);
            if (disarmAnimationId && !wcscmp(anim->text, strDisarmanimatio))
            {
                RemoveDisarmAnimation();
                NodeSprite* sprite = ShowMine();
                sprite->SetAlpha(0);
                sprite->interactive = true;
                sprite->AddListener(this);
                disarmAnimationId = 0;
                alphaFadeInAnimationId = sprite->AddAnimation(_alphaQuickFadeInAnimationId, false);
                sprite->ResumeAnimation(alphaFadeInAnimationId);
            }
            else if (alphaFadeInAnimationId && !wcscmp(anim->text, strQuickalphafade))
            {
                mine->RemoveListener(this);
                mine->interactive = false;
                alphaFadeInAnimationId = 0;
                canvas->disarmAnimationCompleted(this);
            }
            else if (explosionAnimationId && !wcscmp(anim->text, strTripanimationc))
            {
                if (column >= Game::G->board->width / 2)
                    EndRumble(false);
                else
                    EndRumble(true);
                RemoveExplosionAnimation();
                canvas->disarmAnimationCompleted(this);
            }
        }
        return;
    }
    if (!Game::G->IsReadyForInput())
        return;
    int type = event->type;
    if (type > 13)
    {
        if (type == 16)
        {
            Event_FocusCheck* check = static_cast<Event_FocusCheck*>(event);
            if (!g_pUserInterface->mouseButtons[0] && !g_pUserInterface->mouseButtons[1] &&
                !g_pUserInterface->mouseButtons[2])
                _bothButtonsWereDown = false;
            NodeBase* sender = static_cast<NodeBase*>(event->sender);
            if (sender->TreeVisible() && sender->interactive)
                check->accepted = true;
            return;
        }
        if (type == 17)
        {
            if (g_pUserInterface->focusSetByMouse)
                Game::G->userPrefersKeyboard = false;
            if (_bothButtonsWereDown)
            {
                canvas->UpdateSecondaryRevealPreview(this);
                return;
            }
            if (!_mouseDragNode)
                canvas->SetHighlightTile(this);
            return;
        }
        if (type == 18)
        {
            canvas->UpdateSecondaryRevealPreview(0);
            canvas->ClearHighlightTile();
            return;
        }
        if (type == 19)
        {
            _mouseDownWasCanceled = false;
            return;
        }
        if (type == 20)
        {
            canvas->UpdateSecondaryRevealPreview(0);
            bool wasBoth = _bothButtonsWereDown;
            _bothButtonsWereDown = false;
            Event_FocusUnSelect* focus = static_cast<Event_FocusUnSelect*>(event);
            if (!focus->stillFocused || _mouseDownWasCanceled ||
                ((GetKeyState(VK_CONTROL) >> 8) && !Game::G->userPrefersKeyboard))
                return;
            if (!(GetKeyState(VK_SHIFT) >> 8) && (!(GetKeyState(VK_CONTROL) >> 8) || !Game::G->userPrefersKeyboard))
            {
                if (canvas->board->tiles->data[column]->data[row] == Flagged)
                {
                    canvas->SetHighlightTile(this);
                    return;
                }
                if (!covered || wasBoth)
                    return;
                canvas->DoRevealAction(this);
                covered = false;
                canvas->SetHighlightTile(this);
                return;
            }
        }
        else if (type == 24)
        {
            _mouseDownWasCanceled = false;
            if (!(GetKeyState(VK_SHIFT) >> 8) && !(GetKeyState(VK_CONTROL) >> 8))
            {
                if (!covered)
                    return;
                canvas->DoRevealAction(this);
                covered = false;
                canvas->SetHighlightTile(this);
                return;
            }
        }
        else
        {
            return;
        }
        if (!covered)
        {
            if (IsNumberVisible())
            {
                canvas->DoSecondaryRevealAction(this);
                return;
            }
            return;
        }
        canvas->ToggleFlag(this);
        return;
    }
    if (type == 13)
    {
        Event_Animation* anim = static_cast<Event_Animation*>(event);
        if (anim->animationId == invalidMoveAnimationId)
            RemoveInvalidMoveAnimation();
        return;
    }
    switch (type)
    {
    case Event::MouseEnter:
        Game::G->userPrefersKeyboard = false;
        _pMouseEnterNode = this;
        if (_bothButtonsWereDown)
        {
            canvas->UpdateSecondaryRevealPreview(this);
            return;
        }
        if (_mouseDragNode)
        {
            _mouseDragNode = this;
            canvas->ShowTopsOnAllCoveredSquaresExcept(this);
        }
        return;
    case Event::MouseLeave:
        Game::G->userPrefersKeyboard = false;
        canvas->UpdateSecondaryRevealPreview(0);
        if (_mouseDragNode)
            canvas->ShowTopsOnAllCoveredSquaresExcept(0);
        return;
    case Event::MouseDown:
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
        _mouseDownWasCanceled = false;
        Game::G->userPrefersKeyboard = false;
        if (!covered && IsNumberVisible() && (GetKeyState(VK_SHIFT) >> 8))
        {
            _bothButtonsWereDown = true;
            _mouseDragNode = 0;
            canvas->Refresh(true);
            canvas->UpdateSecondaryRevealPreview(this);
            return;
        }
        bool* buttons = mouse->mouseButtons;
        if ((buttons[0] && buttons[1]) || buttons[2])
        {
            _bothButtonsWereDown = true;
            if (!_mouseDragNode)
            {
                canvas->ClearHighlightTile();
                canvas->UpdateSecondaryRevealPreview(this);
            }
            else
            {
                _mouseDragNode = 0;
                canvas->Refresh(true);
                if (_bothButtonsWereDown)
                {
                    canvas->ClearHighlightTile();
                    canvas->UpdateSecondaryRevealPreview(this);
                }
            }
        }
        else
        {
            _bothButtonsWereDown = false;
        }
        if (covered)
        {
            if (buttons[0])
            {
                if (!(buttons[1] || !(GetKeyState(VK_CONTROL) >> 8)))
                    canvas->ToggleFlag(this);
            }
            else if (buttons[1])
            {
                canvas->ToggleFlag(this);
            }
        }
        if (buttons[0] && !buttons[1] && !(GetKeyState(VK_CONTROL) >> 8))
        {
            _mouseDragNode = this;
            canvas->ClearHighlightTile();
            canvas->ShowTopsOnAllCoveredSquaresExcept(_mouseDragNode);
        }
        return;
    }
    case Event::MouseDoubleClick:
        if (!(GetKeyState(VK_CONTROL) >> 8))
        {
            _mouseDragNode = 0;
            _mouseDownWasCanceled = false;
            if (!covered && IsNumberVisible())
                canvas->DoSecondaryRevealAction(this);
        }
        return;
    case Event::MouseRelease:
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
        canvas->UpdateSecondaryRevealPreview(0);
        if (mouse->button == 2)
            _bothButtonsWereDown = false;
        if (_mouseDownWasCanceled)
        {
            _bothButtonsWereDown = false;
            return;
        }
        if (mouse->button == 2 || _bothButtonsWereDown)
        {
            if (covered && IsNumberVisible())
                canvas->DoSecondaryRevealAction(this);
        }
        if (!covered)
            canvas->SetHighlightTile(this);
        if (mouse->button == 0)
        {
            _mouseDragNode = 0;
            if (!invalidMoveAnimationId || !badGuess)
                canvas->Refresh(true);
        }
        return;
    }
    case Event::MouseReleaseOut:
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
        canvas->UpdateSecondaryRevealPreview(0);
        if (mouse->button == 2)
            _bothButtonsWereDown = false;
        int left, right, top, bottom;
        canvas->GetBoardExtents(left, right, top, bottom);
        if (mouse->x <= left || mouse->x >= right || mouse->y <= top || mouse->y >= bottom)
            _mouseDragNode = 0;
        if (_pMouseEnterNode)
        {
            if ((mouse->button == 2 || _bothButtonsWereDown) && !_pMouseEnterNode->covered &&
                _pMouseEnterNode->IsNumberVisible())
            {
                _mouseDragNode = 0;
                canvas->DoSecondaryRevealAction(_pMouseEnterNode);
            }
            canvas->SetHighlightTile(_pMouseEnterNode);
        }
        if (_mouseDragNode)
        {
            if (_mouseDragNode->covered && mouse->button == 0)
            {
                Event* ev = Event_FocusUnSelect::Create();
                static_cast<Event_FocusUnSelect*>(ev)->stillFocused = true;
                _mouseDragNode->SetTopVisible(true);
                _mouseDragNode->HandleEvent(ev);
                ev->Delete();
            }
            _mouseDragNode = 0;
        }
        return;
    }
    default:
        return;
    }
}

// FUNCTION: MINESWEEPER 0x010224ac
void __stdcall UITile::MoveBackRowsToBack(UITileConstructionInfo& info)
{
    for (int i = 0; i < info.rowCount; ++i)
    {
        _backSpriteRowBases.data[i]->MoveToBack();
        _backContainerRows.data[i]->MoveToBack();
    }
}

// FUNCTION: MINESWEEPER 0x010224e3
void UITile::StartExplosionAnimation()
{
    if (explosionAnimationBase)
        RemoveExplosionAnimation();
    explosionAnimationBase = _pExplosionAnimatedSpriteBase->Copy();
    explosionAnimationBase->SetVisible(true);
    explosionAnimationBase->SetPosition(_mineExplodeXOffset + _tileSize * column, explosionAnimationBase->y);
    explosionAnimationBase->SetPosition(explosionAnimationBase->x, _mineExplodeYOffset + _tileSize * row);
    explosionAnimationId = explosionAnimationBase->AddAnimation(_explosionControlAnimationId, false);
    explosionAnimationBase->SetVisible(true);
    explosionAnimationBase->interactive = true;
    explosionAnimationBase->AddListener(this);
    explosionAnimationBase->animating = true;
    explosionAnimationBase->ResumeAnimation(explosionAnimationId);
    NodeSprite* sprite = ShowMine();
    sprite->SetAlpha(130);
    sprite->SetColor(this == canvas->explodeTile ? 0xff0000 : 0x222222);
    covered = false;
    SetTopVisible(false);
    if (_tileSize * column < canvas->board->width / 2)
        StartRumble(true);
    else
        StartRumble(false);
}

// FUNCTION: MINESWEEPER 0x010225f3
UITile::UITile(UITileConstructionInfo& info, int col, int rowPos)
{
    column = col;
    row = rowPos;
    int x = col * _tileSize;
    int y = rowPos * _tileSize;
    explosionAnimationId = 0;
    invalidMoveAnimationId = 0;
    disarmAnimationId = 0;
    alphaFadeInAnimationId = 0;
    explosionAnimationBase = 0;
    disarmAnimationBase = 0;
    explosionQueued = false;
    unsigned int frame = col + info.frameOffsetX + _tileWidth * (rowPos + info.frameOffsetY);
    canvas = info.canvas;
    NodeSprite*& rowBase = _backSpriteRowBases.data[rowPos];
    focusNode = rowBase->Copy();
    focusNode->SetCurrentFrame(frame);
    focusNode->AddListener(this);
    focusNode->SetPosition(x, focusNode->y);
    focusNode->SetPosition(focusNode->x, 0);
    focusNode->SetVisible(true);
    focusNode->interactive = true;
    focusNode->tabStop = true;
    g_pUserInterface->RegisterNodeForFocus(focusNode);
    if (!column)
        _accessibilityGroups.Add(focusNode);
    focusNode->SetAccessible(true, 0x2b);
    top = _pTopSpriteBase->Copy();
    top->SetPosition(x, top->y);
    top->SetPosition(top->x, y);
    top->interactive = false;
    top->SetCurrentFrame(frame);
    highlight = _pHighlightSpriteBase->Copy();
    highlight->SetPosition(x, highlight->y);
    highlight->SetPosition(highlight->x, y);
    highlight->interactive = false;
    highlight->SetMaterial(2u);
    flag = 0;
    mine = 0;
    badGuess = 0;
    questionMark = 0;
    number = 0;
    leftShadow = 0;
    upperShadow = 0;
    dirty = true;
}

// FUNCTION: MINESWEEPER 0x01022799
void UITile::Refresh(ETileStatus status, bool isMine, bool showMines, EGameState gameState)
{
    RemoveFlag();
    highlight->SetVisible(false);
    focusNode->interactive = (gameState == GameStatePlaying);
    RemoveBadGuess();
    RemoveQuestionMark();
    RemoveNumber();
    wchar_t* baseName = LocalizeMessage(strA52002AccRow1DC, row + 1, column + 1);
    focusNode->SetAccessName(baseName);
    LocalFree(baseName);
    wchar_t* description = 0;
    if (status == Covered || status == Flagged || status == Question)
    {
        SetTopVisible(true);
        covered = true;
    }
    else
    {
        covered = false;
    }
    switch (status)
    {
    case OneMine:
        ShowNumber(OneMine);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 1);
        break;
    case TwoMines:
        ShowNumber(TwoMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 2);
        break;
    case ThreeMines:
        ShowNumber(ThreeMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 3);
        break;
    case FourMines:
        ShowNumber(FourMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 4);
        break;
    case FiveMines:
        ShowNumber(FiveMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 5);
        break;
    case SixMines:
        ShowNumber(SixMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 6);
        break;
    case SevenMines:
        ShowNumber(SevenMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 7);
        break;
    case EightMines:
        ShowNumber(EightMines);
        description = LocalizeMessage(strA55891AccRow1DC, row + 1, column + 1, 8);
        break;
    case Covered:
        description = LocalizeMessage(strA55018AccRow1DC, row + 1, column + 1);
        break;
    case Flagged:
        ShowFlag();
        description = LocalizeMessage(strA57058AccRow1DC, row + 1, column + 1);
        break;
    case Question:
        ShowQuestionMark();
        description = LocalizeMessage(strA43121AccRow1DC, row + 1, column + 1);
        break;
    case Empty:
        description = LocalizeMessage(strA51167AccRow1DC, row + 1, column + 1);
        break;
    default:
        StrErr(Str(strUnknownTileSta), true);
        break;
    }
    if (status == Covered)
    {
        wchar_t* action = LocalizeMessage(strA46936AccReveal);
        focusNode->SetAccessDefaultAction(action);
        LocalFree(action);
    }
    else
    {
        focusNode->SetAccessDefaultAction(strString);
    }
    if (description)
    {
        focusNode->SetAccessName(description);
        focusNode->SetAccessDescription(description);
        LocalFree(description);
    }
    if (!showMines && gameState != GameStateLost && gameState != GameStateWon)
    {
        RemoveMine();
        RemoveBadGuess();
    }
    else if (isMine)
    {
        if (status == Flagged && !canvas->explodeTile)
        {
            RemoveMine();
        }
        else
        {
            NodeSprite* sprite = ShowMine();
            if (gameState == GameStateLost || (canvas->explodeTile && !Game::G->canSetAnimations))
            {
                covered = false;
                SetTopVisible(false);
                sprite->SetColor(this == canvas->explodeTile ? 0xff0000 : 0x222222);
                sprite->SetAlpha(130);
            }
            else if (gameState == GameStateWon)
            {
                sprite->SetAlpha(150);
            }
            if (status == Flagged)
            {
                if (flag)
                    flag->MoveToFront();
            }
        }
    }
    else
    {
        if (status == Flagged)
        {
            covered = false;
            SetTopVisible(false);
            NodeSprite* sprite = ShowMine();
            sprite->SetColor(0x222222);
            sprite->SetAlpha(130);
            RemoveFlag();
            ShowBadGuess();
        }
        else
        {
            RemoveMine();
        }
    }
    if (_mouseDragNode && this == _mouseDragNode)
    {
        SetTopVisible(false);
    }
    else if (focusNode == g_pUserInterface->GetCurrentFocus() && covered && !_bothButtonsWereDown)
    {
        highlight->SetVisible(true);
    }
    if (status == Question)
    {
        if (questionMark)
            questionMark->MoveToFront();
    }
    dirty = false;
}

// FUNCTION: MINESWEEPER 0x01022b1d
void __stdcall UITile::DestroyBaseNodes()
{
    _pLeftShadowBase->DeleteSelf();
    _pUpperShadowBase->DeleteSelf();
    _pTopSpriteBase->DeleteSelf();
    _pHighlightSpriteBase->DeleteSelf();
    _pFlagSpriteBase->DeleteSelf();
    _pMineSpriteBase->DeleteSelf();
    _pBadGuessSpriteBase->DeleteSelf();
    _pQuestionMarkSpriteBase->DeleteSelf();
    _pNumberSpriteBase->DeleteSelf();
    _pExplosionAnimatedSpriteBase->DeleteSelf();
    _pDisarmAnimatedSpriteBase->DeleteSelf();
    _pTopLayerContainer->DeleteSelf();
    _pShadowLayerContainer->DeleteSelf();
    _pLabelLayerContainer->DeleteSelf();
    _pHighlightLayerContainer->DeleteSelf();
    _pFlagLayerContainer->DeleteSelf();
    _pXLayerContainer->DeleteSelf();
    _pAnimLayerContainer->DeleteSelf();
    for (unsigned int i = 0; i < _backContainerRows.count; ++i)
    {
        _backContainerRows.data[i]->DeleteSelf();
        _backSpriteRowBases.data[i]->DeleteSelf();
    }
    _backContainerRows.count = 0;
    _backSpriteRowBases.count = 0;
    _accessibilityGroups.count = 0;
}

// FUNCTION: MINESWEEPER 0x01022c28
bool __stdcall UITile::InitBaseNodes(UITileConstructionInfo& info, Str& explosionSprite, Str& disarmSprite,
                                     Str& disarmFrameAnim, Str& alphaPulseAnim, Str& alphaFadeInAnim,
                                     Str& alphaFadeOutAnim, Str& explosionAnim)
{
    if (_pExplosionAnimatedSpriteBase)
        DestroyBaseNodes();
    _tileWidth = info.tileWidth;
    _tileSize = info.tileSize;
    _mineExplodeXOffset = info.mineExplodeXOffset;
    _mineExplodeYOffset = info.mineExplodeYOffset;
    if (!_disarmFrameControlAnimationId)
    {
        unsigned int length = disarmFrameAnim.length;
        const wchar_t* text = disarmFrameAnim.text;
        _disarmFrameControlAnimationId = ResourceAnimation::Create(text, length + 1);
    }
    if (!_alphaQuickPulseAnimationId)
    {
        unsigned int length = alphaPulseAnim.length;
        const wchar_t* text = alphaPulseAnim.text;
        _alphaQuickPulseAnimationId = ResourceAnimation::Create(text, length + 1);
    }
    if (!_alphaQuickFadeInAnimationId)
    {
        unsigned int length = alphaFadeInAnim.length;
        const wchar_t* text = alphaFadeInAnim.text;
        _alphaQuickFadeInAnimationId = ResourceAnimation::Create(text, length + 1);
    }
    if (!_alphaQuickFadeOutAnimationId)
    {
        unsigned int length = alphaFadeOutAnim.length;
        const wchar_t* text = alphaFadeOutAnim.text;
        _alphaQuickFadeOutAnimationId = ResourceAnimation::Create(text, length + 1);
    }
    if (!_explosionControlAnimationId)
    {
        unsigned int length = explosionAnim.length;
        const wchar_t* text = explosionAnim.text;
        _explosionControlAnimationId = ResourceAnimation::Create(text, length + 1);
    }
    for (int i = 0; i < info.rowCount; ++i)
    {
        _backContainerRows.Add(NodeBase::CreateFromType(strBase, info.parent, true));
        NodeBase*& row = _backContainerRows.data[i];
        _backSpriteRowBases.Add(createChildTileSprite(row, info.path2));
        _backSpriteRowBases.data[i]->SetVisible(false);
        _backContainerRows.data[i]->SetAccessible(true, 0x14);
        wchar_t* name = LocalizeMessage(strA42417AccRow1DA, i + 1);
        _backContainerRows.data[i]->SetAccessName(name);
        _backContainerRows.data[i]->SetAccessDescription(name);
        LocalFree(name);
        _backContainerRows.data[i]->SetPosition(_backContainerRows.data[i]->x, i * info.tileSize);
        _backContainerRows.data[i]->SetSize(info.canvas->board->width * info.tileSize,
                                            _backContainerRows.data[i]->height);
        _backContainerRows.data[i]->SetSize(_backContainerRows.data[i]->width, info.tileSize);
    }
    _pShadowLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pLabelLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pTopLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pHighlightLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pFlagLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pXLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pAnimLayerContainer = NodeBase::CreateFromType(strBase, info.parent, true);
    _pLeftShadowBase = createChildTileSprite(_pShadowLayerContainer, info.path9);
    _pUpperShadowBase = createChildTileSprite(_pShadowLayerContainer, info.path8);
    _pTopSpriteBase = createChildTileSprite(_pTopLayerContainer, info.path0);
    _pHighlightSpriteBase = createChildTileSprite(_pHighlightLayerContainer, info.path1);
    _pFlagSpriteBase = createChildTileSprite(_pFlagLayerContainer, info.path4);
    _pMineSpriteBase = createChildTileSprite(_pFlagLayerContainer, info.path3);
    _pQuestionMarkSpriteBase = createChildTileSprite(_pFlagLayerContainer, info.path6);
    _pNumberSpriteBase = createChildTileSprite(_pFlagLayerContainer, info.path7);
    _pBadGuessSpriteBase = createChildTileSprite(_pXLayerContainer, info.path5);
    const wchar_t* explosionName = explosionSprite.text;
    _pExplosionAnimatedSpriteBase = static_cast<NodeSprite*>(NodeBase::Create(explosionName, _pAnimLayerContainer));
    const wchar_t* disarmName = disarmSprite.text;
    _pDisarmAnimatedSpriteBase = static_cast<NodeSprite*>(NodeBase::Create(disarmName, _pAnimLayerContainer));
    _pLeftShadowBase->SetVisible(false);
    _pUpperShadowBase->SetVisible(false);
    _pTopSpriteBase->SetVisible(false);
    _pHighlightSpriteBase->SetVisible(false);
    _pFlagSpriteBase->SetVisible(false);
    _pMineSpriteBase->SetVisible(false);
    _pBadGuessSpriteBase->SetVisible(false);
    _pQuestionMarkSpriteBase->SetVisible(false);
    _pNumberSpriteBase->SetVisible(false);
    _pExplosionAnimatedSpriteBase->SetVisible(false);
    _pDisarmAnimatedSpriteBase->SetVisible(false);
    _pExplosionAnimatedSpriteBase->animating = false;
    _pExplosionAnimatedSpriteBase->looping = false;
    _pExplosionAnimatedSpriteBase->interactive = false;
    _pExplosionAnimatedSpriteBase->SetCurrentFrame(0);
    _pExplosionAnimatedSpriteBase->SetMaterial(g_pRenderManager->materials[1]);
    _pDisarmAnimatedSpriteBase->animating = false;
    _pDisarmAnimatedSpriteBase->looping = false;
    _pDisarmAnimatedSpriteBase->interactive = false;
    _pDisarmAnimatedSpriteBase->SetCurrentFrame(0);
    _pDisarmAnimatedSpriteBase->SetMaterial(g_pRenderManager->materials[1]);
    return true;
}
