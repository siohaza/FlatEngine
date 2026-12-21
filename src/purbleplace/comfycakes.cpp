#include "comfycakes.h"
#include "stringconstants.h"
extern const double percentScale;
#include "xmlnode.h"
#include "concentrationui.h"
#include "widgets.h"
#include "nodebase.h"
#include <time.h>
#include "tips.h"
#include "xmlstash.h"
#include "../runtime/oberlib/logging.h"
#include "handlers.h"
#include "engine.h"
#include "../runtime/oberlib/dialog.h"
#include "audio.h"
#include "nodebase.h"

namespace SettingsXml
{
extern const wchar_t versionKey[];
extern const wchar_t versionPath[];
}
static int __stdcall ShowComfyCakesGameWonDialog();
static int __stdcall ShowComfyCakesGameLoseDialog();

// GLOBAL: PURBLEPLACE 0x010b96b0
ComfyCakesGame* g_pComfyCakesGame;

static wchar_t g_ccBuffer[128];

// FUNCTION: PURBLEPLACE 0x010439fe
ComfyCakesGame::ComfyCakesDifficultySettings::ComfyCakesDifficultySettings()
{
    beltSlideTime = 0.0f;
    numTimeToAdvanceBelt = 0.0f;
    cakesNeeded = 0;
    numTimeToAddCake = 0.0f;
    missedCakesAllowed = 0;
    numAccelerationToAddCakeTime = 0.0f;
    numSlidesToAddCake = 0;
    numMinTimeToAddCake = 0.0f;
    minLayers = 0;
    maxLayers = 0;
    minToppings = 0;
    maxToppings = 0;
    timeAttackAllowed = false;
}

// FUNCTION: PURBLEPLACE 0x01043a4d
void ComfyCakesGame::SkipChefAnimation()
{
    if (chef)
    {
        int state = chef->state;
        if (state == 4 || state == 5 || state == 6)
        {
            chef->StopEverything();
            chef->SetState(PurbleChef::Leaving);
        }
    }
}
// FUNCTION: PURBLEPLACE 0x01043a82
bool ComfyCakesGame::LoadGeneralData()
{
    Log(0x400000u, L"ComfyCakesGame::LoadGeneralData()");
    settingsLoaded = false;
    XmlNode* root = XmlStash::LoadXMLFile(L"ComfyCakesScoresAndSettings.xml", 0x1c);
    if (!root)
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGeneralData() - Failed to load the general data.");
        return false;
    }
    const XmlNode* generalNode = root->XPathElementSearchSingle(L"/GeneralData");
    if (!generalNode)
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGeneralData() - Couldn't get the general data node.");
        delete root;
        return false;
    }
    if (!generalData->FromXml(generalNode))
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGeneralData() - Couldn't validate and load the general data buffer.");
        generalData->ResetToDefault();
        delete root;
        return false;
    }
    if (!tipManager->FromXml(root))
    {
        Log(0x40001u, L"ComfyCakesGame::LoadGameStats() - Error loading the tip manager data");
        delete root;
        return false;
    }
    delete root;
    settingsLoaded = true;
    return true;
}

// FUNCTION: PURBLEPLACE 0x01043b4a
bool ComfyCakesGame::SaveGeneralData()
{
    Log(0x400000u, L"ComfyCakesGame::SaveGeneralData()");
    XmlNode node;
    node.SetNodeName(L"SettingsData");
    if (!generalData->ToXml(&node))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGeneralData() - Failed to serialize the general data.");
        return false;
    }
    if (!tipManager->ToXml(&node))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGame() - Error saving the tip manager data");
        return false;
    }
    if (!XmlStash::SaveXMLFile(L"ComfyCakesScoresAndSettings.xml", &node, 0x1c, true))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGeneralData() - Failed to save out the stats.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01043c16
bool ComfyCakesGame::GetHasGameStarted()
{
    return stats->startPending == false;
}

// FUNCTION: PURBLEPLACE 0x01043c24
void ComfyCakesGame::ResetStatistics()
{
    if (generalData)
    {
        for (unsigned int mode = 0; mode < 3; ++mode)
        {
            for (unsigned int place = 0; place < 5; ++place)
            {
                generalData->highScores[mode * 5 + place] = 0;
                generalData->scoreDates[mode * 5 + place] = 0;
            }
            generalData->gamesPlayed[mode] = 0;
            generalData->gamesWon[mode] = 0;
            generalData->percentWon[mode] = 0;
            generalData->averageBadCakes[mode] = 0;
            generalData->totalMissedCakes[mode] = 0;
        }
        if (!SaveGeneralData())
            Log(0x400001u, L"ComfyCakesGame::ResetStatistics() - Failed to save erased stats out to disk.");
    }
    else
    {
        Log(0x400001u, L"ComfyCakesGame::ResetStatistics() - Settings data is NULL");
    }
}

// FUNCTION: PURBLEPLACE 0x01043cb4
void ComfyCakesGame::UpdateUI()
{
    const ComfyCakesDifficultySettings& rules = *difficultySettings[stats->difficulty];
    if (finishedCountDirty)
    {
        wchar_t* text =
            LocalizeMessage(L"|54274|CC_UI|Cakes Finished: %1!d!/%2!d!", stats->correctCakes, rules.cakesNeeded);
        if (text)
        {
            Engine_SetStatusBarText(1, text);
            LocalFree(text);
        }
        finishedCountDirty = false;
    }
    if (missedCountDirty)
    {
        if (stats->difficulty)
        {
            wchar_t* text = LocalizeMessage(L"|45400|CC_UI|Incorrect Cakes: %1!d!/%2!d!", stats->incorrectCakes,
                                            rules.missedCakesAllowed);
            if (text)
            {
                Engine_SetStatusBarText(2, text);
                LocalFree(text);
            }
        }
        missedCountDirty = false;
    }

    float ratio = timeAttackMode && rules.timeAttackAllowed ? stats->timeAttackBeltTimer / rules.numTimeToAdvanceBelt
                                                            : stats->slideTimer / rules.beltSlideTime;
    if (!(ratio < 1.0f))
        ratio = 1.0f;
    if (timerNode2)
        timerNode2->SetPosition(12 + static_cast<int>(ratio * 32.0f), timerNode2->y);
}

// FUNCTION: PURBLEPLACE 0x01043da1
Cake* ComfyCakesGame::GetCake(int position)
{
    return conveyor->GetCake(position);
}

// FUNCTION: PURBLEPLACE 0x01043db2
int ComfyCakesGame::CheckEndCondition(bool showChef)
{
    Log(0x400000u, L"ComfyCakesGame::CheckEndCondition()");
    const ComfyCakesDifficultySettings& rules = *difficultySettings[stats->difficulty];
    const wchar_t* lossTip = 0;
    if (static_cast<unsigned int>(stats->correctCakes) < static_cast<unsigned int>(rules.cakesNeeded))
    {
        if (stats->difficulty &&
            static_cast<unsigned int>(stats->incorrectCakes) >= static_cast<unsigned int>(rules.missedCakesAllowed))
            lossTip = L"GameLoseTooMany";
        else if (conveyor->IsFull())
            lossTip = L"GameLoseLineClog";
        else
            return state;
    }
    if (lossTip && showChef)
        chef->Show(PurbleChef::Lost, false, lossTip, false, -1);
    finishedCountDirty = missedCountDirty = true;
    return lossTip ? 3 : 2;
}
// FUNCTION: PURBLEPLACE 0x01043e40
void ComfyCakesGame::SetLocked(bool value)
{
    locked = value;
}

// FUNCTION: PURBLEPLACE 0x01043e52
bool ComfyCakesGame::GetLocked()
{
    return locked;
}

// FUNCTION: PURBLEPLACE 0x01043e59
void ComfyCakesGame::OnEndSlideLeft()
{
    locked = false;
}

// FUNCTION: PURBLEPLACE 0x01043e61
void ComfyCakesGame::ComputeScore()
{
    const ComfyCakesDifficultySettings& rules = *difficultySettings[stats->difficulty];
    stats->correctPoints = rules.rightCakePoints * stats->correctCakes;
    stats->missedPoints = rules.wrongCakePoints * stats->incorrectCakes;

    Cake* order = cakeScreen->GetCake();
    unsigned int movesPerCake = 0;
    if (order)
    {
        for (unsigned int i = 0; i < order->layerArray.count; ++i)
        {
            Layer* layer = order->GetLayer(i);
            movesPerCake += layer->station == 0 || layer->type == 13 ? 2 : 1;
        }
    }

    const unsigned int target = movesPerCake * rules.cakesNeeded;
    const unsigned int moves = stats->movesMade;
    stats->moveBonus = 0;

    static const float fractions[] = {0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f};
    for (int tier = 0; tier <= 10; ++tier)
    {
        const float fraction = fractions[tier];
        unsigned int allowance = static_cast<unsigned int>(static_cast<double>(fraction) * target);
        if (moves <= target + allowance)
        {
            stats->moveBonus = rules.movesMadeScorePercent[tier];
            break;
        }
    }
    if (stats->difficulty && stats->singleCake)
    {
        if (static_cast<unsigned int>(stats->moveBonus) < 100)
            stats->moveBonus = 0;
        else
            stats->moveBonus -= 100;
    }
    stats->score = stats->correctPoints + stats->missedPoints + stats->moveBonus;
}
// FUNCTION: PURBLEPLACE 0x0104408a
void ComfyCakesGame::UpdateStats(bool won, unsigned int points)
{
    unsigned int difficulty = static_cast<unsigned int>(stats->difficulty);
    ++generalData->gamesPlayed[difficulty];
    if (won)
    {
        ++generalData->gamesWon[difficulty];
        if (stats->score > generalData->highScores[difficulty * 5 + 4])
        {
            __time64_t now;
            _time64(&now);
            generalData->highScores[difficulty * 5 + 4] = stats->score;
            generalData->scoreDates[difficulty * 5 + 4] = static_cast<unsigned __int64>(now);
            if (stats->score > 0)
            {
                for (int i = 4; i > 0; --i)
                {
                    if (static_cast<unsigned int>(generalData->highScores[difficulty * 5 + i]) >
                        static_cast<unsigned int>(generalData->highScores[difficulty * 5 + i - 1]))
                    {
                        int tmpScore = generalData->highScores[difficulty * 5 + i - 1];
                        generalData->highScores[difficulty * 5 + i - 1] = generalData->highScores[difficulty * 5 + i];
                        generalData->highScores[difficulty * 5 + i] = tmpScore;
                        unsigned __int64 tmpDate = generalData->scoreDates[difficulty * 5 + i - 1];
                        generalData->scoreDates[difficulty * 5 + i - 1] = generalData->scoreDates[difficulty * 5 + i];
                        generalData->scoreDates[difficulty * 5 + i] = tmpDate;
                    }
                }
            }
        }
    }
    unsigned int playedCount = generalData->gamesPlayed[difficulty];
    unsigned int wonCount = generalData->gamesWon[difficulty];
    generalData->percentWon[difficulty] =
        static_cast<unsigned int>(static_cast<double>(wonCount) / static_cast<double>(playedCount) * percentScale);
    generalData->totalMissedCakes[difficulty] += points;
    generalData->averageBadCakes[difficulty] = static_cast<unsigned int>(
        static_cast<double>(generalData->totalMissedCakes[difficulty]) / static_cast<double>(playedCount));
}
// FUNCTION: PURBLEPLACE 0x0104423b
void ComfyCakesGame::ReloadVars()
{
    tweakVars->Load(L"ComfyCakesVars.xml");
}

// FUNCTION: PURBLEPLACE 0x01044249
void ComfyCakesGame::ToggleTimeAttackMode()
{
    timeAttackMode = timeAttackMode == false;
}

// FUNCTION: PURBLEPLACE 0x01044254
bool ComfyCakesGame::GetSingleCake()
{
    return generalData->singleCake;
}

// FUNCTION: PURBLEPLACE 0x01044262
void ComfyCakesGame::SetSingleCake(bool value)
{
    generalData->singleCake = value;
}

// FUNCTION: PURBLEPLACE 0x01044274
void ComfyCakesGame::PlaySlideLeftHighlightAnimation()
{
    slideLeftNode->ResumeAnimation(slideLeftAnimation);
}

// FUNCTION: PURBLEPLACE 0x01044286
void ComfyCakesGame::PlaySlideRightHighlightAnimation()
{
    slideRightNode->ResumeAnimation(slideRightAnimation);
}
// FUNCTION: PURBLEPLACE 0x01044298
int ComfyCakesGame::OnWinAnimStop()
{
    Log(0x400000u, L"ComfyCakesGame::OnWinAnimStop()");
    int result = 1;
    tipManager->OnGameEnded();
    int dialog = ShowComfyCakesGameWonDialog();
    if (dialog != 1099)
    {
        if (dialog == 1127)
        {
            result = 4;
            g_pPurblePlaceManager->SetState(0);
        }
        else if (dialog == 1100)
        {
            result = 4;
            PostMessageW(g_hWnd, WM_CLOSE, 0, 0);
        }
    }
    return result;
}

// FUNCTION: PURBLEPLACE 0x01044305
int ComfyCakesGame::OnLoseAnimStop()
{
    Log(0x400000u, L"ComfyCakesGame::OnLoseAnimStop()");
    int result = 1;
    tipManager->OnGameEnded();
    int dialog = ShowComfyCakesGameLoseDialog();
    if (dialog != 1069)
    {
        if (dialog == 1130)
        {
            result = 4;
            g_pPurblePlaceManager->SetState(0);
        }
        else if (dialog == 1070)
        {
            result = 4;
            PostMessageW(g_hWnd, WM_CLOSE, 0, 0);
        }
    }
    return result;
}

