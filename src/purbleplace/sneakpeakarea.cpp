#include <new>
#include "stringconstants.h"
#include <wchar.h>
#pragma intrinsic(wcscmp)
#include "board.h"
#include "concentration.h"
#include "concentrationui.h"
#include "card.h"
#include "conrounddata.h"
#include "widgets.h"
#include "audio.h"
#include "serializabledata.h"
#include "tips.h"
#include "engine.h"
#include "xmlnode.h"
#include "audio.h"
#include "../runtime/oberlib/logging.h"

namespace D3DXTex
{
class CCodecYUV
{
  public:
    virtual void QuantizeColorKey();
};
}

// FUNCTION: PURBLEPLACE 0x01063224
void SneakPeakArea::Init(Board* board)
{
    this->board = board;
    state = 0;
    round = g_pConcentrationGame->round;
    peekInProgress = false;
}

// FUNCTION: PURBLEPLACE 0x01063246
void SneakPeakArea::DoSneakAnimation()
{
    movie->ResetAndHide();
    state = 1;
    movie->playing = true;
    GameAudio::PlaySoundProto(0x78, false, 0);
    movie->Show();
}
// FUNCTION: PURBLEPLACE 0x01063275
void SneakPeakArea::Update(float deltaTime)
{
    movie->Update(deltaTime);
    if (!movie->playing && state == 1)
    {
        Board* area = board;
        state = 0;
        area->SneakPeaker();
        PurblePlaceMovie* current = movie;
        peekInProgress = false;
        current->ResetAndHide();
    }
}
// FUNCTION: PURBLEPLACE 0x010632b8
bool SneakPeakArea::IsSneakMoviePlaying()
{
    bool result = true;
    if (state != 1 || movie->playing != true)
        return false;
    return result;
}

// FUNCTION: PURBLEPLACE 0x010632cb
SneakPeakArea::SneakPeakArea()
    : container(0), state(0), background(0), movieRoot(0), movie(0), board(0), round(0), peekInProgress(false),
      tokenX(0), tokenY(0)
{
}
// FUNCTION: PURBLEPLACE 0x010632ff
SneakPeakArea::~SneakPeakArea() {}
// FUNCTION: PURBLEPLACE 0x01063322
bool SneakPeakArea::InitUI(NodeBase* parent)
{
    if (!g_pConcentrationGame->uiInitialized)
    {
        container = g_pConcentrationGame->uiLoader->LoadSneakPeekContainer(parent);
        if (!container)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadSneakPeekContainer, L"Sneak Peek Container Failed");
            return false;
        }
        container->AddListener(this);
        background = g_pConcentrationGame->uiLoader->LoadSneakPeekBackground(container);
        if (!background)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadSneakPeekBackground, L"Sneak Bkg Failed");
            return false;
        }
        background->AddListener(this);
        movieRoot = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
        movieRoot->SetPosition(-18, -70);
        movie = g_pConcentrationGame->uiLoader->LoadSneakMovie(movieRoot);
        movie->ResetAndHide();

        if (!tokenNodes.count)
        {
            for (unsigned int tokenIndex = 0; tokenIndex < 3u; ++tokenIndex)
            {
                NodeButton* token = g_pConcentrationGame->uiLoader->LoadSneakPeekToken(container, tokenIndex);
                tokenNodes.Add(reinterpret_cast<XmlNode*>(token));
                if (!TokenAt(tokenIndex))
                {
                    Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadToken, L"Sneak token Failed");
                    return false;
                }
                TokenAt(tokenIndex)->AddListener(this);
                if (tokenIndex + 1 <= round->GetTokensLeft())
                    TokenAt(tokenIndex)->SetVisible(true);
                else
                    TokenAt(tokenIndex)->SetVisible(false);
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < tokenNodes.count; ++i)
        {
            if (i + 1 <= round->GetTokensLeft())
                TokenAt(i)->SetVisible(true);
            else
                TokenAt(i)->SetVisible(false);
        }
    }

    for (unsigned int i = 0; i < board->totalMatches; ++i)
    {
        NodeSprite* spark = g_pConcentrationGame->uiLoader->LoadSneakSparks(container);
        sparks.Add(reinterpret_cast<XmlNode*>(spark));
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010634b5
void SneakPeakArea::HandleEvent(Event* event)
{
    if (!event)
        return;

    switch (event->type)
    {
    case Event::ButtonClick:
        if (board->introDone != 1 || !board->SneakPeakCheck())
            break;
        GameAudio::PlaySoundProto(0x7A, false, 0);
        g_pConcentrationGame->SetHasGameStarted(true);
        board->timerRunning = true;
        if (peekInProgress)
            break;

        tokenX = TokenAt(round->GetTokensLeft() - 1)->x;
        tokenY = TokenAt(round->GetTokensLeft() - 1)->y;
        peekInProgress = true;
        round->SetTokensLeft(round->GetTokensLeft() - 1);
        if (board->settings->totalTime > 0 && g_pConcentrationGame->round->timed)
            board->SneakRemoveTime();
        TokenAt(round->GetTokensLeft())->SetVisible(false);
        DoSneakAnimation();
        break;
    case Event::MouseEnter:
        if (wcscmp(event->sender->GetName(), ConUI::labelPeakArea))
            g_pConcentrationGame->tipManager->ShowSneakTip();
        break;
    case Event::MouseDown:
        if (!wcscmp(event->sender->GetName(), ConUI::labelPeakArea))
            g_pConcentrationGame->tipManager->ShowSneakEmptyTip();
        break;
    case Event::FocusGetNodeAtDir:
    {
        Event_FocusGetNodeAtDir* move = static_cast<Event_FocusGetNodeAtDir*>(event);
        unsigned int index = static_cast<unsigned int>(-1);
        if (move->direction == Event_FocusGetNodeAtDir::Left)
            index = g_pConcentrationGame->sideButton->GetTabIndex();
        else if (move->direction == Event_FocusGetNodeAtDir::Right)
            index = board->GetTabIndex();
        else if (move->direction == Event_FocusGetNodeAtDir::Up || move->direction == Event_FocusGetNodeAtDir::Down)
        {
            if (Engine_IsMediaCenter())
                index = g_pConcentrationGame->topLeft->GetTabIndex();
            else
                index = board->GetTabIndex();
        }
        move->tabIndex = index;
        break;
    }
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        unsigned int index;
        if (tab->shiftHeld == true)
        {
            if (g_pConcentrationGame->topRight)
                index = g_pConcentrationGame->topRight->GetTabIndex();
            else
                index = g_pConcentrationGame->sideButton->GetTabIndex();
        }
        else
        {
            index = board->GetTabIndex();
        }
        tab->tabIndex = index;
        break;
    }
    }
}
// FUNCTION: PURBLEPLACE 0x010636d6
int SneakPeakArea::GetTabIndex()
{
    if (round->GetTokensLeft() > 0)
    {
        unsigned int i = round->GetTokensLeft() - 1;
        XmlNode** slot = &tokenNodes.data[i];
        return reinterpret_cast<NodeBase*>(*slot)->GetTabIndex();
    }
    return -1;
}

