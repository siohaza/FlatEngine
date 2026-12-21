#include "widgets.h"
#include "stringconstants.h"
#include "board.h"
#include "concentration.h"
#include "conrounddata.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"
#include "nodebase.h"
#include "tips.h"

// GLOBAL: PURBLEPLACE 0x0102e0f8
extern const wchar_t secondsLeft[] = L"|52707|TimeLeft|Seconds Left: %1!d!";

// GLOBAL: PURBLEPLACE 0x0102e188
extern const wchar_t glowPath[] = L"UI\\Concentration\\timerbar_glow.xml";

// GLOBAL: PURBLEPLACE 0x0102e140
extern const wchar_t coverPath[] = L"UI\\Concentration\\timerbar_cover.xml";

// FUNCTION: PURBLEPLACE 0x01063855
void TimeBar::Init(Board* board)
{
    this->board = board;
    round = g_pConcentrationGame->round;
}

// FUNCTION: PURBLEPLACE 0x0106386f
void TimeBar::HandleEvent(Event* event)
{
    if (event && event->type == 4)
        g_pConcentrationGame->tipManager->ShowTimeMeterTip();
}

// FUNCTION: PURBLEPLACE 0x01063893
void TimeBar::PlayBonusAnim()
{
    bonusMovie->SetPlaying(true);
    bonusMovie->Show();
    NodeBase* node = glow;
    bonusFrame = 0;
    node->SetVisible(true);
    static_cast<NodeSprite*>(glow)->SetAlpha(0);
}

// FUNCTION: PURBLEPLACE 0x010638c4
void TimeBar::UpdateBonusAnim(float deltaTime)
{
    if (!bonusMovie || !bonusMovie->playing)
        return;

    bonusMovie->Update(deltaTime);
    if (!bonusMovie->playing)
    {
        bonusMovie->ResetAndHide();
        glow->SetVisible(false);
        cover->SetVisible(false);
        bonusFrame = 0;
        board->FixZOrdering();
        return;
    }

    if (++bonusFrame < 10)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(glow);
        sprite->SetAlpha(sprite->alpha + 25);
    }
    else if (bonusFrame >= 24)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(glow);
        if (sprite->alpha < 25)
        {
            sprite->SetAlpha(0);
            glow->SetVisible(false);
        }
        else
        {
            sprite->SetAlpha(sprite->alpha - 25);
        }
    }

    if ((bonusFrame >= 10 && bonusFrame <= 15) || (bonusFrame >= 20 && bonusFrame <= 25))
        cover->SetVisible(true);
    else
        cover->SetVisible(false);
}

// FUNCTION: PURBLEPLACE 0x0106398b
TimeBar::TimeBar() : greenSlices(16), redSlices(16)
{
    board = 0;
    container = 0;
    background = 0;
    round = 0;
    bonusContainer = 0;
    bonusMovie = 0;
    glow = 0;
    cover = 0;
}

// FUNCTION: PURBLEPLACE 0x010639c8
void TimeBar::Reset()
{
    ConRoundData* current = g_pConcentrationGame->round;
    if (current->timed && current->GetDifficulty())
    {
        background->SetVisible(true);
        unsigned int count = frameCount;
        double slice = static_cast<double>(board->settings->totalTime) / count;
        int threshold = count - static_cast<unsigned __int64>(round->GetTimeLeft() / slice);
        while (static_cast<int>(--count) >= threshold)
        {
            if (greenSlices.data[count])
                greenSlices.data[count]->SetVisible(true);
            if (redSlices.data[count])
                redSlices.data[count]->SetVisible(false);
        }
    }
    else
    {
        background->SetVisible(false);
        for (unsigned int i = 0; i < frameCount; ++i)
            greenSlices.data[i]->SetVisible(false);
    }
}