// FUNCTION: PURBLEPLACE 0x01044372
void ComfyCakesGame::OnAnimationInt(Event_AnimationInt* event)
{
    if (event->animationId != conveyorPlatformAnimation)
        return;

    Cake* cake = static_cast<Cake*>(event->sender->animationContext);
    if (cake)
    {
        cake->SetVisible(false);
        cake->SetWaxPaperVisibility(false);
        trashCan->ResumeAnimation(trashCanAnimation);
        trashCan->animationContext = cake;
    }
}

// FUNCTION: PURBLEPLACE 0x010443d9
void ComfyCakesGame::OnAnimationFrame(Event_AnimationFrame* event)
{
    NodeBase* target;
    if (event->animationId == trashCanAnimation)
        target = trashCan;
    else if (event->animationId == droppingBoxAnimation)
        target = droppingBox;
    else
        return;

    unsigned int frame = wcstoul(event->text, 0, 10);
    static_cast<NodeSprite*>(target)->SetAnimation(frame, true, true);
}

// FUNCTION: PURBLEPLACE 0x01044431
bool ComfyCakesGame::InitGame(const XmlNode* node, NodeBase* parent)
{
    return true;
}

// FUNCTION: PURBLEPLACE 0x01044436
bool ComfyCakesGame::DeleteSavedGameState()
{
    Log(0x400000u, L"ComfyCakesGame::DeleteSavedGameState()");
    return XmlStash::RemoveFile(CC_SAVE_FILENAME, 0x28);
}
// FUNCTION: PURBLEPLACE 0x01044454
bool ComfyCakesGame::Hide()
{
    Log(0x400000u, L"ComfyCakesGame::Hide()");
    GameAudio::StopAllSounds();
    GameAudio::Unpin(0);
    GameAudio::Unpin(1);
    GameAudio::Unpin(3);
    GameAudio::Unpin(4);
    GameAudio::Unpin(5);
    GameAudio::Unpin(0x10);
    GameAudio::Unpin(0x12);
    GameAudio::Unpin(0x18);
    tipManager->tipManager->DestroyTip();
    tipManager->OnGameEnded();
    tipManager->tipManager->RemoveGlobalListeners();
    if (inputRegistered)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(this);
        g_pUserInterface->RemoveGlobalMouseHandler(this);
        inputRegistered = false;
    }
    CleanupGame();
    gameRoot->SetVisible(false);
    return false;
}
// FUNCTION: PURBLEPLACE 0x0104450e
bool ComfyCakesGame::SetDifficulty(int value)
{
    generalData->difficulty = value;
    return false;
}