// FUNCTION: PURBLEPLACE 0x01063703
void SneakPeakArea::AddPeak()
{
    board->sneakIconState = 0;
    board->pendingCard = 0;
    if (round->GetTokensLeft() < 3)
    {
        unsigned int tokens = round->GetTokensLeft();
        TokenAt(tokens)->SetVisible(true);
        unsigned int next = round->GetTokensLeft();
        round->SetTokensLeft(next + 1);
    }
}

// FUNCTION: PURBLEPLACE 0x01063770
void SneakPeakArea::FreeUI()
{
    for (unsigned int i = 0; i < tokenNodes.count; ++i)
    {
        XmlNode** slot = &tokenNodes.data[i];
        if (*slot)
        {
            TokenAt(i)->DeleteSelf();
            tokenNodes.data[i] = 0;
        }
    }
    tokenNodes.RemoveAll();
    for (unsigned int i = 0; i < sparks.count; ++i)
    {
        XmlNode** slot = &sparks.data[i];
        if (*slot)
        {
            reinterpret_cast<NodeSprite*>(sparks.data[i])->DeleteSelf();
            sparks.data[i] = 0;
        }
    }
    sparks.RemoveAll();
    if (background)
        background->DeleteSelf();
    background = 0;
    delete movie;
    movie = 0;
    if (container)
        container->DeleteSelf();
    container = 0;
}

// FUNCTION: PURBLEPLACE 0x010637fa
void SneakPeakArea::CleanUpGame()
{
    peekInProgress = false;
    state = 0;
    movie->ResetAndHide();
    for (int i = 0; i < 3; ++i)
        TokenAt(i)->SetVisible(false);
    for (unsigned int i = 0; i < sparks.count; ++i)
    {
        XmlNode** slot = &sparks.data[i];
        if (*slot)
        {
            reinterpret_cast<NodeSprite*>(sparks.data[i])->DeleteSelf();
            sparks.data[i] = 0;
        }
    }
    sparks.RemoveAll();
}