// FUNCTION: PURBLEPLACE 0x01063a8d
void TimeBar::CalculateTimer()
{
    double slice = static_cast<double>(board->settings->totalTime) / frameCount;
    unsigned int elapsed = static_cast<unsigned __int64>((board->settings->totalTime - round->GetTimeLeft()) / slice);
    if (!greenSlices.count || !redSlices.count)
        return;

    int seconds = g_pConcentrationGame->round->GetTimeLeft() / 60;
    background->SetAccessName(LocalizeMessage(secondsLeft, seconds));
    for (unsigned int i = 0; i < frameCount; ++i)
    {
        if (i < elapsed)
        {
            if (greenSlices.data[i])
                greenSlices.data[i]->SetVisible(false);
            if (redSlices.data[i])
                redSlices.data[i]->SetVisible(false);
        }
        else if (round->GetTimeLeft() < 15 * 60)
        {
            greenSlices.data[i]->SetVisible(false);
            redSlices.data[i]->SetVisible(true);
        }
        else
        {
            greenSlices.data[i]->SetVisible(true);
            redSlices.data[i]->SetVisible(false);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01063b88
TimeBar::~TimeBar()
{
    board = 0;
    background = 0;
    for (unsigned int i = 0; i < greenSlices.count; ++i)
    {
        if (greenSlices.data[i])
        {
            greenSlices.data[i]->DeleteSelf();
            greenSlices.data[i] = 0;
        }
    }
    greenSlices.RemoveAll();
    delete bonusMovie;
    bonusMovie = 0;
}

// FUNCTION: PURBLEPLACE 0x01063c0d
bool TimeBar::InitUI(NodeBase* parent)
{
    ConUILoader* loader = g_pConcentrationGame->uiLoader;
    container = loader->LoadTimeBarContainer(parent);
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadTimeBarContainer, "Time bar Container Failed");
        return false;
    }
    frameCount = loader->GetTimeBarFrames(container);
    if (g_pConcentrationGame->uiInitialized)
    {
        Reset();
    }
    else
    {
        background = loader->LoadTimeBarBkg(container);
        if (!background)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadTimeBarBkg, "Time bar background Failed");
            return false;
        }
        background->AddListener(this);
        background->SetAccessible(true, 0x28);
        int timeLeft = g_pConcentrationGame->round->GetTimeLeft();
        wchar_t* text = LocalizeMessage(secondsLeft, timeLeft / 60);
        background->SetAccessName(text);
        if (!round->GetDifficulty() || !g_pConcentrationGame->round->timed)
            background->SetVisible(false);
        for (unsigned int i = 0; i < frameCount; ++i)
        {
            NodeSprite* green = loader->LoadTimeBarGreenSlice(background, i);
            greenSlices.Add(green);
            NodeSprite* red = loader->LoadTimeBarRedSlice(background, i);
            redSlices.Add(red);
            if (!round->GetDifficulty() || !g_pConcentrationGame->round->timed)
                greenSlices.data[i]->SetVisible(false);
        }
        bonusContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
        bonusContainer->SetPosition(-465, -212);
        bonusMovie = loader->LoadBonusTile(bonusContainer);
        bonusMovie->ResetAndHide();
        glow = NodeBase::Create(glowPath, container);
        glow->SetVisible(false);
        glow->SetPosition(1, 25);
        cover = NodeBase::Create(coverPath, container);
        cover->SetVisible(false);
        cover->SetPosition(1, 25);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01063df2
void TimeBar::FreeUI()
{
    for (unsigned int i = 0; i < greenSlices.count; ++i)
    {
        NodeBase** slot = &greenSlices.data[i];
        if (*slot)
        {
            greenSlices.data[i]->DeleteSelf();
            greenSlices.data[i] = 0;
        }
    }
    for (unsigned int j = 0; j < redSlices.count; ++j)
    {
        NodeBase** slot = &redSlices.data[j];
        if (*slot)
        {
            redSlices.data[j]->DeleteSelf();
            redSlices.data[j] = 0;
        }
    }
    if (bonusMovie)
        delete bonusMovie;
    bonusMovie = 0;
    greenSlices.count = 0;
    redSlices.count = 0;
    if (background)
    {
        background->DeleteSelf();
        background = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01063e7c
void TimeBar::Updater(float deltaTime)
{
    UpdateBonusAnim(deltaTime);
    if (board->timerRunning)
    {
        ConRoundData* current = g_pConcentrationGame->round;
        if (current->timed && current->GetDifficulty())
            CalculateTimer();
    }
}