// FUNCTION: PURBLEPLACE 0x01044522
void ComfyCakesGame::OnLeaveState(int previous)
{
    Log(0x400000u, L"ComfyCakesGame::OnLeaveState()::iOldState == %d", previous);
    switch (previous)
    {
    case 1:
        focusDefault->interactive = false;
        if (Engine_IsMediaCenter())
        {
            focusNode1->interactive = false;
            focusNode2->interactive = false;
        }
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x01044571
int ComfyCakesGame::OnRunState(int current)
{
    int next = current;
    switch (current)
    {
    case 1:
        tipManager->Update();
        break;
    case 2:
        if (chef->state == 0 && !droppingBox->IsAnimationPlaying(droppingBoxAnimation) &&
            !cakeBox->IsAnimationPlaying(cakeBoxAnimation))
            next = OnWinAnimStop();
        break;
    case 3:
        if (chef->state == 0 && !conveyorPlatform->IsAnimationPlaying(conveyorPlatformAnimation))
            next = OnLoseAnimStop();
        break;
    }
    return next;
}
// FUNCTION: PURBLEPLACE 0x01044608
void ComfyCakesGame::CompareCake(Cake* other)
{
    int compareResult = cakeScreen->GetCake()->Compare(other);
    stats->lastCakeCorrect = compareResult == 0;
    if (stats->lastCakeCorrect)
        ++stats->correctCakes;
    else
        ++stats->incorrectCakes;
}
// FUNCTION: PURBLEPLACE 0x01044648
void ComfyCakesGame::ShowTimer(bool show)
{
    stats->timeAttackBeltTimer = 0.0f;
    stats->slideTimer = 0.0f;
    timerNode1->SetVisible(show);
    timerNode2->SetVisible(show);
    redLight->SetVisible(show);
    redLight->StopAnimation(timerAnimation);
    static_cast<NodeSprite*>(redLight)->SetCurrentFrame(0);
}

// FUNCTION: PURBLEPLACE 0x010446a7
bool ComfyCakesGame::SavedGameExists()
{
    return XmlStash::FileExists(CC_SAVE_FILENAME, 0x28);
}

// FUNCTION: PURBLEPLACE 0x01044737
void ComfyCakesGame::Cleanup()
{
    CleanupGame();
    if (gameRoot)
    {
        gameRoot->DeleteSelf();
        gameRoot = 0;
    }
    delete tweakVars;
    tweakVars = 0;
    for (int i = 0; i < 3; ++i)
    {
        delete difficultySettings[i];
        difficultySettings[i] = 0;
    }
    delete stats;
    stats = 0;
    delete generalData;
    generalData = 0;
}

// FUNCTION: PURBLEPLACE 0x010447a6
void ComfyCakesGame::ResetSoundAndAnimation()
{
    GameAudio::StopAllSounds();
    if (chef)
        chef->Reset();
    CakeScreen* screen = cakeScreen;
    if (screen)
        screen->ClearScreen();
    if (trashCan)
    {
        trashCan->StopAnimation(trashCanAnimation);
        static_cast<NodeSprite*>(trashCan)->SetAnimation(0, true, true);
        trashCan->animationContext = 0;
    }
    if (droppingBox)
    {
        droppingBox->StopAnimation(droppingBoxAnimation);
        static_cast<NodeSprite*>(droppingBox)->SetAnimation(0, true, true);
        droppingBox->SetVisible(false);
        droppingBox->animationContext = 0;
    }
    if (cakeBox)
    {
        cakeBox->StopAnimation(cakeBoxAnimation);
        cakeBox->SetPosition(cakeBoxX, cakeBoxY);
        cakeBox->SetVisible(false);
        cakeBox->animationContext = 0;
    }
    if (conveyorPlatform)
    {
        conveyorPlatform->StopAnimation(conveyorPlatformAnimation);
        static_cast<NodeSprite*>(conveyorPlatform)->SetCurrentFrame(0);
        conveyorPlatform->animationContext = 0;
    }
    ComfyCakesDifficultySettings* settings = difficultySettings[generalData->difficulty];
    for (unsigned int i = 0; i < historySlots.count; ++i)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(historySlots.data[i]);
        sprite->StopAnimation(slotAnimations.data[i]);
        sprite->SetCurrentFrame(0);
        sprite->SetAlpha(-static_cast<int>(i < static_cast<unsigned int>(settings->cakesNeeded)));
    }
    if (shippingSign)
    {
        shippingSign->StopAnimation(shippingSignNoDeliveryAnimation);
        shippingSign->StopAnimation(shippingSignDeliveryAnimation);
        static_cast<NodeSprite*>(shippingSign)->SetAnimation(0, true, true);
    }
    if (slideLeftNode)
    {
        slideLeftNode->StopAnimation(slideLeftAnimation);
        static_cast<NodeSprite*>(slideLeftNode)->SetAlpha(0);
    }
    if (slideRightNode)
    {
        slideRightNode->StopAnimation(slideRightAnimation);
        static_cast<NodeSprite*>(slideRightNode)->SetAlpha(0);
    }
    for (unsigned int i = 0; i < tools.count; ++i)
        tools.data[i]->StopHighlightAnimation();
    if (conveyor)
        conveyor->ResetBeltAnimations();
    if (rightBelt)
    {
        rightBelt->StopAnimation(rightBeltAnimation);
        static_cast<NodeSprite*>(rightBelt)->SetCurrentFrame(0);
    }
}
// FUNCTION: PURBLEPLACE 0x010449ea
bool ComfyCakesGame::SaveGame()
{
    Log(0x400000u, L"ComfyCakesGame::SaveGame()");
    XmlNode node;
    node.SetNodeName(L"RoundData");
    if (!stats->ToXml(&node))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGame() - Failed to serialize the round data.");
        return false;
    }
    for (unsigned int i = 0; i < tools.count; ++i)
        tools.data[i]->CompleteTool();
    CakeScreen* screen = cakeScreen;
    if (!screen->GetCakeToXml(&node))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGame() - Failed to serialize the correct cake.");
        return false;
    }
    if (!conveyor->ToXml(&node))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGame() - Failed to serialize the conveyor belt.");
        return false;
    }
    if (!XmlStash::SaveXMLFile(CC_SAVE_FILENAME, &node, 0x28, false))
    {
        Log(0x400001u, L"ComfyCakesGame::SaveGame() - Failed to save out the round data stash.");
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01044af8
void ComfyCakesGame::RecordLoss()
{
    UpdateStats(false, stats->incorrectCakes);
    SaveGeneralData();
}

// FUNCTION: PURBLEPLACE 0x01044b12
void ComfyCakesGame::OnUserEndedGame()
{
    ResetSoundAndAnimation();
    tipManager->OnGameEnded();
    g_pPurblePlaceManager->DestroyAllTimedEvents();
    if (!stats->startPending && !GetHasGameEnded())
        RecordLoss();
}

__declspec(noinline) bool ComfyCakesGame::GetHasGameEnded()
{
    return state == 2 || state == 3;
}

// FUNCTION: PURBLEPLACE 0x01044b4b
void ComfyCakesGame::RunTimer(float deltaTime)
{

    if (slideTime >= 0.0f)
    {
        slideTime -= deltaTime;
        return;
    }
    if (!stats->difficulty || stats->startPending)
        return;

    ComfyCakesDifficultySettings& rules = *difficultySettings[stats->difficulty];
    const bool beltStopped = locked || conveyor->GetBeltLocked();
    if (!beltStopped)
    {
        stats->slideTimer += deltaTime;
        if (rules.timeAttackAllowed)
        {
            stats->timeAttackBeltTimer += deltaTime;
            if (!stats->timeAttackNewCakeTimerLocked)
                stats->timeAttackNewCakeTimer += deltaTime;
        }
    }

    const int previousSecond = static_cast<int>(stats->elapsedSeconds);
    stats->elapsedSeconds += deltaTime;
    if (previousSecond != static_cast<int>(stats->elapsedSeconds))
        roundTimerDirty = true;

    if (state != 1 || beltStopped)
        return;

    if (timeAttackMode && rules.timeAttackAllowed)
    {

        if (!conveyor->GetCake(0) && stats->timeAttackNewCakeTimer > rules.numTimeToAddCake)
        {
            conveyor->AddCake();
            stats->slidesSinceLastCake = 0;
            rules.numTimeToAddCake -= rules.numAccelerationToAddCakeTime;
            if (rules.numTimeToAddCake < rules.numMinTimeToAddCake)
                rules.numTimeToAddCake = rules.numMinTimeToAddCake;
            stats->timeAttackNewCakeTimerLocked = true;
            stats->timeAttackNewCakeTimer = 0.0f;
        }
        else if (stats->timeAttackBeltTimer > rules.numTimeToAdvanceBelt)
        {
            stats->timeAttackBeltTimer -= rules.numTimeToAdvanceBelt;
            tipManager->OnArrowButtonClick(static_cast<NodeButton*>(rightButton));
            Log(0x400000u, L"ComfyCakesGame::RunTimer() - Timer went off, sliding Right and adding cake.");
            conveyor->SlideRight(false);
        }
        return;
    }

    if (stats->slideTimer < rules.beltSlideTime)
        return;
    tipManager->OnArrowButtonClick(static_cast<NodeButton*>(rightButton));
    Log(0x400000u, L"ComfyCakesGame::RunTimer() - Timer went off, sliding Right.");
    conveyor->SlideRight(false);
    stats->slideTimer = 0.0f;
    if (stats->lastCakeEnteredFirstStation)
    {
        ++stats->slidesSinceLastCake;
        Log(0x400000u, L"ComfyCakesGame::RunTime() - Increment to: m_pRoundData->m_uiNumSlides == %d",
            stats->slidesSinceLastCake);
        if (stats->difficulty && !stats->singleCake && stats->slidesSinceLastCake >= rules.numSlidesToAddCake)
        {
            Log(0x400000u, L"ComfyCakesGame::RunTimer() - Timer went off, adding a new cake.");
            conveyor->AddCake();
            stats->slidesSinceLastCake = 0;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01044de3
void ComfyCakesGame::OnToolUsed(int position, int station, int type)
{
    Log(0x400000u, L"ComfyCakesGame::OnToolUsed()::iPosition == %d", position);
    Log(0x400000u, L"ComfyCakesGame::OnToolUsed()::iStation == %d", station);
    Log(0x400000u, L"ComfyCakesGame::OnToolUsed()::iType == %d", type);
    if (!g_pPurblePlaceManager->settings->showTips)
        return;
    Cake* cake = conveyor->GetCake(position);
    if (cake && !cake->orderHighlighted)
    {
        int result = cake->Compare(cakeScreen->GetCake());
        if (result == 3 || result == 0)
        {
            if (!firstFillingShown && station == 3)
            {
                tipManager->ShowSimpleTip(chef->overlayNode, L"GamePlayFirstFilling", 0, 0, false);
                firstFillingShown = true;
                PlaySlideLeftHighlightAnimation();
            }
        }
        else
        {
            cakeScreen->PlayHighlightAnimation();
            cake->orderHighlighted = true;
        }
    }
    if (!g_pPurblePlaceManager->settings->showTips || stats->difficulty == 2 || matchedOrderShown)
        return;
    cake = conveyor->GetCake(position);
    if (cake && !cake->Compare(cakeScreen->GetCake()))
    {
        chef->Show(PurbleChef::Talking, false, L"CakeMatchedOrder", false, -1);
        matchedOrderShown = true;
    }
}

// FUNCTION: PURBLEPLACE 0x01044f22
void ComfyCakesGame::SlideLeft()
{
    slideTime = 0.0f;
    if (state == 1 && conveyor && !locked)
    {
        GameAudio::PlaySoundProto(4, false, 0);
        for (unsigned int i = 0; i < tools.count; ++i)
            tools.data[i]->CompleteTool();
        tipManager->OnArrowButtonClick(static_cast<NodeButton*>(leftButton));
        if (!stats->startPending && conveyor->SlideLeft() == true)
        {
            stats->timeAttackBeltTimer = 0.0f;
            stats->slideTimer = 0.0f;
            ++stats->slidesSinceLastCake;
        }
    }
}
// FUNCTION: PURBLEPLACE 0x01044fae
void ComfyCakesGame::SlideRight()
{
    slideTime = 0.0f;
    if (state == 1 && conveyor && !locked)
    {
        GameAudio::PlaySoundProto(5, false, 0);
        for (unsigned int i = 0; i < tools.count; ++i)
            tools.data[i]->CompleteTool();
        tipManager->OnArrowButtonClick(static_cast<NodeButton*>(rightButton));
        if (stats->lastCakeEnteredFirstStation && stats->difficulty && !stats->singleCake)
        {
            const unsigned int limit = difficultySettings[stats->difficulty]->numSlidesToAddCake;
            if (stats->slidesSinceLastCake + 1 >= limit)
            {
                conveyor->SlideRight(true);
                ++stats->slidesSinceLastCake;
                conveyor->AddCake();
                stats->slidesSinceLastCake = 0;
                return;
            }
        }
        if (!stats->startPending && conveyor->SlideRight(false))
        {
            ++stats->slidesSinceLastCake;
            stats->timeAttackBeltTimer = 0.0f;
            stats->slideTimer = 0.0f;
        }
    }
}
// FUNCTION: PURBLEPLACE 0x0104508f
const XmlNode* ComfyCakesGame::GetLayerXML(unsigned int layerType, unsigned int shape)
{
    Log(0x400000u, L"ComfyCakesGame::GetLayerXML()::uiLayerType == %u", layerType);
    Log(0x400000u, L"ComfyCakesGame::GetLayerXML()::uiLayerShape == %u", shape);
    const XmlNode* child = layerXml->GetChild(layerType);
    if (layerType != 8 && layerType != 6 && layerType != 9 && layerType != 7 && layerType != 5 && layerType != 4 &&
        layerType != 3)
    {
        if (!child)
        {
            Log(0x400001u, L"ComfyCakesGame::GetLayerXML() - Got a null layer node.");
            return 0;
        }
        unsigned int count = 0;
        const XmlNode** list = child->XPathElementSearch(L"/Shape", &count);
        if (!list)
        {
            Log(0x400001u, L"ComfyCakesGame::GetLayerXML() - Got an empty node list.");
            return 0;
        }
        if (count != 3)
        {
            Log(0x400001u, L"ComfyCakesGame::GetLayerXML() - Wrong number of shape nodes in layer xml.");
            delete[] list;
            return 0;
        }
        switch (shape)
        {
        case 3:
            child = list[0];
            break;
        case 4:
            child = list[1];
            break;
        case 5:
            child = list[2];
            break;
        default:
            Log(0x400001u, L"ComfyCakesGame::GetLayerXML() - Bad shape given for layer.");
            delete[] list;
            return 0;
        }
        delete[] list;
    }
    return child;
}

// FUNCTION: PURBLEPLACE 0x01045196
const XmlNode* ComfyCakesGame::GetGlazeXML(unsigned int layerType, unsigned int shape)
{
    Log(0x400000u, L"ComfyCakesGame::GetGlazeXML()::uiLayerType == %u", layerType);
    Log(0x400000u, L"ComfyCakesGame::GetGlazeXML()::uiLayerShape == %u", shape);
    const XmlNode* child = glazeXml->GetChild(layerType - 15);
    if (!child)
    {
        Log(0x400001u, L"ComfyCakesGame::GetGlazeXML() - Got a null layer node.");
        return 0;
    }
    unsigned int count = 0;
    const XmlNode** list = child->XPathElementSearch(L"/Shape", &count);
    if (!list)
    {
        Log(0x400001u, L"ComfyCakesGame::GetGlazeXML() - Got an empty node list.");
        return 0;
    }
    if (count != 3)
    {
        Log(0x400001u, L"ComfyCakesGame::GetGlazeXML() - Wrong number of shape nodes in layer xml.");
        delete[] list;
        return 0;
    }
    const XmlNode* result;
    switch (shape)
    {
    case 3:
        result = list[0];
        break;
    case 4:
        result = list[1];
        break;
    case 5:
        result = list[2];
        break;
    default:
        Log(0x400001u, L"ComfyCakesGame::GetGlazeXML() - Bad shape given for layer.");
        delete[] list;
        return 0;
    }
    delete[] list;
    return result;
}
// FUNCTION: PURBLEPLACE 0x01045263
void ComfyCakesGame::OnFocusGetNodeAtDir(void* eventPtr)
{
    Event_FocusGetNodeAtDir* event = static_cast<Event_FocusGetNodeAtDir*>(eventPtr);
    event->tabIndex = -1;
    NodeBase* result = 0;
    bool clearFlag = true;

    if (g_pUserInterface->GetCurrentFocus() == focusNode1 && focusNode1)
    {
        int dir = event->direction;
        if (dir == 0)
        {
            result = focusGroups[0].data[0];
        }
        else if (dir == 2)
        {
            if (IsRTL())
                result = focusNode2;
            else
                result = focusDefault;
        }
        else if (dir == 3)
        {
            if (!IsRTL())
                result = focusNode2;
            else
                result = focusDefault;
        }
    }
    else if (g_pUserInterface->GetCurrentFocus() == focusNode2 && focusNode2)
    {
        int dir = event->direction;
        if (dir == 0)
        {
            if (stats->difficulty)
                result = focusGroups[3].data[0];
            else
                result = focusGroups[2].data[0];
        }
        else if (dir == 2)
        {
            if (!IsRTL())
                result = focusNode1;
        }
        else if (dir == 3)
        {
            if (IsRTL())
                result = focusNode1;
        }
    }
    else if (g_pUserInterface->GetCurrentFocus() == focusDefault)
    {
        int dir = event->direction;
        if (dir == 1)
        {
            if (Engine_IsMediaCenter())
                result = focusNode1;
        }
        else if (dir == 3)
        {
            result = leftButton;
        }
    }
    else if (g_pUserInterface->GetCurrentFocus() == leftButton)
    {
        int dir = event->direction;
        if (dir == 1)
            result = focusGroups[0].data[2];
        else if (dir == 2)
            result = focusDefault;
        else if (dir == 3)
            result = rightButton;
    }
    else if (g_pUserInterface->GetCurrentFocus() == rightButton)
    {
        int dir = event->direction;
        if (dir == 1)
        {
            if (stats->difficulty)
                result = focusGroups[2].data[2];
            else
                result = focusGroups[1].data[2];
        }
        else if (dir == 2)
        {
            result = leftButton;
        }
    }
    else
    {
        unsigned int groupIndex = 0;
        unsigned int itemIndex = 0;
        bool found = false;
        for (; groupIndex < 7; ++groupIndex)
        {
            Array<NodeBase*>& group = focusGroups[groupIndex];
            for (itemIndex = 0; itemIndex < group.count; ++itemIndex)
            {
                if (group.data[itemIndex] == g_pUserInterface->GetCurrentFocus())
                {
                    found = true;
                    break;
                }
            }
            if (found)
                break;
        }
        if (!found)
        {
            if (focusGroups[0].count)
                result = focusGroups[0].data[0];
            else
                clearFlag = false;
        }
        else
        {
            int dir = event->direction;
            if (dir == 0)
            {
                if (itemIndex + 1 < focusGroups[groupIndex].count && focusGroups[groupIndex].data[itemIndex + 1])
                {
                    result = focusGroups[groupIndex].data[itemIndex + 1];
                }
                else if (groupIndex >= static_cast<unsigned int>((stats->difficulty != 0) + 1))
                {
                    result = rightButton;
                }
                else
                {
                    result = leftButton;
                }
            }
            else if (dir == 1)
            {
                if (static_cast<int>(itemIndex - 1) >= 0)
                {
                    NodeBase* candidate = focusGroups[groupIndex].data[itemIndex - 1];
                    if (candidate)
                    {
                        focusWrapUsed = false;
                        result = candidate;
                    }
                }
                if (!result)
                {
                    if (!Engine_IsMediaCenter())
                    {
                        clearFlag = false;
                    }
                    else if (!focusWrapUsed)
                    {
                        focusWrapUsed = true;
                        clearFlag = false;
                    }
                    else
                    {
                        unsigned int threshold = static_cast<unsigned int>((stats->difficulty != 0) + 2);
                        if (groupIndex >= threshold || (result = focusNode1) == 0)
                        {
                            result = focusNode2;
                            if (!result)
                                clearFlag = false;
                        }
                    }
                }
            }
            else if (dir == 2)
            {
                if (groupIndex > 0)
                {
                    Array<NodeBase*>& prev = focusGroups[groupIndex - 1];
                    if (itemIndex < prev.count)
                        result = prev.data[itemIndex];
                    if (!result && itemIndex + 1 < prev.count)
                        result = prev.data[itemIndex + 1];
                }
                else
                {
                    for (int g = 6; g > 0; --g)
                    {
                        Array<NodeBase*>& group = focusGroups[g];
                        if (group.count)
                        {
                            if (itemIndex < group.count && group.data[itemIndex])
                            {
                                NodeBase* candidate = group.data[itemIndex];
                                if (candidate->parent->visible)
                                {
                                    result = candidate;
                                    break;
                                }
                            }
                            else if (itemIndex + 1 < group.count && group.data[itemIndex + 1])
                            {
                                NodeBase* candidate = group.data[itemIndex + 1];
                                if (candidate->parent->visible)
                                {
                                    result = candidate;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else if (dir == 3)
            {
                if (groupIndex + 1 < 7)
                {
                    Array<NodeBase*>& next = focusGroups[groupIndex + 1];
                    if (itemIndex < next.count && next.data[itemIndex])
                    {
                        if (next.data[itemIndex]->parent->visible)
                            result = next.data[itemIndex];
                        else
                            result = focusGroups[0].data[itemIndex];
                    }
                    else if (itemIndex + 1 < next.count)
                    {
                        result = next.data[itemIndex + 1];
                    }
                }
                else
                {
                    result = focusGroups[0].data[itemIndex];
                }
            }
            else
            {
                clearFlag = false;
            }
        }
    }
    if (result)
        event->tabIndex = static_cast<int>(result->GetTabIndex());
    if (clearFlag)
        focusWrapUsed = false;
}

// FUNCTION: PURBLEPLACE 0x0104567e
void ComfyCakesGame::OnFocusGetNextTabNode(void* eventPtr)
{
    Event_FocusGetNextTabNode* event = static_cast<Event_FocusGetNextTabNode*>(eventPtr);
    event->tabIndex = -1;
    NodeBase* source = event->sender;
    NodeBase* result = 0;

    if ((source == focusNode1 && focusNode1) || (source == focusNode2 && focusNode2))
    {
        if (!event->shiftHeld)
            result = focusGroups[0].data[0];
        else
            result = focusDefault;
    }
    else if (source == leftButton || source == rightButton)
    {
        if (!event->shiftHeld)
        {
            result = focusDefault;
        }
        else
        {
            for (int i = 6; i > 0; --i)
            {
                Array<NodeBase*>& group = focusGroups[i];
                if (group.count != 0)
                {
                    NodeBase* candidate = group.data[0];
                    if (candidate && candidate->parent->visible)
                    {
                        result = candidate;
                        break;
                    }
                }
                if (group.count <= 1)
                    continue;
                NodeBase* second = group.data[1];
                if (!second || !second->parent->visible)
                    continue;
                NodeBase* chosen = 0;
                if (i > 1)
                {
                    Array<NodeBase*>& prev = focusGroups[i - 1];
                    if (second->parent == prev.data[1]->parent)
                    {
                        chosen = prev.data[0];
                        if (!chosen)
                            chosen = prev.data[1];
                    }
                }
                if (!chosen)
                {
                    chosen = group.data[0];
                    if (!chosen)
                        chosen = second;
                }
                result = chosen;
                break;
            }
        }
    }
    else if (source == focusDefault)
    {
        if (event->shiftHeld)
            result = leftButton;
        else if (Engine_IsMediaCenter())
            result = focusNode1;
        else
            result = focusGroups[0].data[0];
    }
    else
    {
        int groupIndex = 0;
        for (; groupIndex < 7; ++groupIndex)
        {
            Array<NodeBase*>& group = focusGroups[groupIndex];
            bool found = false;
            for (unsigned int j = 0; j < group.count; ++j)
            {
                if (group.data[j] == source)
                {
                    found = true;
                    break;
                }
            }
            if (found)
                break;
        }
        if (event->shiftHeld)
        {
            if (groupIndex > 0)
            {
                Array<NodeBase*>& group = focusGroups[groupIndex];
                if (group.count > 0)
                {
                    if (group.data[0])
                    {
                        NodeBase* candidate;
                        if (groupIndex > 1)
                        {
                            NodeBase* current = group.data[0];
                            NodeBase* prev = focusGroups[groupIndex - 1].data[0];
                            if (current->parent == prev->parent ||
                                current->parent == focusGroups[groupIndex - 2].data[0]->parent)
                                candidate = focusGroups[groupIndex - 2].data[0];
                            else
                                candidate = prev;
                        }
                        else
                        {
                            candidate = focusGroups[groupIndex - 1].data[0];
                        }
                        if (candidate && candidate->parent->visible)
                            result = candidate;
                    }
                    else if (group.count > 1 && group.data[1])
                    {
                        Array<NodeBase*>* chosenGroup;
                        if (groupIndex > 1)
                        {
                            NodeBase* current = group.data[1];
                            NodeBase* prev = focusGroups[groupIndex - 1].data[1];
                            if (current->parent == prev->parent ||
                                prev->parent == focusGroups[groupIndex - 2].data[1]->parent)
                                chosenGroup = &focusGroups[groupIndex - 2];
                            else
                                chosenGroup = &focusGroups[groupIndex - 1];
                        }
                        else
                        {
                            chosenGroup = &focusGroups[groupIndex - 1];
                        }
                        NodeBase* candidate = chosenGroup->data[0];
                        if (!candidate)
                            candidate = chosenGroup->data[1];
                        if (candidate && candidate->parent->visible)
                            result = candidate;
                    }
                }
            }
            if (!result)
            {
                if (Engine_IsMediaCenter())
                    result = focusNode1;
                else
                    result = focusDefault;
            }
        }
        else
        {
            if (groupIndex + 1 < 7)
            {
                Array<NodeBase*>& next = focusGroups[groupIndex + 1];
                if (next.count > 0)
                {
                    if (next.data[0])
                    {
                        NodeBase* candidate = next.data[0];
                        if (next.data[0]->parent == focusGroups[groupIndex].data[0]->parent)
                            candidate = focusGroups[groupIndex + 2].data[0];
                        if (candidate && candidate->parent->visible)
                            result = candidate;
                    }
                    else if (next.count > 1 && next.data[1])
                    {
                        NodeBase* candidate;
                        if (focusGroups[groupIndex].data[1]->parent == next.data[1]->parent)
                            candidate = focusGroups[groupIndex + 2].data[1];
                        else
                            candidate = next.data[1];
                        if (candidate && candidate->parent->visible)
                            result = candidate;
                    }
                }
            }
            if (!result)
                result = leftButton;
        }
    }
    if (result)
        event->tabIndex = static_cast<int>(result->GetTabIndex());
}
// FUNCTION: PURBLEPLACE 0x01045936
void ComfyCakesGame::ReturnToMainMenu()
{
    if (stats->startPending || GetHasGameEnded())
    {
        SetState(4);
        return;
    }
    tipManager->DestroyLastTip();
    g_pRenderManager->Render(true);
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(175);
    config.pszMainInstruction = MAKEINTRESOURCEW(176);
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(177);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(178);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = 1;
    results[0] = 1;
    results[1] = 2;
    int result;
    if (Engine_IsMediaCenter())
        result = DialogHelper::ShowDialog(&config, 0xed, results, 2, 0x4a1, 0);
    else
        result = DialogHelper::ShowDialog(&config, 0xae, results, 2, 0, 0);
    if (result == 1)
    {
        if (!SaveGeneralData())
            Log(0x400000u, L"ComfyCakesGame::ReturnToMainMenu(): Unable to save the statistics of the game");
        if (!SaveGame())
            Log(0x40001u, L"ComfyCakesGame::Hide(): Unable to save the state of the game");
        SetState(4);
    }
}
// FUNCTION: PURBLEPLACE 0x01045a55
void ComfyCakesGame::OnGameExit(bool save)
{
    Log(0x400000u, L"ComfyCakesGame::OnGameExit()");
    if (!stats->startPending)
    {
        if (!g_pComfyCakesGame->SaveGeneralData())
            Log(0x10001u, L"PurblePlaceManager::OnGameClose() - Failed to save out the stats.");
        if (state == 1 && save)
            SaveGame();
    }
}

// FUNCTION: PURBLEPLACE 0x01045aaf
void ComfyCakesGame::Update(float deltaTime)
{
    RunStateMachine();
    int mode = state;
    if (mode == 1)
    {
        if (chef)
            chef->Update(deltaTime);
        RunTimer(deltaTime);
        UpdateUI();
    }
    else if (mode == 2 || mode == 3)
    {
        if (chef)
            chef->Update(deltaTime);
    }
}
// FUNCTION: PURBLEPLACE 0x01045b19
void ComfyCakesGame::ShowTools(unsigned int mode)
{
    toolsLayoutActive = true;
    for (unsigned int i = 0; i < tools.count; ++i)
        tools.data[i]->node->SetVisible(true);

    const int shift = mode == 0 ? 1 : 0;
    for (unsigned int i = 0; i < 2 && i < tools.count; ++i)
    {
        Tool* tool = tools.data[i];
        tool->node->SetPosition(tool->xmlX + shift * 100, tool->node->y);
        if (i == 0)
            tool->machine->SetPosition(25, tool->machine->y);
        tool->SetBeltPosition(ConveyorBelt::TOOL_START_SLOT + i + shift);
    }
    if (tools.count > 2)
        tools.data[2]->node->SetVisible(mode != 0);
    if (tools.count > 5)
        tools.data[5]->node->SetVisible(mode == 2);
    for (unsigned int i = 0; i < tools.count; ++i)
        tools.data[i]->SetAccessibility(tools.data[i]->node->visible);
}

// FUNCTION: PURBLEPLACE 0x01045e6d
int ComfyCakesGame::GetDifficulty()
{
    return generalData->difficulty;
}

// FUNCTION: PURBLEPLACE 0x01045e74
ComfyCakesGame::~ComfyCakesGame()
{
    if (inputRegistered && g_pUserInterface)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(this);
        g_pUserInterface->RemoveGlobalMouseHandler(this);
        inputRegistered = false;
    }
    Cleanup();
    if (tipManager && tipManager->tipManager)
        tipManager->tipManager->DestroyTip();
    delete tipManager;
    tipManager = 0;
}

// FUNCTION: PURBLEPLACE 0x01045f25
bool ComfyCakesGame::Init(const XmlNode* node, NodeBase* parent)
{
    generalData = new ComfyCakesGeneralData();
    stats = new ComfyCakesRoundData();
    for (int i = 0; i < 3; ++i)
        difficultySettings[i] = new ComfyCakesDifficultySettings();
    tweakVars = new TweakVars();
    gameRoot = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!gameRoot)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::Init()", L"Failed to create the container.");
        Cleanup();
        return false;
    }
    if (!tipManager->Init(L"UI\\ComfyCakes\\ComfyCakesTips.xml", gameRoot))
    {
        Log(0x400001u, L"ComfyCakesGame::Init(): Unable to initialize the tip manager");
        Cleanup();
        return false;
    }
    layerXml = g_pXmlManager->GetXml(L"UI\\ComfyCakes\\Layers.xml");
    if (!layerXml)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::Init()", L"Failed to get the layer XML.");
        Cleanup();
        return false;
    }
    glazeXml = g_pXmlManager->GetXml(L"UI\\ComfyCakes\\GlazeLayers.xml");
    if (!glazeXml)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::Init()", L"Failed to get the glaze layer XML.");
        Cleanup();
        return false;
    }
    decorationXml = g_pXmlManager->GetXml(L"UI\\ComfyCakes\\DecorationCoordinates.xml");
    if (!decorationXml)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::Init()", L"Failed to get the decoration coordinates XML.");
        Cleanup();
        return false;
    }
    gameRoot = NodeBase::CreateFromType(ConUI::baseNodeType, gameRoot, true);
    if (!gameRoot)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::Init()", L"Failed to create a container for Comfy Cakes.");
        Cleanup();
        return false;
    }
    gameXml = const_cast<XmlNode*>(node);
    if (!InitGame(node, gameRoot))
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to init the Comfy Cakes game specific members.");
        Cleanup();
        return false;
    }
    generalDataLoaded = LoadGeneralData();
    if (!generalDataLoaded)
    {
        Log(0x400001u,
            L"ComfyCakesGame::Init() - Failed to load the Comfy Cakes settings, deleting bad file if it exists.");
        XmlStash::RemoveFile(L"ComfyCakesScoresAndSettings.xml", 0x1c);
        tipManager->showInitialIdleTip = true;
    }
    tweakVars->BindInt(L"BeginnerRightCakePoints", &difficultySettings[0]->rightCakePoints);
    tweakVars->BindInt(L"BeginnerWrongCakePoints", &difficultySettings[0]->wrongCakePoints);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent0", &difficultySettings[0]->movesMadeScorePercent[0]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent10", &difficultySettings[0]->movesMadeScorePercent[1]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent20", &difficultySettings[0]->movesMadeScorePercent[2]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent30", &difficultySettings[0]->movesMadeScorePercent[3]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent40", &difficultySettings[0]->movesMadeScorePercent[4]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent50", &difficultySettings[0]->movesMadeScorePercent[5]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent60", &difficultySettings[0]->movesMadeScorePercent[6]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent70", &difficultySettings[0]->movesMadeScorePercent[7]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent80", &difficultySettings[0]->movesMadeScorePercent[8]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent90", &difficultySettings[0]->movesMadeScorePercent[9]);
    tweakVars->BindInt(L"BeginnerMovesMadeScorePercent100", &difficultySettings[0]->movesMadeScorePercent[10]);
    tweakVars->BindInt(L"BeginnerCakesNeeded", &difficultySettings[0]->cakesNeeded);
    tweakVars->BindInt(L"BeginnerMissedCakesAllowed", &difficultySettings[0]->missedCakesAllowed);
    tweakVars->BindFloat(L"BeginnerBeltSlideTime", &difficultySettings[0]->beltSlideTime);
    tweakVars->BindUInt(L"BeginnerNumSlidesToAddCake", &difficultySettings[0]->numSlidesToAddCake);
    tweakVars->BindInt(L"BeginnerMinLayers", &difficultySettings[0]->minLayers);
    tweakVars->BindInt(L"BeginnerMaxLayers", &difficultySettings[0]->maxLayers);
    tweakVars->BindInt(L"BeginnerMinToppings", &difficultySettings[0]->minToppings);
    tweakVars->BindInt(L"BeginnerMaxToppings", &difficultySettings[0]->maxToppings);
    tweakVars->BindFloat(L"BeginnerNumTimeToAdvanceBelt", &difficultySettings[0]->numTimeToAdvanceBelt);
    tweakVars->BindFloat(L"BeginnerNumTimeToAddCake", &difficultySettings[0]->numTimeToAddCake);
    tweakVars->BindFloat(L"BeginnerNumAccelerationToAddCakeTime", &difficultySettings[0]->numAccelerationToAddCakeTime);
    tweakVars->BindFloat(L"BeginnerNumMinTimeToAddCake", &difficultySettings[0]->numMinTimeToAddCake);
    tweakVars->BindBool(L"BeginnerTimeAttackAllowed", &difficultySettings[0]->timeAttackAllowed);
    tweakVars->BindInt(L"IntermediateRightCakePoints", &difficultySettings[1]->rightCakePoints);
    tweakVars->BindInt(L"IntermediateWrongCakePoints", &difficultySettings[1]->wrongCakePoints);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent0", &difficultySettings[1]->movesMadeScorePercent[0]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent10", &difficultySettings[1]->movesMadeScorePercent[1]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent20", &difficultySettings[1]->movesMadeScorePercent[2]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent30", &difficultySettings[1]->movesMadeScorePercent[3]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent40", &difficultySettings[1]->movesMadeScorePercent[4]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent50", &difficultySettings[1]->movesMadeScorePercent[5]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent60", &difficultySettings[1]->movesMadeScorePercent[6]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent70", &difficultySettings[1]->movesMadeScorePercent[7]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent80", &difficultySettings[1]->movesMadeScorePercent[8]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent90", &difficultySettings[1]->movesMadeScorePercent[9]);
    tweakVars->BindInt(L"IntermediateMovesMadeScorePercent100", &difficultySettings[1]->movesMadeScorePercent[10]);
    tweakVars->BindInt(L"IntermediateCakesNeeded", &difficultySettings[1]->cakesNeeded);
    tweakVars->BindInt(L"IntermediateMissedCakesAllowed", &difficultySettings[1]->missedCakesAllowed);
    tweakVars->BindFloat(L"IntermediateBeltSlideTime", &difficultySettings[1]->beltSlideTime);
    tweakVars->BindUInt(L"IntermediateNumSlidesToAddCake", &difficultySettings[1]->numSlidesToAddCake);
    tweakVars->BindInt(L"IntermediateMinLayers", &difficultySettings[1]->minLayers);
    tweakVars->BindInt(L"IntermediateMaxLayers", &difficultySettings[1]->maxLayers);
    tweakVars->BindInt(L"IntermediateMinToppings", &difficultySettings[1]->minToppings);
    tweakVars->BindInt(L"IntermediateMaxToppings", &difficultySettings[1]->maxToppings);
    tweakVars->BindFloat(L"IntermediateNumTimeToAdvanceBelt", &difficultySettings[1]->numTimeToAdvanceBelt);
    tweakVars->BindFloat(L"IntermediateNumTimeToAddCake", &difficultySettings[1]->numTimeToAddCake);
    tweakVars->BindFloat(L"IntermediateNumAccelerationToAddCakeTime",
                         &difficultySettings[1]->numAccelerationToAddCakeTime);
    tweakVars->BindFloat(L"IntermediateNumMinTimeToAddCake", &difficultySettings[1]->numMinTimeToAddCake);
    tweakVars->BindBool(L"IntermediateTimeAttackAllowed", &difficultySettings[1]->timeAttackAllowed);
    tweakVars->BindInt(L"ExpertRightCakePoints", &difficultySettings[2]->rightCakePoints);
    tweakVars->BindInt(L"ExpertWrongCakePoints", &difficultySettings[2]->wrongCakePoints);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent0", &difficultySettings[2]->movesMadeScorePercent[0]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent10", &difficultySettings[2]->movesMadeScorePercent[1]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent20", &difficultySettings[2]->movesMadeScorePercent[2]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent30", &difficultySettings[2]->movesMadeScorePercent[3]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent40", &difficultySettings[2]->movesMadeScorePercent[4]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent50", &difficultySettings[2]->movesMadeScorePercent[5]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent60", &difficultySettings[2]->movesMadeScorePercent[6]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent70", &difficultySettings[2]->movesMadeScorePercent[7]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent80", &difficultySettings[2]->movesMadeScorePercent[8]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent90", &difficultySettings[2]->movesMadeScorePercent[9]);
    tweakVars->BindInt(L"ExpertMovesMadeScorePercent100", &difficultySettings[2]->movesMadeScorePercent[10]);
    tweakVars->BindInt(L"ExpertCakesNeeded", &difficultySettings[2]->cakesNeeded);
    tweakVars->BindInt(L"ExpertMissedCakesAllowed", &difficultySettings[2]->missedCakesAllowed);
    tweakVars->BindFloat(L"ExpertBeltSlideTime", &difficultySettings[2]->beltSlideTime);
    tweakVars->BindUInt(L"ExpertNumSlidesToAddCake", &difficultySettings[2]->numSlidesToAddCake);
    tweakVars->BindInt(L"ExpertMinLayers", &difficultySettings[2]->minLayers);
    tweakVars->BindInt(L"ExpertMaxLayers", &difficultySettings[2]->maxLayers);
    tweakVars->BindInt(L"ExpertMinToppings", &difficultySettings[2]->minToppings);
    tweakVars->BindInt(L"ExpertMaxToppings", &difficultySettings[2]->maxToppings);
    tweakVars->BindFloat(L"ExpertNumTimeToAdvanceBelt", &difficultySettings[2]->numTimeToAdvanceBelt);
    tweakVars->BindFloat(L"ExpertNumTimeToAddCake", &difficultySettings[2]->numTimeToAddCake);
    tweakVars->BindFloat(L"ExpertNumAccelerationToAddCakeTime", &difficultySettings[2]->numAccelerationToAddCakeTime);
    tweakVars->BindFloat(L"ExpertNumMinTimeToAddCake", &difficultySettings[2]->numMinTimeToAddCake);
    tweakVars->BindBool(L"ExpertTimeAttackAllowed", &difficultySettings[2]->timeAttackAllowed);
    if (!tweakVars->Load(L"ComfyCakesVars.xml"))
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to load the comfy cakes tweak vars.");
        Cleanup();
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01046741
bool ComfyCakesGame::LoadGame(const XmlNode* node)
{
    Log(0x400000u, L"ComfyCakesGame::LoadGame()");
    conveyor->ClearBelt();
    CakeScreen* screen = cakeScreen;
    screen->ClearScreen();
    const XmlNode* roundNode = node->XPathElementSearchSingle(L"/RoundData");
    if (!roundNode)
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Failed to get the round data node.");
        return false;
    }
    ComfyCakesRoundData* round = stats;
    if (!round->FromXml(roundNode))
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Couldn't validate and load the round data.");
        return false;
    }
    ShowTools(static_cast<unsigned int>(round->difficulty));
    ShowTimer(round->difficulty != 0);
    const XmlNode* cakeNode = node->XPathElementSearchSingle(L"/Cake");
    if (!cakeNode)
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Failed to load the correct cake xml.");
        return false;
    }
    if (!screen->SetCakeFromXml(cakeNode))
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Couldn't rebuild the correct cake from the buffer.");
        return false;
    }
    const XmlNode* beltNode = node->XPathElementSearchSingle(L"/ConveyorBelt");
    if (!beltNode)
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Failed to load the conveyor belt xml.");
        return false;
    }
    if (!conveyor->FromXml(beltNode))
    {
        Log(0x400001u, L"ComfyCakesGame::LoadGame() - Couldn't rebuild the Conveyor belt.");
        return false;
    }
    if (!conveyor->GetNumCakes())
    {
        if (!round->difficulty || round->singleCake == true)
            conveyor->AddCake();
    }
    for (unsigned int i = 0; i < 8; ++i)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(historySlots.data[i]);
        if (i >= static_cast<unsigned int>(round->correctCakes))
            sprite->SetCurrentFrame(0);
        else
            sprite->SetCurrentFrame(2u);
    }
    slideTime = 10.0f;
    nextHistorySlot = stats->correctCakes;
    finishedCountDirty = true;
    missedCountDirty = true;
    roundTimerDirty = true;
    UpdateUI();
    tipManager->OnExistingGameLoaded();
    return true;
}
// FUNCTION: PURBLEPLACE 0x010468bd
void ComfyCakesGame::DeleteJudgedCake(Cake* cake)
{
    if (judgedCakes.FindRemove(cake))
        delete cake;
}

// FUNCTION: PURBLEPLACE 0x010468e8
bool ComfyCakesGame::InitGameUI(const XmlNode* node, NodeBase* parent)
{
    Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
    if (uiInitialized == true)
        return true;
    const XmlNode* element = node->XPathElementSearchSingle(L"/Background");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the background node.");
        Cleanup();
        return false;
    }
    if (background)
    {
        background->DeleteSelf();
        background = 0;
    }
    background = static_cast<NodeBase*>(PurblePlaceUILoader::LoadBackground(element, parent));
    if (!background)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the background.");
        Cleanup();
        return false;
    }

    element = node->XPathElementSearchSingle(L"/RightBelt");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the Right belt node.");
        Cleanup();
        return false;
    }
    if (rightBelt)
    {
        rightBelt->DeleteSelf();
        rightBelt = 0;
    }
    rightBelt = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!rightBelt)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the Right belt.");
        Cleanup();
        return false;
    }
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/RightBeltAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the Right belt anim name.");
        Cleanup();
        return false;
    }
    unsigned int animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    rightBeltAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the Right belt animation.");
        Cleanup();
        return false;
    }
    unsigned int animation = rightBelt->AddAnimation(animState, false);
    rightBeltAnimation = static_cast<int>(animation);
    rightBelt->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/ConveyorPlatform");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the conveyor platform node.");
        Cleanup();
        return false;
    }
    if (conveyorPlatform)
    {
        conveyorPlatform->DeleteSelf();
        conveyorPlatform = 0;
    }
    conveyorPlatform = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!conveyorPlatform)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load up the conveyor platform sprite.");
        Cleanup();
        return false;
    }
    conveyorPlatform->AddListener(this);
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/ConveyorPlatformAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the conveyor platform anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    conveyorPlatformAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the conveyor platform animation.");
        Cleanup();
        return false;
    }
    animation = conveyorPlatform->AddAnimation(animState, false);
    conveyorPlatformAnimation = static_cast<int>(animation);
    conveyorPlatform->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/ConveyorBelt");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the belt node.");
        Cleanup();
        return false;
    }
    if (conveyor)
    {
        delete conveyor;
        conveyor = 0;
    }
    conveyor = ComfyCakesUILoader::LoadConveyorBelt(element, parent);
    if (!conveyor)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the belt.");
        Cleanup();
        return false;
    }

    element = node->XPathElementSearchSingle(L"/CakeScreen");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the cake screen node.");
        Cleanup();
        return false;
    }
    if (cakeScreen)
    {
        delete cakeScreen;
        cakeScreen = 0;
    }
    cakeScreen = ComfyCakesUILoader::LoadCakeScreen(element, parent);
    if (!cakeScreen)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to create the cake screen object.");
        Cleanup();
        return false;
    }

    element = node->XPathElementSearchSingle(L"/SlideLeftButton");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the slide Left button node.");
        Cleanup();
        return false;
    }
    if (leftButton)
    {
        leftButton->DeleteSelf();
        leftButton = 0;
    }
    leftButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(element, parent));
    if (!leftButton)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the Left slide button.");
        Cleanup();
        return false;
    }
    leftButton->AddListener(this);

    element = node->XPathElementSearchSingle(L"/SlideLeftHighlightSprite");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the highlight sprite xml.");
        Cleanup();
        return false;
    }
    slideLeftNode = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!slideLeftNode)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the highlight sprite.");
        Cleanup();
        return false;
    }
    slideLeftNode->AddListener(this);
    (static_cast<NodeSprite*>(slideLeftNode))->SetAlpha(0);
    slideLeftNode->hitTestEnabled = false;
    slideLeftNode->SetAccessible(false, 0x28u);
    element = node->XPathElementSearchSingle(L"/SlideLeftHighlightAnim");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to load the slide Left highlight sprite xml.");
        Cleanup();
        return false;
    }
    if (!element->GetNodeValue(g_ccBuffer, 0x80u))
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to get the highlight animation node value.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    if (!animState)
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to create the animation.");
        Cleanup();
        return false;
    }
    animation = slideLeftNode->AddAnimation(animState, false);
    slideLeftAnimation = static_cast<int>(animation);
    slideLeftNode->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/SlideRightButton");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the slide Right button.");
        Cleanup();
        return false;
    }
    if (rightButton)
    {
        rightButton->DeleteSelf();
        rightButton = 0;
    }
    rightButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(element, parent));
    if (!rightButton)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the slide Right button.");
        Cleanup();
        return false;
    }
    rightButton->AddListener(this);

    element = node->XPathElementSearchSingle(L"/SlideRightHighlightSprite");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the highlight sprite xml.");
        Cleanup();
        return false;
    }
    slideRightNode = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!slideRightNode)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the highlight sprite.");
        Cleanup();
        return false;
    }
    slideRightNode->AddListener(this);
    (static_cast<NodeSprite*>(slideRightNode))->SetAlpha(0);
    slideRightNode->hitTestEnabled = false;
    slideRightNode->SetAccessible(false, 0x28u);
    element = node->XPathElementSearchSingle(L"/SlideRightHighlightAnim");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to load the slide Right highlight sprite xml.");
        Cleanup();
        return false;
    }
    if (!element->GetNodeValue(g_ccBuffer, 0x80u))
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to get the highlight animation node value.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    if (!animState)
    {
        Log(0x400001u, L"ComfyCakesGame::Init() - Failed to create the animation.");
        Cleanup();
        return false;
    }
    animation = slideRightNode->AddAnimation(animState, false);
    slideRightAnimation = static_cast<int>(animation);
    slideRightNode->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/RedLight");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the red light node.");
        Cleanup();
        return false;
    }
    if (redLight)
    {
        redLight->DeleteSelf();
        redLight = 0;
    }
    redLight = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!redLight)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the red light sprite.");
        Cleanup();
        return false;
    }
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/RedLightAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the red light anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    timerAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the red light animation.");
        Cleanup();
        return false;
    }
    animation = redLight->AddAnimation(animState, false);
    timerAnimation = static_cast<int>(animation);
    redLight->StopAnimation(animation);
    redLight->AddListener(this);

    element = node->XPathElementSearchSingle(L"/CakeBox");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the cake box node.");
        Cleanup();
        return false;
    }
    cakeBoxX = element->GetXmlInt(L"/X", -1);
    cakeBoxY = element->GetXmlInt(L"/Y", -1);
    if (cakeBox)
    {
        cakeBox->DeleteSelf();
        cakeBox = 0;
    }
    cakeBox = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!cakeBox)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load up the cake box sprite.");
        Cleanup();
        return false;
    }
    cakeBox->SetVisible(false);
    cakeBox->AddListener(this);
    (static_cast<NodeSprite*>(cakeBox))->SetClipping(true);
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/CakeBoxAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the cake box anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    cakeBoxAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the cake box animation.");
        Cleanup();
        return false;
    }
    animation = cakeBox->AddAnimation(animState, false);
    cakeBoxAnimation = static_cast<int>(animation);
    cakeBox->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/TrashCan");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the trash can node.");
        Cleanup();
        return false;
    }
    if (trashCan)
    {
        trashCan->DeleteSelf();
        trashCan = 0;
    }
    trashCan = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!trashCan)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the trash can.");
        Cleanup();
        return false;
    }
    trashCan->AddListener(this);
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/TrashCanAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the trash can anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    trashCanAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the trash can animation.");
        Cleanup();
        return false;
    }
    animation = trashCan->AddAnimation(animState, false);
    trashCanAnimation = static_cast<int>(animation);
    trashCan->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/ReturnToMainMenu");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to find the return to main menu button node.");
        Cleanup();
        return false;
    }
    if (focusDefault)
    {
        focusDefault->DeleteSelf();
        focusDefault = 0;
    }
    focusDefault = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(element, parent));
    if (!trashCan)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the return to main menu button.");
        Cleanup();
        return false;
    }
    focusDefault->AddListener(this);
    focusDefault->handlesDirectionalFocus = true;
    focusDefault->tabStop = true;

    element = node->XPathElementSearchSingle(L"/Tools");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the tools node.");
        Cleanup();
        return false;
    }
    unsigned int toolNodeCount = 0;
    const XmlNode** toolNodes = element->XPathElementSearch(L"/Tool", &toolNodeCount);
    if (!toolNodes)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Did not find the array of tool nodes.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < toolNodeCount; ++i)
    {
        Tool* tool = ComfyCakesUILoader::LoadTool(toolNodes[i], parent);
        if (!tool)
        {
            Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to load up a tool.");
            delete[] toolNodes;
            Cleanup();
            return false;
        }
        tool->SetBeltPosition(ConveyorBelt::TOOL_START_SLOT + static_cast<int>(tools.count));
        tools.Add(tool);
    }
    delete[] toolNodes;

    timerNode1 = NodeBase::Create(L"UI\\ComfyCakes\\TimerBackSprite.xml", gameRoot);
    timerNode1->SetMaterial(1u);
    timerNode1->SetPosition(-10, timerNode1->y);
    timerNode1->SetPosition(timerNode1->x, 325);
    timerNode2 = NodeBase::Create(L"UI\\ComfyCakes\\TimerBarSprite.xml", gameRoot);
    timerNode2->SetMaterial(1u);
    timerNode2->SetPosition(12, timerNode2->y);
    timerNode2->SetPosition(timerNode2->x, 346);

    element = node->XPathElementSearchSingle(L"/ShippingSignBackground");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to load the shipping sign backgroundnode.");
        Cleanup();
        return false;
    }
    if (shippingSignBackground)
    {
        shippingSignBackground->DeleteSelf();
        shippingSignBackground = 0;
    }
    shippingSignBackground = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!shippingSignBackground)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to load the shipping sign background sprite.");
        Cleanup();
        return false;
    }
    element = node->XPathElementSearchSingle(L"/ShippingSign");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the shipping sign node.");
        Cleanup();
        return false;
    }
    if (shippingSign)
    {
        shippingSign->DeleteSelf();
        shippingSign = 0;
    }
    shippingSign = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!shippingSign)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the shipping sign sprite.");
        Cleanup();
        return false;
    }
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/ShippingSignDeliveryAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the shipping sign delivery anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    shippingSignDeliveryAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to get the shipping sign delivery animation.");
        Cleanup();
        return false;
    }
    animation = shippingSign->AddAnimation(animState, false);
    shippingSignDeliveryAnimation = static_cast<int>(animation);
    shippingSign->StopAnimation(animation);
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/ShippingSignNoDeliveryAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the shipping sign delivery anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    shippingSignNoDeliveryAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
            L"Failed to get the shipping sign delivery animation.");
        Cleanup();
        return false;
    }
    animation = shippingSign->AddAnimation(animState, false);
    shippingSignNoDeliveryAnimation = static_cast<int>(animation);
    shippingSign->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/ScreenSlot");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the screen slot node.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < historySlots.count; ++i)
    {
        if (historySlots.data[i])
        {
            historySlots.data[i]->DeleteSelf();
            historySlots.data[i] = 0;
        }
    }
    historySlots.count = 0;
    int offsetX = 0;
    int offsetY = 0;
    for (unsigned int i = 0; i < 8; ++i)
    {
        NodeSprite* slot = PurblePlaceUILoader::LoadGraphic(element, parent, 0);
        unsigned int index = historySlots.Add(static_cast<NodeBase*>(slot));
        if (!historySlots.data[index])
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to load the screen slot template sprite.");
            Cleanup();
            return false;
        }
        historySlots.data[index]->SetPosition(offsetX + historySlots.data[index]->x, historySlots.data[index]->y);
        historySlots.data[index]->SetPosition(historySlots.data[index]->x, offsetY + historySlots.data[index]->y);
        (static_cast<NodeSprite*>(historySlots.data[index]))->SetAlpha(0);
        if (i == 3)
        {
            offsetX = 0;
            offsetY = 30;
        }
        else
        {
            offsetX += 20;
        }
    }
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/ScreenSlotAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the screen slot anim name.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to get the screen slot animation.");
        Cleanup();
        return false;
    }
    slotAnimations.count = 0;
    for (unsigned int i = 0; i < historySlots.count; ++i)
    {
        animation = historySlots.data[i]->AddAnimation(animState, false);
        slotAnimations.Add(animation);
        historySlots.data[i]->StopAnimation(animation);
        historySlots.data[i]->AddListener(this);
    }

    element = node->XPathElementSearchSingle(L"/DroppingBox");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the dropping box node.");
        Cleanup();
        return false;
    }
    droppingBox = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(element, parent, 0));
    if (!droppingBox)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to create the dropping box sprite.");
        Cleanup();
        return false;
    }
    droppingBox->SetVisible(false);
    droppingBox->AddListener(this);
    if (!node->GetXmlString(g_ccBuffer, 0x80u, L"/DroppingBoxAnim"))
    {
        Log(0x400001u, L"ComfyCakesGame::InitGameUI() - Failed to find the dropping box animation.");
        Cleanup();
        return false;
    }
    animState = ResourceAnimation::Create(g_ccBuffer, 0x80u);
    droppingBoxAnimation = static_cast<int>(animState);
    if (!animState)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to create the dropping box animation.");
        Cleanup();
        return false;
    }
    animation = droppingBox->AddAnimation(animState, false);
    droppingBoxAnimation = static_cast<int>(animation);
    droppingBox->StopAnimation(animation);

    element = node->XPathElementSearchSingle(L"/PurbleChef");
    if (!element)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to find the purble chef filename.");
        Cleanup();
        return false;
    }
    chef = ComfyCakesUILoader::LoadPurbleChef(element, parent);
    if (!chef)
    {
        Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()", L"Failed to load the purble chef.");
        Cleanup();
        return false;
    }

    if (Engine_IsMediaCenter())
    {
        element = node->XPathElementSearchSingle(L"/NewGameLabel");
        if (!element)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to find the return to new game Label node.");
            Cleanup();
            return false;
        }
        if (extraNode1)
        {
            extraNode1->DeleteSelf();
            extraNode1 = 0;
        }
        extraNode1 = static_cast<NodeBase*>(PurblePlaceUILoader::LoadLabel(element, parent));
        if (!extraNode1)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to load the return to new game Label.");
            Cleanup();
            return false;
        }
        element = node->XPathElementSearchSingle(L"/ExitGameLabel");
        if (!element)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to find the return to Exit game Label node.");
            Cleanup();
            return false;
        }
        if (extraNode2)
        {
            extraNode2->DeleteSelf();
            extraNode2 = 0;
        }
        extraNode2 = static_cast<NodeBase*>(PurblePlaceUILoader::LoadLabel(element, parent));
        if (!extraNode2)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to load the return to Exit game Label.");
            Cleanup();
            return false;
        }
        element = node->XPathElementSearchSingle(L"/NewGameButton");
        if (!element)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to find the return to new game button node.");
            Cleanup();
            return false;
        }
        if (focusNode1)
        {
            focusNode1->DeleteSelf();
            focusNode1 = 0;
        }
        focusNode1 = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(element, parent));
        if (!focusNode1)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to load the return to new game button.");
            Cleanup();
            return false;
        }
        const XmlNode* exitButtonNode = node->XPathElementSearchSingle(L"/ExitGameButton");
        if (focusNode2)
        {
            focusNode2->DeleteSelf();
            focusNode2 = 0;
        }
        focusNode2 = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(exitButtonNode, parent));
        if (!focusNode1)
        {
            Log(0x400001u, L"%s - %s", L"ComfyCakesGame::InitGameUI()",
                L"Failed to load the return to exit game button.");
            Cleanup();
            return false;
        }
        if (IsRTL())
        {
            focusNode1->SetPosition(549, focusNode1->y);
            extraNode1->SetPosition(549, extraNode1->y);
            focusNode2->SetPosition(0, focusNode2->y);
            extraNode2->SetPosition(0, extraNode2->y);
        }
        focusNode1->handlesDirectionalFocus = true;
        focusNode2->handlesDirectionalFocus = true;
        focusNode1->tabStop = true;
        focusNode2->tabStop = true;
        focusNode1->AddListener(this);
        focusNode2->AddListener(this);
    }
    tipManager->MoveToFront();
    g_pUserInterface->SetInitialTabOverride(this);
    uiInitialized = true;
    return true;
}

// FUNCTION: PURBLEPLACE 0x010477c3
void ComfyCakesGame::InitButtonMap()
{
    for (int i = 0; i < 7; ++i)
        focusGroups[i].RemoveAll();
    unsigned int column = 0;
    for (unsigned int i = 0; i < tools.count && column < 7; ++i)
    {
        if (i == 2 && !stats->difficulty)
            continue;

        const Array<ButtonTool*>& buttons = tools.data[i]->buttons;
        if (i == 4)
        {

            for (unsigned int first = 0; first < 4 && column < 7; first += 2)
            {
                Array<NodeBase*>& group = focusGroups[column++];
                group.Add(0);
                for (unsigned int j = first; j < first + 2 && j < buttons.count; ++j)
                    group.Add(buttons.data[j]->button);
            }
        }
        else
        {
            Array<NodeBase*>& group = focusGroups[column++];
            if (i == 5)
                group.Add(0);
            for (unsigned int j = 0; j < buttons.count; ++j)
                group.Add(buttons.data[j]->button);
        }
    }
    leftButton->handlesDirectionalFocus = rightButton->handlesDirectionalFocus = true;
    leftButton->tabStop = rightButton->tabStop = true;
}

// FUNCTION: PURBLEPLACE 0x0104791e
void ComfyCakesGame::OnButtonClick(Event_ButtonClick* event)
{
    Log(0x400000u, L"ComfyCakesGame::OnButtonClick()::pEvent == %p", event);
    if (!event)
        return;

    if (event->button == leftButton)
        SlideLeft();
    else if (event->button == rightButton)
        SlideRight();
    else if (event->button == focusDefault)
        ReturnToMainMenu();
    else if (event->sender == focusNode1)
        SendMessageW(g_hWnd, WM_COMMAND, 40002, 0);
    else if (event->sender == focusNode2)
        SendMessageW(g_hWnd, WM_COMMAND, 40010, 0);
}

static void DeleteCakeNode(NodeBase*& node)
{
    if (node)
        node->DeleteSelf();
    node = 0;
}

static void ClearJudgedCakes(Array<Cake*>& cakes)
{
    for (unsigned int i = 0; i < cakes.count; ++i)
    {
        delete cakes.data[i];
        cakes.data[i] = 0;
    }
    cakes.count = 0;
}

// FUNCTION: PURBLEPLACE 0x010479b1
void ComfyCakesGame::CleanupGame()
{
    if (g_pUserInterface)
        g_pUserInterface->SetInitialTabOverride(0);
    uiInitialized = false;
    DeleteCakeNode(timerNode2);
    DeleteCakeNode(timerNode1);
    DeleteCakeNode(focusNode1);
    DeleteCakeNode(focusNode2);
    DeleteCakeNode(extraNode1);
    DeleteCakeNode(extraNode2);

    delete chef;
    chef = 0;
    for (unsigned int i = 0; i < tools.count; ++i)
    {
        delete tools.data[i];
        tools.data[i] = 0;
    }
    tools.count = 0;
    tools.FreeExtra();
    ClearJudgedCakes(judgedCakes);
    judgedCakes.FreeExtra();

    DeleteCakeNode(rightButton);
    DeleteCakeNode(leftButton);
    delete conveyor;
    conveyor = 0;
    delete cakeScreen;
    cakeScreen = 0;
    DeleteCakeNode(shippingSignBackground);
    DeleteCakeNode(background);
    DeleteCakeNode(trashCan);
    DeleteCakeNode(cakeBox);
    DeleteCakeNode(slideLeftNode);
    DeleteCakeNode(slideRightNode);
    DeleteCakeNode(focusDefault);
    DeleteCakeNode(shippingSign);
    DeleteCakeNode(redLight);
    DeleteCakeNode(rightBelt);
    DeleteCakeNode(conveyorPlatform);
    DeleteCakeNode(droppingBox);

    for (unsigned int i = 0; i < historySlots.count; ++i)
        DeleteCakeNode(historySlots.data[i]);
    historySlots.count = 0;
    historySlots.FreeExtra();
    slotAnimations.count = 0;
    slotAnimations.FreeExtra();
}

// FUNCTION: PURBLEPLACE 0x01047c72
void ComfyCakesGame::GenerateCorrectCake()
{
    Log(0x400000u, L"ComfyCakesGame::GenerateCorrectCake()");
    Cake* previous = 0;
    Cake* generated;
    while (true)
    {
        if (previous)
            delete previous;
        generated = new Cake();
        previous = generated;
        generated->Init(gameRoot);
        generated->SetWaxPaperVisibility(false);
        ComfyCakesDifficultySettings* settings = difficultySettings[stats->difficulty];
        int minLayers = settings->minLayers;
        int maxLayers = settings->maxLayers;
        int minFilling = settings->minToppings;
        int maxFilling = settings->maxToppings;
        int layerCount = minLayers + rand() % (maxLayers - minLayers + 1);
        int extraCount = minFilling + rand() % (maxFilling - minFilling + 1);
        int baseLayer = rand() % 3 + 3;
        for (int i = 0; i < layerCount; ++i)
        {
            generated->AddLayer(1, static_cast<unsigned int>(baseLayer));
            int shape = rand() % 3;
            generated->AddLayer(0, static_cast<unsigned int>(shape));
            if (layerCount - i > 1)
            {
                int extraShape = rand() % 3 + 10;
                generated->AddLayer(3, static_cast<unsigned int>(extraShape));
            }
        }
        unsigned int layerArrayCount = generated->layerArray.count;
        Layer* topFilling = 0;
        for (int i = static_cast<int>(layerArrayCount) - 1; i >= 0; --i)
        {
            Layer* layer = generated->GetLayer(static_cast<unsigned int>(i));
            if (!layer->station)
            {
                topFilling = layer;
                break;
            }
        }
        bool usedGlaze = false;
        Array<unsigned int> fillingChoices;
        fillingChoices.growth = 16;
        fillingChoices.count = 0;
        if (topFilling && topFilling->shape == 5)
        {
            fillingChoices.Add(6);
            fillingChoices.Add(8);
        }
        else
        {
            fillingChoices.Add(8);
            fillingChoices.Add(6);
            fillingChoices.Add(9);
            fillingChoices.Add(7);
        }
        if (stats->difficulty < 2)
        {
            int glaze = rand() % 3 + 15;
            generated->AddLayer(5, static_cast<unsigned int>(glaze));
            unsigned int pick = rand() % fillingChoices.count;
            generated->AddLayer(2, fillingChoices.data[pick]);
            fillingChoices.Remove(pick);
        }
        else
        {
            if (extraCount)
            {
                if (static_cast<unsigned int>(rand() % 100) >= 50)
                {
                    unsigned int pick = rand() % fillingChoices.count;
                    generated->AddLayer(2, fillingChoices.data[pick]);
                    fillingChoices.Remove(pick);
                }
                else
                {
                    int glaze = rand() % 3 + 15;
                    generated->AddLayer(5, static_cast<unsigned int>(glaze));
                    usedGlaze = true;
                }
            }
            for (int j = 1; j < extraCount; ++j)
            {
                if (j != extraCount - 1 || (static_cast<unsigned int>(rand() % 100) < 50 && fillingChoices.count))
                {
                    unsigned int pick = rand() % fillingChoices.count;
                    generated->AddLayer(2, fillingChoices.data[pick]);
                    fillingChoices.Remove(pick);
                }
                else if (usedGlaze)
                {
                    int decoration = rand() % 2;
                    generated->AddLayer(4, static_cast<unsigned int>(decoration + 13));
                }
                else
                {
                    generated->AddLayer(4, 14);
                }
            }
        }
        CakeScreen* screen = cakeScreen;
        if (generated->Compare(screen->GetCake()))
            break;
    }
    CakeScreen* screen = cakeScreen;
    screen->SetCake(generated, true);
}
// FUNCTION: PURBLEPLACE 0x01047f88
void ComfyCakesGame::NewGame(bool loadingSavedGame)
{
    resumedDefaultSave = false;
    Log(0x400000u, L"ComfyCakesGame::NewGame()");
    ResetSoundAndAnimation();
    for (unsigned int i = 0; i < tools.count; ++i)
        tools.data[i]->ResetTool();
    ClearJudgedCakes(judgedCakes);
    conveyor->ClearBelt();
    slideTime = 0.0f;
    locked = deliveryInProgress = false;
    missedCountDirty = finishedCountDirty = true;
    stats->ResetToDefault();
    stats->difficulty = generalData->difficulty;
    stats->singleCake = generalData->singleCake;
    GenerateCorrectCake();
    ShowTools(stats->difficulty);
    ShowTimer(stats->difficulty != 0);
    nextHistorySlot = 0;
    conveyor->AddInitialCake();
    if (!loadingSavedGame)
        tipManager->OnNewGameCreated();
    ReloadVars();
    InitButtonMap();
    if (!loadingSavedGame)
    {
        finishedCountDirty = missedCountDirty = roundTimerDirty = true;
        UpdateUI();
    }
}

// FUNCTION: PURBLEPLACE 0x010480bf
void ComfyCakesGame::OnEndAnimateToTrash(Cake* cake)
{
    DeleteJudgedCake(cake);
}

// FUNCTION: PURBLEPLACE 0x010480ca
void ComfyCakesGame::OnAnimationComplete(Event_AnimationComplete* event)
{
    const unsigned int id = event->animationId;
    if (id == conveyorPlatformAnimation)
    {
        static_cast<NodeSprite*>(conveyorPlatform)->SetCurrentFrame(0);
        deliveryInProgress = false;
    }
    else if (id == trashCanAnimation && event->sender->animationContext)
    {
        DeleteJudgedCake(static_cast<Cake*>(event->sender->animationContext));
    }
    else if (id == droppingBoxAnimation)
    {
        droppingBox->SetVisible(false);
        static_cast<NodeSprite*>(droppingBox)->SetCurrentFrame(0);
        cakeBox->SetVisible(true);
        cakeBox->ResumeAnimation(cakeBoxAnimation);
        Cake* cake = static_cast<Cake*>(event->sender->animationContext);
        if (cake)
        {
            cake->SetVisible(false);
            cake->SetWaxPaperVisibility(false);
        }
        cakeBox->animationContext = cake;
        rightBelt->ResumeAnimation(rightBeltAnimation);
        deliveryInProgress = false;
    }
    else if (id == cakeBoxAnimation && event->sender->animationContext)
    {
        cakeBox->SetVisible(false);
        cakeBox->SetPosition(cakeBoxX, cakeBoxY);
        DeleteJudgedCake(static_cast<Cake*>(event->sender->animationContext));
    }
    else
    {
        for (unsigned int i = 0; i < slotAnimations.count; ++i)
        {
            if (id == slotAnimations.data[i])
            {
                NodeSprite* slot = static_cast<NodeSprite*>(historySlots.data[i]);
                slot->SetCurrentFrame(0);
                slot->SetAlpha(255);
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01048251
bool ComfyCakesGame::Show()
{
    resumedDefaultSave = false;
    Log(0x400000u, L"ComfyCakesGame::Show()");
    if (!inputRegistered)
    {
        g_pUserInterface->AddGlobalKeyHandler(this);
        g_pUserInterface->AddGlobalMouseHandler(this);
        inputRegistered = true;
    }
    tipManager->tipManager->AttachGlobalListeners();
    TipManager* tips = tipManager->tipManager;
    tips->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    g_pRenderManager->Render(true);
    backgroundColor = gameXml->GetXmlHex(L"/BackgroundColor", backgroundColor);
    g_pRenderManager->SetBack(0);
    g_pRenderManager->SetBackground(true, 0);
    if (!InitGameUI(gameXml, gameRoot))
    {
        Log(0x400001u, L"ComfyCakesGame::Show() - Failed to load the game UI.");
        return false;
    }
    gameRoot->SetVisible(true);
    generalDataLoaded = true;
    bool fromCommandLine = false;
    unsigned long csidl = 0;
    wchar_t path[260];
    if (!g_AlreadyUsedCommandLine && GetCommandLineFilename(path, 0x104))
    {
        fromCommandLine = true;
        if (!wcschr(path, L'\\') && !wcschr(path, L'/') && !wcschr(path, L':'))
            csidl = 0x28;
        g_AlreadyUsedCommandLine = true;
    }
    else
    {
        wcscpy_s(path, 0x104, CC_SAVE_FILENAME);
        csidl = 0x28;
    }
    if (XmlStash::FileExists(path, csidl))
    {
        XmlNode* file = XmlStash::LoadXMLFile(path, csidl);
        if (file)
        {
            bool shouldLoad;
            if (g_pPurblePlaceManager->settings->autoLoad || fromCommandLine)
            {
                shouldLoad = g_pPurblePlaceManager->previousState != 2;
            }
            else if (g_pPurblePlaceManager->previousState != 2)
            {
                fromCommandLine = false;
                shouldLoad = SharedDialogs::LoadGame::Show(g_hWnd, Engine_IsMediaCenter(), &fromCommandLine);
                if (fromCommandLine)
                    g_pPurblePlaceManager->settings->autoLoad = true;
            }
            else
            {
                shouldLoad = false;
            }
            if (shouldLoad)
            {
                state = 1;
                NewGame(true);
                if (LoadGame(file))
                {
                    resumedDefaultSave = csidl == 0x28 && !wcscmp(path, CC_SAVE_FILENAME);
                    delete file;
                    return true;
                }
                Log(0x400001u, L"ComfyCakesGame::Show() - Failed to load saved game.");
                SharedDialogs::CorruptSaveDialog::Show();
                DeleteSavedGameState();
            }
            delete file;
        }
        else
        {
            Log(0x400001u, L"ComfyCakesGame::LoadGame() - Failed to load the save data.");
            SharedDialogs::CorruptSaveDialog::Show();
        }
    }
    GameAudio::Pin(0);
    GameAudio::Pin(1);
    GameAudio::Pin(3);
    GameAudio::Pin(4);
    GameAudio::Pin(5);
    GameAudio::Pin(0x10);
    GameAudio::Pin(0x12);
    GameAudio::Pin(0x18);
    SetState(1);
    EatUserInputMessages(true, true);
    NodeBase* focus = tools.data[0]->buttons.data[0]->button;
    g_pUserInterface->SetFocus(focus);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01048551
void ComfyCakesGame::HandleEvent(Event* event)
{
    if (!event)
        return;
    switch (event->type)
    {
    case Event::ButtonClick:
        OnButtonClick(static_cast<Event_ButtonClick*>(event));
        return;
    case Event::AnimationComplete:
        OnAnimationComplete(static_cast<Event_AnimationComplete*>(event));
        return;
    case Event::AnimationInt:
        OnAnimationInt(static_cast<Event_AnimationInt*>(event));
        return;
    case Event::AnimationFrame:
        OnAnimationFrame(static_cast<Event_AnimationFrame*>(event));
        return;
    case Event::FocusGetNodeAtDir:
        OnFocusGetNodeAtDir(event);
        return;
    case Event::FocusGetNextTabNode:
        OnFocusGetNextTabNode(event);
        return;
    case Event::KeyDown:
        switch (static_cast<Event_Key*>(event)->key)
        {
        case 0x1b:
        case 0x20:
            SkipChefAnimation();
            break;
        case 0x21:
            SlideLeft();
            break;
        case 0x22:
            SlideRight();
            break;
        case 0xa6:
            ReturnToMainMenu();
            break;
        }
        break;
    case Event::MouseDown:
        SkipChefAnimation();
        if (static_cast<Event_Mouse*>(event)->button == 1 && Engine_IsMediaCenter())
        {
            Engine_ShowContextMenu(true, 0, 0);
            static_cast<Event_Mouse*>(event)->handled = true;
            return;
        }
        {
            NodeBase* source = event->sender;
            NodeBase* slideNode;
            unsigned int slideAnim;
            if (source == leftButton)
            {
                slideNode = slideLeftNode;
                slideAnim = slideLeftAnimation;
            }
            else if (source == rightButton)
            {
                slideNode = slideRightNode;
                slideAnim = slideRightAnimation;
            }
            else
            {
                return;
            }
            slideNode->StopAnimation(slideAnim);
            (static_cast<NodeSprite*>(slideNode))->SetAlpha(0);
        }
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x01048699
void ComfyCakesGame::OnEnterState(int state)
{
    Log(0x400000u, L"ComfyCakesGame::OnEnterState()::iNewState == %d", state);
    switch (state)
    {
    case 1:
        focusDefault->interactive = true;
        if (Engine_IsMediaCenter())
        {
            focusNode1->interactive = true;
            focusNode2->interactive = true;
        }
        NewGame(false);
        break;
    case 2:
    {
        const bool simpleGame = generalData->singleCake == true || generalData->difficulty == 0;
        if (firstWinMessagePending == true)
        {
            firstWinMessagePending = false;
            if (simpleGame == true)
                chef->Show(4, false, L"GameWinFirstA", false, -1);
            else
                chef->Show(4, false, L"GameWinFirstB", false, -1);
        }
        else
        {
            const int choice = rand() % 3;
            if (choice == 0)
                chef->Show(4, false, simpleGame ? L"GameWinNextA1" : L"GameWinNextB1", false, -1);
            else if (choice == 1)
                chef->Show(4, false, simpleGame ? L"GameWinNextA2" : L"GameWinNextB2", false, -1);
            else if (choice == 2)
                chef->Show(4, false, simpleGame ? L"GameWinNextA3" : L"GameWinNextB3", false, -1);
        }
        ComputeScore();
        UpdateStats(true, stats->incorrectCakes);
        SaveGeneralData();
        break;
    }
    case 3:
        GameAudio::PlaySoundProto(0x17, false, 0);
        RecordLoss();
        break;
    case 4:
        g_pPurblePlaceManager->SetState(0);
        break;
    }
}
// FUNCTION: PURBLEPLACE 0x010487f0
void ComfyCakesGame::OnCakeDone(Cake* cake)
{
    if (!cake)
    {
        Log(0x400001u, L"ComfyCakesGame::OnCakeDone() - NULL cake parameter.");
        return;
    }
    Log(0x400000u, L"ComfyCakesGame::OnCakeDone()");
    const bool correct = stats->lastCakeCorrect;
    const bool animate = g_pPurblePlaceManager->settings->GetPlayAnimations();
    deliveryInProgress = true;
    if (correct)
    {
        GameAudio::PlaySoundProto(0x0e, false, 0);
        finishedCountDirty = true;
        if (animate)
        {
            droppingBox->SetVisible(true);
            droppingBox->ResumeAnimation(droppingBoxAnimation);
            droppingBox->animationContext = cake;
            cake->StartFadeOutAnimation();
        }
        if (nextHistorySlot < historySlots.count)
        {
            NodeSprite* slot = static_cast<NodeSprite*>(historySlots.data[nextHistorySlot]);
            slot->SetCurrentFrame(2);
            slot->StopAnimation(slotAnimations.data[nextHistorySlot]);
            slot->SetAlpha(255);
            ++nextHistorySlot;
        }
    }
    else
    {
        redLight->ResumeAnimation(timerAnimation);
        GameAudio::PlaySoundProto(0x0f, false, 0);
        missedCountDirty = true;
        if (animate)
        {
            conveyorPlatform->ResumeAnimation(conveyorPlatformAnimation);
            conveyorPlatform->animationContext = cake;
            if (nextHistorySlot < historySlots.count)
            {
                NodeSprite* slot = static_cast<NodeSprite*>(historySlots.data[nextHistorySlot]);
                slot->SetCurrentFrame(1);
                slot->ResumeAnimation(slotAnimations.data[nextHistorySlot]);
            }
        }
    }
    judgedCakes.Add(cake);
    switch (CheckEndCondition(true))
    {
    case 1:
        if (correct && !stats->lastCakeCorrect)
            chef->Show(4, false, L"ContextualCakeWrong", false, -1);
        if (!stats->difficulty || stats->singleCake)
        {
            conveyor->SlideRight(true);
            if (!timeAttackMode || !difficultySettings[stats->difficulty]->timeAttackAllowed)
                stats->slideTimer = 0.0f;
            stats->slidesSinceLastCake = 0;
            conveyor->AddCake();
        }
        break;
    case 2:
        GameAudio::PlaySoundProto(0x16, false, 0);
        finishedCountDirty = true;
        UpdateUI();
        for (unsigned int i = 0; i < historySlots.count; ++i)
            static_cast<NodeSprite*>(historySlots.data[i])->SetAlpha(0);
        if (g_pPurblePlaceManager->settings->GetPlayAnimations() && shippingSign)
        {
            static_cast<NodeSprite*>(shippingSign)->SetAnimation(1, true, true);
            shippingSign->ResumeAnimation(shippingSignDeliveryAnimation);
        }
        SetState(2);
        break;
    case 3:
        missedCountDirty = true;
        UpdateUI();
        SetState(3);
        break;
    }
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
    {
        deliveryInProgress = false;
        DeleteJudgedCake(cake);
    }
}

// FUNCTION: PURBLEPLACE 0x01048ad9
void ComfyCakesGame::OnEndSlideRight(Cake* cake)
{
    ComfyCakesRoundData* stats = this->stats;
    locked = 0;
    if ((!stats->difficulty || stats->singleCake == true) && !stats->lastCakeEnteredFirstStation)
        conveyor->SlideRight(true);
    if (cake)
        OnCakeDone(cake);
}

// FUNCTION: PURBLEPLACE 0x01048b1f
void ComfyCakesGeneralData::ResetToDefault()
{
    version = 11;
    difficulty = 0;
    singleCake = false;
    for (int outer = 0; outer < 3; ++outer)
    {
        for (int inner = 0; inner < 5; ++inner)
        {
            highScores[outer * 5 + inner] = 0;
            scoreDates[outer * 5 + inner] = 0;
        }
        gamesPlayed[outer] = 0;
        gamesWon[outer] = 0;
        percentWon[outer] = 0;
        averageBadCakes[outer] = 0;
        totalMissedCakes[outer] = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01048c0d
ComfyCakesGeneralData::ComfyCakesGeneralData()
{
    ResetToDefault();
}

// FUNCTION: PURBLEPLACE 0x01048c21
bool ComfyCakesGeneralData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"GeneralData");
    if (!root)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, SettingsXml::versionKey, version))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to record the version number.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", static_cast<unsigned int>(difficulty)))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to record the difficulty.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"SingleCake", singleCake))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to record the single cake setting.");
        return false;
    }
    if (!AppendUIntArray2(root, L"HighScores", reinterpret_cast<unsigned int (*)[5]>(highScores), 3u, 5u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the high scores array.");
        return false;
    }
    if (!AppendUInt64Array2(root, L"ScoreDates", reinterpret_cast<unsigned __int64 (*)[5]>(scoreDates), 3u, 5u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the time array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesPlayed", gamesPlayed, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the games played array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesWon", gamesWon, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the games won array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"PercentWon", percentWon, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the percent won array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"AverageBadCakes", averageBadCakes, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the average bad cakes array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"TotalMissedCakes", totalMissedCakes, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::ToXml() - Failed to create the total missed cakes array.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01048e2f
bool ComfyCakesGeneralData::FromXml(const XmlNode* node)
{
    unsigned int loadedVersion = node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff);
    if (loadedVersion != 11)
    {
        Log(0x400001u,
            L"ComfyCakesGeneralData::FromString() - Tried to load settings from an invalid version. Required version: %u, Loaded version: %u",
            11u, loadedVersion);
        return false;
    }
    unsigned int difficulty = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (difficulty > 2)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Invalid difficulty level in save file.");
        return false;
    }
    bool singleCake = node->GetXmlBool(L"/SingleCake", false);
    const XmlNode* highScoresNode = node->XPathElementSearchSingle(L"/HighScores");
    if (!highScoresNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the high scores arrays.");
        return false;
    }
    unsigned int newScores[15];
    if (!FillUIntArray2(highScoresNode, reinterpret_cast<unsigned int (*)[5]>(newScores), 3u, 5u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the high scores array.");
        return false;
    }
    const XmlNode* datesNode = node->XPathElementSearchSingle(L"/ScoreDates");
    if (!datesNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the high score date arrays.");
        return false;
    }
    unsigned __int64 newDates[15];
    if (!FillUInt64Array2(datesNode, reinterpret_cast<unsigned __int64 (*)[5]>(newDates), 3u, 5u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the high score date array.");
        return false;
    }
    const XmlNode* playedNode = node->XPathElementSearchSingle(L"/GamesPlayed");
    if (!playedNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the games played array.");
        return false;
    }
    unsigned int played[3];
    if (!SerializableData::FillUIntArray(playedNode, played, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the games played array.");
        return false;
    }
    const XmlNode* wonNode = node->XPathElementSearchSingle(L"/GamesWon");
    if (!wonNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the games won array.");
        return false;
    }
    unsigned int won[3];
    if (!SerializableData::FillUIntArray(wonNode, won, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the games won array.");
        return false;
    }
    const XmlNode* percentNode = node->XPathElementSearchSingle(L"/PercentWon");
    if (!percentNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the percent won array.");
        return false;
    }
    unsigned int percent[3];
    if (!SerializableData::FillUIntArray(percentNode, percent, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the percent won array.");
        return false;
    }
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (won[i] > played[i])
        {
            Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Invalid number of games won in save file.");
            return false;
        }
        if (percent[i] > 100)
        {
            Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Invalid win percentage in save file.");
            return false;
        }
    }
    const XmlNode* averageNode = node->XPathElementSearchSingle(L"/AverageBadCakes");
    if (!averageNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the average bad cakes array.");
        return false;
    }
    unsigned int average[3];
    if (!SerializableData::FillUIntArray(averageNode, average, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the average bad cakes array.");
        return false;
    }
    const XmlNode* missedNode = node->XPathElementSearchSingle(L"/TotalMissedCakes");
    if (!missedNode)
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to find the total missed cakes array.");
        return false;
    }
    unsigned int missed[3];
    if (!SerializableData::FillUIntArray(missedNode, missed, 3u))
    {
        Log(0x400001u, L"ComfyCakesGeneralData::FromString() - Failed to parse the total missed cakes array.");
        return false;
    }
    this->difficulty = static_cast<int>(difficulty);
    this->singleCake = singleCake;
    version = 11;
    memcpy(highScores, newScores, sizeof(highScores));
    memcpy(scoreDates, newDates, sizeof(scoreDates));
    for (int i = 0; i < 3; ++i)
    {
        gamesPlayed[i] = played[i];
        gamesWon[i] = won[i];
        percentWon[i] = percent[i];
        averageBadCakes[i] = average[i];
        totalMissedCakes[i] = missed[i];
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x010490c0
void ComfyCakesRoundData::ResetToDefault()
{
    slideTimer = 0.0f;
    version = 13;
    elapsedSeconds = 0.0f;
    difficulty = 0;
    timeAttackBeltTimer = 0.0f;
    singleCake = false;
    timeAttackNewCakeTimer = 0.0f;
    correctCakes = 0;
    correctPoints = 0;
    incorrectCakes = 0;
    missedPoints = 0;
    movesMade = 0;
    moveBonus = 0;
    score = 0;
    slidesSinceLastCake = 0;
    lastCakeCorrect = false;
    lastCakeEnteredFirstStation = false;
    startPending = false;
    timeAttackNewCakeTimerLocked = true;
}

// FUNCTION: PURBLEPLACE 0x01049103
bool ComfyCakesRoundData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"RoundData");
    if (!root)
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, SettingsXml::versionKey, static_cast<unsigned int>(version)))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the version node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", static_cast<unsigned int>(difficulty)))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the difficulty node.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"SingleCake", singleCake))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the single cake node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"CorrectCakes", static_cast<unsigned int>(correctCakes)))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the correct cakes node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"MissedCakes", static_cast<unsigned int>(incorrectCakes)))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the missed cakes node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"MovesMade", static_cast<unsigned int>(movesMade)))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the moves made node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"NumSlides", slidesSinceLastCake))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the num slides node.");
        return false;
    }
    if (!SerializableData::AppendFloat(root, L"Timer", slideTimer))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the timer node.");
        return false;
    }
    if (!SerializableData::AppendFloat(root, L"RoundTimer", elapsedSeconds))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the round timer.");
        return false;
    }
    if (!SerializableData::AppendFloat(root, L"TimeAttackBeltTimer", timeAttackBeltTimer))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the TimeAttackBeltTimer timer.");
        return false;
    }
    if (!SerializableData::AppendFloat(root, L"TimeAttackNewCakeTimer", timeAttackNewCakeTimer))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the TimeAttackNewCakeTimer timer.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"TimeAttackNewCakeTimerLock", timeAttackNewCakeTimerLocked))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the TimeAttackNewCakeTimerLock flag.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"CakesMatch", lastCakeCorrect))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the cakes match node.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"LastCakeEnteredFirstStation", lastCakeEnteredFirstStation))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the last cake entered node.");
        return false;
    }
    if (!SerializableData::AppendBool(root, L"FirstMove", startPending))
    {
        Log(0x400001u, L"ComfyCakesRoundData::ToXml() - Failed to create the first move node.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010492f1
bool ComfyCakesRoundData::FromXml(const XmlNode* node)
{
    if (node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff) != 13)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - Tried to load save data from an invalid version.");
        return false;
    }
    unsigned int difficulty = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (difficulty > 2)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - Invalid difficulty level in save file.");
        return false;
    }
    bool singleCake = node->GetXmlBool(L"/SingleCake", false);
    unsigned int correctCakes = node->GetXmlUInt(L"/CorrectCakes", 0xffffffff);
    unsigned int missedCakes = node->GetXmlUInt(L"/MissedCakes", 0xffffffff);
    unsigned int movesMade = node->GetXmlUInt(L"/MovesMade", 0xffffffff);
    unsigned int numSlides = node->GetXmlUInt(L"/NumSlides", 0xffffffff);
    float timer = node->GetXmlFloat(L"/Timer", 0.0f);
    if (timer < 0.0f)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - Timer information in save file invalide.");
        return false;
    }
    float roundTimer = node->GetXmlFloat(L"/RoundTimer", 0.0f);
    if (roundTimer < 0.0f)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - Round timer info in save file invalide.");
        return false;
    }
    float beltTimer = node->GetXmlFloat(L"/TimeAttackBeltTimer", 0.0f);
    if (beltTimer < 0.0f)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - TimeAttackBeltTimer information in save file invalid.");
        return false;
    }
    float cakeTimer = node->GetXmlFloat(L"/TimeAttackNewCakeTimer", 0.0f);
    if (cakeTimer < 0.0f)
    {
        Log(0x400001u, L"ComfyCakesRoundData::FromString() - TimeAttackNewCakeTimer information in save file invalid.");
        return false;
    }
    bool timerLock = node->GetXmlBool(L"/TimeAttackNewCakeTimerLock", false);
    bool cakesMatch = node->GetXmlBool(L"/CakesMatch", false);
    bool entered = node->GetXmlBool(L"/LastCakeEnteredFirstStation", false);
    bool firstMove = node->GetXmlBool(L"/FirstMove", false);
    slideTimer = timer;
    this->difficulty = static_cast<int>(difficulty);
    elapsedSeconds = roundTimer;
    this->singleCake = singleCake;
    timeAttackBeltTimer = beltTimer;
    this->correctCakes = static_cast<int>(correctCakes);
    timeAttackNewCakeTimer = cakeTimer;
    incorrectCakes = static_cast<int>(missedCakes);
    this->movesMade = static_cast<int>(movesMade);
    slidesSinceLastCake = numSlides;
    startPending = firstMove;
    lastCakeCorrect = cakesMatch;
    timeAttackNewCakeTimerLocked = timerLock;
    version = 13;
    lastCakeEnteredFirstStation = entered;
    return true;
}
// GLOBAL: PURBLEPLACE 0x0100f7d0
const wchar_t ComfyCakesGame::CC_SAVE_FILENAME[] = L"Comfy Cakes.ComfyCakesSave-ms";

// FUNCTION: PURBLEPLACE 0x010494fa
ComfyCakesRoundData::ComfyCakesRoundData()
{
    ResetToDefault();
}

// FUNCTION: PURBLEPLACE 0x0104c5b2
static __declspec(noinline) int __stdcall ShowComfyCakesGameLoseDialog()
{
    Engine_ToggleCursor(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 229 : 113), g_hWnd,
                                            DialogCCLoseProc, 2, false, 0x4a1, 0);
    Engine_ToggleCursor(false);
    return result;
}
// FUNCTION: PURBLEPLACE 0x0104cd80
static __declspec(noinline) int __stdcall ShowComfyCakesGameWonDialog()
{
    Engine_ToggleCursor(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 231 : 115), g_hWnd,
                                            DialogCCWonProc, 0, false, 0x46c, 0);
    Engine_ToggleCursor(false);
    return result;
}
