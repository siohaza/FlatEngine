#include "buildapurble.h"
#include "stringconstants.h"
#include <new>
#include <time.h>
#include "xmlstash.h"
#include "../runtime/oberlib/logging.h"
#include "../runtime/oberlib/dialog.h"
#include "serializabledata.h"
#include "handlers.h"
#include "engine.h"
#include "audio.h"
#include "nodebase.h"
#include "widgets.h"
#include "tips.h"

namespace SettingsXml
{
extern const wchar_t versionKey[];
extern const wchar_t versionPath[];
}
// GLOBAL: PURBLEPLACE 0x01027e6c
static unsigned int g_bapConstantsA[15] = {0x7d0, 0x4b0, 0x2bc, 0x190, 0xc8, 0x64, 0x32, 0x1e, 0xa, 0, 0, 0, 0, 0, 0};
// GLOBAL: PURBLEPLACE 0x01027ea8
static unsigned int g_bapConstantsB[15] = {0x7d0, 0x5dc, 0x4b0, 0x3e8, 0x320, 0x258, 0x1f4, 0x190,
                                           0xc8,  0x32,  0x23,  0x14,  0xa,   0x5,   0};
// GLOBAL: PURBLEPLACE 0x01027ee4
static unsigned int g_bapConstantsC[15] = {0x1770, 0x1194, 0xbb8, 0x7d0, 0x4b0, 0x2bc, 0x190, 0xdc,
                                           0x78,   0x46,   0x23,  0x14,  0xa,   0x5,   0};
// GLOBAL: PURBLEPLACE 0x01008658
static const unsigned int g_bapColorLimits[3] = {3, 4, 5};
// GLOBAL: PURBLEPLACE 0x010b9658
BuildAPurbleGame* g_pBuildAPurbleGame;
extern const wchar_t emptyPath[];

// FUNCTION: PURBLEPLACE 0x0103d59a
bool BuildAPurbleGame::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x40000u, L"BuildAPurbleGame::Init()::pXML == %u", node);
    Log(0x40000u, L"BuildAPurbleGame::Init()::pParent == %u", parent);
    uiParent = parent;
    initXml = node;
    return InitGame(node, parent);
}
// FUNCTION: PURBLEPLACE 0x0103d623
void BuildAPurbleGame::ShowHint(bool show)
{
    tipManager->ShowHint(show);
}
// FUNCTION: PURBLEPLACE 0x0103d634
void BuildAPurbleGame::SetLocked(bool locked)
{
    Log(0x40000u, L"BuildAPurbleGame::SetLocked()::bLocked == ", locked);
    if (locked == true)
        g_pUserInterface->SetFocus(0);
    NodeBase* first = guessButton->button;
    first->interactive = !locked;
    first->SetAccessible(!locked, first->GetAccessRole());
    lockNode->interactive = !locked;
    lockNode->SetAccessible(!locked, lockNode->GetAccessRole());
    featureSet->Lock(locked);
}

// FUNCTION: PURBLEPLACE 0x0103d6b2
void BuildAPurbleGame::StartWinAnimation()
{
    Log(0x40000u, L"BuildAPurbleGame::StartWinAnimation()");
    g_pBuildAPurbleGame->face->GetContainer()->SetVisible(true);
    g_pBuildAPurbleGame->curtainNode->SetVisible(false);
    winMovie->SetPlaying(true);
    GameAudio::PlaySoundProto(0x51, false, 0);
    winMovie->Show();
    winFace->PlayWinAnimation();
    curtain->StartOpenAnim();
}

// FUNCTION: PURBLEPLACE 0x0103d71b
void BuildAPurbleGame::StopWinAnimation()
{
    Log(0x40000u, L"BuildAPurbleGame::StopWinAnimation()");
    winFace->CompleteWinAnimation();
    curtain->CompleteOpenAnim();
    if (gameSettings->gameDifficulty == 2)
        colorCount->SetCounts(gameSettings->rcrf, gameSettings->rcwf);
    else
        colorCount->SetCount(gameSettings->rcrf);
    colorCount->SkipAnimation();
    winMovie->playing = false;
    winMovie->ResetAndHide();
    g_pRenderManager->Render(true);
}

// FUNCTION: PURBLEPLACE 0x0103d788
void BuildAPurbleGame::StartLoseAnimation()
{
    Log(0x40000u, L"BuildAPurbleGame::StartLoseAnimation()");
    g_pBuildAPurbleGame->face->GetContainer()->SetVisible(true);
    g_pBuildAPurbleGame->curtainNode->SetVisible(false);
    GameAudio::PlaySoundProto(2, false, 0);
    curtain->StartOpenAnim();
}

// FUNCTION: PURBLEPLACE 0x0103d7d7
void BuildAPurbleGame::StopLoseAnimation()
{
    Log(0x40000u, L"BuildAPurbleGame::StopLoseAnimation()");
    GameAudio::StopSound(2, 0);
    curtain->CompleteOpenAnim();
    if (gameSettings->gameDifficulty == 2)
        colorCount->SetCounts(gameSettings->rcrf, gameSettings->rcwf);
    else
        colorCount->SetCount(gameSettings->rcrf);
    colorCount->SkipAnimation();
    g_pRenderManager->Render(true);
}

// FUNCTION: PURBLEPLACE 0x0103d836
unsigned int BuildAPurbleGame::GetGameDifficulty()
{
    return gameSettings->gameDifficulty;
}

// FUNCTION: PURBLEPLACE 0x0103d83d
unsigned int BuildAPurbleGame::GetMaxGuesses()
{
    unsigned int result = constants->maxGuessesINT;
    if (gameSettings->gameDifficulty == 2)
        result = constants->maxGuessesADV;
    return result;
}

// FUNCTION: PURBLEPLACE 0x0103d84f
void BuildAPurbleGame::SetHasGameStarted(bool value)
{
    started = value;
}

// FUNCTION: PURBLEPLACE 0x0103d85e
bool BuildAPurbleGame::GetHasGameStarted()
{
    return started;
}

// FUNCTION: PURBLEPLACE 0x0103d862
bool BuildAPurbleGame::GetHasGameEnded()
{
    return state == 3 || state == 4;
}

// FUNCTION: PURBLEPLACE 0x0103d876
void BuildAPurbleGame::OnEnterCurtainIntroGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::OnEnterCurtainIntroGameState()");
    SetLocked(true);
    face->GetContainer()->SetVisible(false);
    winFace->SetVisibility(false);
    bool reversed = g_pPurblePlaceManager->settings->showTips && curtainActive;
    curtain->StartIntroAnim(reversed);
    stage->container->SetVisible(false);
    tipManager->ShowStartGameTip();
}

// FUNCTION: PURBLEPLACE 0x0103d8ec
void BuildAPurbleGame::OnEnterStageIntroGameState()
{
    stage->container->SetVisible(true);
    face->GetContainer()->SetVisible(false);
    GameAudio::PlaySoundProto(7, false, 0);
    stage->PlayIntroAnim();
}

// FUNCTION: PURBLEPLACE 0x0103d923
void BuildAPurbleGame::OnEnterRunGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::OnEnterRunGameState()");
    SetLocked(false);
    stage->OnIntroAnimComplete();
    guessButton->SetTimerEnabled(true);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    timerEvent = g_pPurblePlaceManager->CreateTimerEvent(static_cast<IEventListener*>(this), 1.0f);
    POINT point;
    GetCursorPos(&point);
    int x;
    int y;
    g_pUserInterface->ScreenToLayout(point.x, point.y, &x, &y);
    NodeBase* leftMost = g_pBuildAPurbleGame->featureSet->GetLeftMostButton();
    g_pUserInterface->SetFocus(leftMost);
}

// FUNCTION: PURBLEPLACE 0x0103d9d1
int BuildAPurbleGame::OnRunGameState()
{
    tipManager->Update();
    return 2;
}
// FUNCTION: PURBLEPLACE 0x0103d9e0
void BuildAPurbleGame::OnLeaveRunGameState()
{
    tipManager->HideTip();
    guessButton->SetTimerEnabled(false);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x0103da17
void BuildAPurbleGame::OnLeaveStageIntroGameState()
{
    SetLocked(false);
    NodeBase* node = stage->figure;
    node->SetVisible(false);
}

// FUNCTION: PURBLEPLACE 0x0103da32
void BuildAPurbleGame::OnSetFeature(FaceFeature* feature)
{
    Log(0x40000u, L"BuildAPurbleGame::OnSetFeature()::pFeature == %u", feature);
    winFace->SetFeature(feature);
    featureSet->SetSelectedColor(static_cast<unsigned int>(feature->featureType), feature->color);
    colorCount->HideCounts();
    FaceFeatureButton* button =
        featureSet->GetFeatureButton(static_cast<unsigned int>(feature->featureType), feature->color);
    if (button)
        tipManager->OnSetFaceFeature(button);
}

// FUNCTION: PURBLEPLACE 0x0103da94
bool BuildAPurbleGame::LoadGameStats()
{
    Log(0x400000u, L"BuildAPurbleGame::LoadGameStats()");
    statsLoaded = false;
    XmlNode* file = XmlStash::LoadXMLFile(L"PurbleShopScoresAndSettings.xml", 0x1C);
    if (!file)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameStats() - Failed to load the general data.");
        return false;
    }
    const XmlNode* node = file->XPathElementSearchSingle(L"/GeneralData");
    if (!node)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameStats() - Couldn't get the general data node.");
        delete file;
        return false;
    }
    if (!difficultySettings->FromXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameStats() - Couldn't validate and load the general data buffer.");
        difficultySettings->ResetToDefault();
        delete file;
        return false;
    }
    if (!tipManager->FromXml(file))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameStats() - Error loading the tip manager data");
        delete file;
        return false;
    }
    delete file;
    statsLoaded = true;
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103db51
bool BuildAPurbleGame::DeleteSavedGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::DeleteSavedGameState()");
    return XmlStash::RemoveFile(BAP_SAVE_FILENAME, 0x28);
}
// FUNCTION: PURBLEPLACE 0x0103db6f
bool BuildAPurbleGame::SaveGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::SaveGameState()");
    if (!difficultySettings || !gameSettings)
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Missing stash object(s)");
        return false;
    }
    XmlNode* node = new XmlNode();
    node->SetNodeName(L"PurbleShopSaveGame");
    if (!gameSettings->ToXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Failed to serialize the round data.");
        if (node)
            delete node;
        return false;
    }
    if (!featureSet->ToXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error serializing the feature set");
        if (node)
            delete node;
        return false;
    }
    if (!guessHistory->ToXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error serializing the history window");
        if (node)
            delete node;
        return false;
    }
    XmlNode* hidden = SerializableData::AppendEmptyNode(node, L"HiddenFace");
    if (!hidden)
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error creating the hidden face node");
        if (node)
            delete node;
        return false;
    }
    if (!face->ToXml(hidden))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error serializing the hidden face");
        if (node)
            delete node;
        return false;
    }
    XmlNode* guess = SerializableData::AppendEmptyNode(node, L"GuessFace");
    if (!guess)
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error creating the guess face node");
        if (node)
            delete node;
        return false;
    }
    if (!winFace->ToXml(guess))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error serializing the guess face");
        if (node)
            delete node;
        return false;
    }
    if (!XmlStash::SaveXMLFile(BAP_SAVE_FILENAME, node, 0x28, false))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Failed to save out the round data stash.");
        if (node)
            delete node;
        return false;
    }
    if (node)
        delete node;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103dcd8
bool BuildAPurbleGame::SaveGameStats()
{
    Log(0x400000u, L"BuildAPurbleGame::SaveGeneralData()");
    XmlNode* node = new XmlNode();
    node->SetNodeName(L"SettingsData");
    if (!difficultySettings->ToXml(node))
    {
        Log(0x400001u, L"BuildAPurbleGame::SaveGeneralData() - Failed to serialize the general data.");
        if (node)
            delete node;
        return false;
    }
    if (!tipManager->ToXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::SaveGame() - Error saving the tip manager data");
        if (node)
            delete node;
        return false;
    }
    if (!XmlStash::SaveXMLFile(L"PurbleShopScoresAndSettings.xml", node, 0x1C, true))
    {
        Log(0x400001u, L"BuildAPurbleGame::SaveGeneralData() - Failed to save out the stats.");
        if (node)
            delete node;
        return false;
    }
    if (node)
        delete node;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103dda1
void BuildAPurbleGame::ToggleCurtain()
{
    if (uiParent->visible)
    {
        NodeSprite* sprite = static_cast<NodeSprite*>(curtain->rootNode);
        if (sprite->alpha == 0)
        {
            face->GetContainer()->SetVisible(false);
            sprite->SetAlpha(255);
        }
        else
        {
            face->GetContainer()->SetVisible(true);
            sprite->SetAlpha(0);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103ddf8
bool BuildAPurbleGame::SavedGameExists()
{
    return XmlStash::FileExists(BAP_SAVE_FILENAME, 0x28);
}

// FUNCTION: PURBLEPLACE 0x0103e02c
BAPConstants::~BAPConstants() {}
// FUNCTION: PURBLEPLACE 0x0103e03f
void BuildAPurbleGame::FreeGameUI()
{
    if (g_pUserInterface)
        g_pUserInterface->SetInitialTabOverride(0);
    if (background)
        background->DeleteSelf();
    background = 0;
    delete guessButton;
    guessButton = 0;
    if (curtainRod)
        curtainRod->DeleteSelf();
    curtainRod = 0;
    delete curtain;
    curtain = 0;
    if (spotlight)
        spotlight->DeleteSelf();
    spotlight = 0;
    if (spotlight2)
        spotlight2->DeleteSelf();
    spotlight2 = 0;
    delete featureSet;
    featureSet = 0;
    delete colorCount;
    colorCount = 0;
    delete guessHistory;
    guessHistory = 0;
    delete face;
    face = 0;
    delete winFace;
    winFace = 0;
    if (curtainNode)
        curtainNode->DeleteSelf();
    curtainNode = 0;
    delete stage;
    stage = 0;
    if (lockNode)
        lockNode->DeleteSelf();
    lockNode = 0;
    if (newGameButton)
        newGameButton->DeleteSelf();
    newGameButton = 0;
    if (exitGameButton)
        exitGameButton->DeleteSelf();
    exitGameButton = 0;
    if (newGameLabel)
        newGameLabel->DeleteSelf();
    newGameLabel = 0;
    if (exitGameLabel)
        exitGameLabel->DeleteSelf();
    exitGameLabel = 0;
    if (guessCountLabel)
        guessCountLabel->DeleteSelf();
    guessCountLabel = 0;
    delete winMovie;
    winMovie = 0;
    uiInitialized = false;
}

// FUNCTION: PURBLEPLACE 0x0103e198
bool BuildAPurbleGame::InitGame(const XmlNode* node, NodeBase* parent)
{
    Log(0x40000u, L"BuildAPurbleGame::InitGame()::pXML == %u", node);
    Log(0x40000u, L"BuildAPurbleGame::InitGame()::pParent == %u", parent);
    wchar_t tipsPath[128];
    if (!node->GetXmlString(tipsPath, 0x80u, L"/Tips"))
    {
        Log(0x40001u, L"BuildAPurbleGame::InitGame(): Missing tip filename");
        CleanupGame();
        return false;
    }
    if (!tipManager->Init(tipsPath, uiParent))
    {
        Log(0x40001u, L"BuildAPurbleGame::InitGame(): Unable to initialize the tip manager");
        CleanupGame();
        return false;
    }
    wchar_t constantsPath[128];
    if (!node->GetXmlString(constantsPath, 0x80u, L"/Constants"))
    {
        Log(0x40001u, L"BuildAPurbleGame::InitGame(): Missing constants filename");
        CleanupGame();
        return false;
    }
    XmlNode* constantsXml = g_pXmlManager->GetXml(constantsPath);
    if (!constantsXml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleGame::InitGame", L"Unable to load the constants xml.");
        CleanupGame();
        return false;
    }
    if (!constants->Init(constantsXml))
    {
        Log(0x40001u, L"BuildAPurbleGame::InitGame(): Unable to parse constants file: %s", constantsPath);
        CleanupGame();
        return false;
    }
    const XmlNode* templates = node->XPathElementSearchSingle(L"/FaceTemplates");
    if (!templates)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleGame::InitGame",
            L"Unable to find the <FaceTemplates> node.");
        CleanupGame();
        return false;
    }
    const wchar_t* templateNames[3] = {L"/Beginner", L"/Intermediate", L"/Expert"};
    for (unsigned int diff = 0; diff < 3; ++diff)
    {
        unsigned int count = 0;
        const XmlNode** list = templates->XPathElementSearch(templateNames[diff], &count);
        if (!list)
        {
            Log(0x40001u, L"BuildAPurbleGame::InitGame() - Got an empty node list.");
            return false;
        }
        unsigned int j = 0;
        wchar_t destination[128];
        while (j < count)
        {
            const XmlNode* entry = list[j];
            if (!entry || !entry->GetNodeValue(destination, 0x80u))
            {
                Log(0x40001u, L"BuildAPurbleGame::InitGame() - Unable to get face template filename(%u) for diff=%u", j,
                    diff);
                delete[] list;
                return false;
            }
            XmlNode* templateXml = g_pXmlManager->GetXml(destination);
            if (!templateXml)
            {
                Log(0x40001u, L"BuildAPurbleGame::InitGame() - Unable to load the template file %s for diff=%u",
                    destination, diff);
                delete[] list;
                return false;
            }
            history[diff].Add(templateXml);
            ++j;
        }
        delete[] list;
    }
    curtainActive = !LoadGameStats();
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103e429
bool BuildAPurbleGame::Hide()
{
    Log(0x40000u, L"BuildAPurbleGame::Hide()");
    GameAudio::Unpin(0);
    GameAudio::Unpin(1);
    GameAudio::Unpin(3);
    GameAudio::Unpin(4);
    GameAudio::Unpin(5);
    GameAudio::StopAllSounds();
    tipManager->tipManager->DestroyTip();
    tipManager->tipManager->RemoveGlobalListeners();
    tipManager->ClearTipQueue();
    if (inputRegistered)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->RemoveGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = false;
        controlHeld = false;
    }
    uiParent->SetVisible(false);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    FreeGameUI();
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103e4da
void BuildAPurbleGame::OnGameExit(bool save)
{
    Log(0x40000u, L"BuildAPurbleGame::OnGameExit()");
    if (started == true)
    {
        if (!SaveGameStats())
            Log(0x40001u, L"BuildAPurbleGame::OnGameExit(): Unable to save the statistics of the game");
        if (state == 2 && save == true && !SaveGameState())
            Log(0x40001u, L"BuildAPurbleGame::OnGameExit(): Unable to save the state of the game");
    }
}
// FUNCTION: PURBLEPLACE 0x0103e541
void BuildAPurbleGame::Update(float deltaTime)
{
    frameDelta = deltaTime;
    if (state == 3)
    {
        winMovie->Update(deltaTime);
        for (int i = 0; i < static_cast<int>(winMovie->instances.count); ++i)
        {
            bool active = winMovie->instances.data[i]->IsFrameActive(winMovie->GetCurrentFrame());
            winMovie->instances.data[i]->node->GetChild(0)->SetVisible(active);
        }
    }
    if (curtain)
        curtain->Update(deltaTime);
    if (stage)
        stage->Update(deltaTime);
    RunStateMachine();
}
// FUNCTION: PURBLEPLACE 0x0103e5f9
void BuildAPurbleGame::ResetStatistics()
{
    if (difficultySettings)
    {
        for (unsigned int mode = 0; mode < 3; ++mode)
        {
            for (unsigned int place = 0; place < 5; ++place)
            {
                difficultySettings->highScores[mode * 5 + place] = 0;
                difficultySettings->scoreDates[mode * 5 + place] = 0;
            }
            difficultySettings->gamesPlayed[mode] = 0;
            difficultySettings->gamesWon[mode] = 0;
            difficultySettings->guessAverage[mode] = 0.0f;
        }
        if (!SaveGameStats())
            Log(0x40001u, L"BuildAPurbleGame::ResetStatistics() - Failed to save erased stats out to disk.");
    }
    else
    {
        Log(0x40001u, L"BuildAPurbleGame::ResetStatistics() - Settings data is NULL");
    }
}

// FUNCTION: PURBLEPLACE 0x0103e67c
void BuildAPurbleGame::UpdateStatusBar(unsigned int flags)
{
    if (!(flags & 2))
        return;
    BAPRoundData* settings = gameSettings;
    wchar_t* text;
    if (settings->gameDifficulty == 0)
    {
        text = LocalizeMessage(L"|47878|BAP_UI|Guesses: %1!d!", static_cast<int>(settings->guesses));
        if (guessCountLabel)
            guessCountLabel->SetText(emptyPath);
    }
    else
    {
        unsigned int maxGuesses = GetMaxGuesses();
        text = LocalizeMessage(L"|44646|BAP_UI|Guesses: %1!d!/%2!d!", static_cast<int>(settings->guesses), maxGuesses);
        if (guessCountLabel && text)
            guessCountLabel->SetText(text);
    }
    if (text)
    {
        Engine_SetStatusBarText(0x302u, text);
        LocalFree(text);
    }
    wchar_t* score = LocalizeMessage(L"|41658|BAP_UI|Score: %1!d!", static_cast<int>(settings->gamePoints));
    Engine_SetStatusBarText(0x301u, score);
    LocalFree(score);
}
// FUNCTION: PURBLEPLACE 0x0103e71a
void BuildAPurbleGame::MakeGuess()
{
    Log(0x40000u, L"BuildAPurbleGame::MakeGuess()");
    FeatureSet* features = featureSet;
    if (!features->AreAllFeaturesSelected())
    {
        GameAudio::PlaySoundProto(3, false, 0);
        tipManager->ShowMissingSelectionTip();
        return;
    }
    int colors[5];
    Face* guessFacePtr = winFace;
    guessFacePtr->GetFeatureColors(colors);
    HistoryWindow* history = guessHistory;
    unsigned int made = history->HasMadeGuess(colors);
    if (made)
    {
        tipManager->ShowAlreadyMadeGuessTip(made);
        return;
    }
    BAPRoundData* round = gameSettings;
    unsigned int difficulty = static_cast<unsigned int>(round->gameDifficulty);
    if (difficulty > 2)
        difficulty = 2;
    ++round->guesses;
    Face* hiddenFace = face;
    bool previousResults[5];
    for (unsigned int i = 0; i < 5; ++i)
        previousResults[i] = featureResults[i];
    bool matched = hiddenFace->Compare(featureResults, &round->rcrf, &round->rcwf, guessFacePtr);
    ColorCountWidget* counts = colorCount;
    if (round->gameDifficulty == 2)
        counts->SetCounts(round->rcrf, round->rcwf);
    else
        counts->SetCount(round->rcrf);
    unsigned int clamped = difficulty;
    round->gamePoints += static_cast<unsigned int>(constants->rcrfPoints * static_cast<int>(round->rcrf));
    if (clamped == 2)
        round->gamePoints += static_cast<unsigned int>(constants->rcwfPoints * static_cast<int>(round->rcwf));
    UpdateStatusBar(2);
    if (matched)
    {
        SetState(3);
        return;
    }
    unsigned int maxGuesses = GetMaxGuesses();
    if (round->guesses >= maxGuesses && clamped)
    {
        SetState(4);
        return;
    }
    history->AddEntry(round->rcrf, round->rcwf, colors);
    if (static_cast<int>(round->rcrf + round->rcwf) == static_cast<int>(g_bapColorLimits[clamped]) &&
        round->gameDifficulty == 2)
        tipManager->ShowSwappedColorsTip();
    if (!clamped)
    {
        for (unsigned int i = 0; i < 5; ++i)
        {
            if (featureResults[i])
            {
                int color = hiddenFace->GetFeatureColor(i);
                features->MarkFeatureRow(i, color);
            }
            else
            {
                int color = guessFacePtr->GetFeatureColor(i);
                features->MarkFeature(i, color);
            }
        }
    }
    tipManager->OnGuessMade(previousResults, featureResults);
    if (clamped)
    {
        if (static_cast<int>(round->guesses) == static_cast<int>(GetMaxGuesses()) - 2)
            tipManager->ShowFewGuessesLeftTip();
    }
}

// FUNCTION: PURBLEPLACE 0x0103e90c
void BuildAPurbleGame::RecordLoss()
{
    Log(0x40000u, L"BuildAPurbleGame::RecordLoss()");
    unsigned int mode = static_cast<unsigned int>(gameSettings->gameDifficulty);
    if (mode > 2)
        mode = 2;
    ++difficultySettings->gamesPlayed[mode];
    if (difficultySettings->gamesPlayed[mode] > 999999)
        difficultySettings->gamesPlayed[mode] = 999999;
    if (!SaveGameStats())
        Log(0x40001u, L"BuildAPurbleGame::RecordLoss() - Unable to save the statistics of the game");
}
// FUNCTION: PURBLEPLACE 0x0103e96c
void BuildAPurbleGame::OnUserEndedGame()
{
    tipManager->HideTip();
    guessButton->SetTimerEnabled(false);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    g_pPurblePlaceManager->DestroyAllTimedEvents();
    if (started == true && !GetHasGameEnded())
        RecordLoss();
}
// FUNCTION: PURBLEPLACE 0x0103e9c8
void BuildAPurbleGame::OnLeaveState(int previous)
{
    Log(0x40000u, L"BuildAPurbleGame::OnLeaveState()::iOldState == %d", previous);
    switch (previous)
    {
    case 0:
        break;
    case 1:
        OnLeaveStageIntroGameState();
        break;
    case 2:
        OnLeaveRunGameState();
        break;
    case 3:
    case 4:
    case 5:
        winMovie->ResetAndHide();
        break;
    default:
        Log(0x40001u, L"BuildAPurbleGame::OnLeaveState(): Invalid State: %d", previous);
        break;
    }
}
// FUNCTION: PURBLEPLACE 0x0103ea33
void BuildAPurbleGame::OnEnterLoseGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::OnEnterLoseGameState()");
    SetLocked(true);
    tipManager->HideTip();
    RecordLoss();
    StartLoseAnimation();
}

// FUNCTION: PURBLEPLACE 0x0103ea6c
void BuildAPurbleGame::ReturnToMainMenu()
{
    if (started != true || GetHasGameEnded())
    {
        SetState(5);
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
        if (!SaveGameStats())
            Log(0x40000u, L"BuildAPurbleGame::ReturnToMainMenu(): Unable to save the statistics of the game");
        if (!SaveGameState())
            Log(0x40001u, L"BuildAPurbleGame::HandleEvent(): Unable to save the state of the game");
        SetState(5);
    }
}
// FUNCTION: PURBLEPLACE 0x0103eb77
bool BuildAPurbleGame::ApplyTemplateToAllFaces(unsigned int difficulty, int id)
{
    if (difficulty >= 3)
    {
        Log(0x40001u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Invalid difficulty setting: %u", difficulty);
        CleanupGame();
        return false;
    }
    int templateId = id;
    if (id < 0)
        templateId = rand() % static_cast<int>(history[difficulty].count);
    if (templateId >= static_cast<int>(history[difficulty].count))
    {
        Log(0x40001u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Invalid template id: %d", templateId);
        unsigned int count = history[difficulty].count;
        templateId = rand() % count;
    }
    gameSettings->faceTemplateId = templateId;
    XmlNode* node = history[difficulty].data[gameSettings->faceTemplateId];
    if (!node)
    {
        Log(0x40001u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Null template for template id: %d", templateId);
        CleanupGame();
        return false;
    }
    Log(0x40000u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Updating stage (%p)", stage);
    if (!stage || !stage->SetTemplate(node))
    {
        Log(0x40001u,
            L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Unable to assign face template %u for diff=%u to Stage",
            static_cast<unsigned int>(gameSettings->faceTemplateId), difficulty);
        CleanupGame();
        return false;
    }
    if (curtainNode)
    {
        curtainNode->DeleteSelf();
        curtainNode = 0;
    }
    const XmlNode* mystery = node->XPathElementSearchSingle(L"/MysteryHead");
    NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(mystery, curtain->headContainer, 0);
    curtainNode = graphic;
    Log(0x40000u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Updating curtain (%p)", stage);
    if (!curtain->SetTemplate(node))
    {
        Log(0x40001u,
            L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Unable to assign face template %u for diff=%u to Curtain",
            static_cast<unsigned int>(gameSettings->faceTemplateId), difficulty);
        CleanupGame();
        return false;
    }
    Log(0x40000u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Updating guess face(%p)", winFace);
    if (!winFace->SetTemplate(node))
    {
        Log(0x40001u,
            L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Unable to assign face template %u for diff=%u to GuessFace",
            static_cast<unsigned int>(gameSettings->faceTemplateId), difficulty);
        CleanupGame();
        return false;
    }
    Log(0x40000u, L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Updating guess face(%p)", face);
    if (!face->SetTemplate(node))
    {
        Log(0x40001u,
            L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Unable to assign face template %u for diff=%u to HiddenFace",
            static_cast<unsigned int>(gameSettings->faceTemplateId), difficulty);
        CleanupGame();
        return false;
    }
    if (!guessHistory->SetFaceTemplate(node))
    {
        Log(0x40001u,
            L"BuildAPurbleGame::ApplyTemplateToAllFaces() - Unable to assign face template %u for diff=%u to HistoryWindow",
            static_cast<unsigned int>(gameSettings->faceTemplateId), difficulty);
        CleanupGame();
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103ed5d
void BuildAPurbleGame::CalculateScore()
{
    Log(0x40000u, L"BuildAPurbleGame::CalculateScore()");
    BAPRoundData* round = gameSettings;
    int difficulty = round->gameDifficulty;
    unsigned int hintCount = round->numHints;
    unsigned int total = round->guesses + hintCount;
    round->hintBonus = 0;
    if (total)
    {
        if (total <= constants->arrays[difficulty].count)
            round->hintBonus = constants->arrays[difficulty].data[total - 1];
    }
    round->finalScore = round->gamePoints + round->hintBonus;
}
// FUNCTION: PURBLEPLACE 0x0103ef3d
int BuildAPurbleGame::GetDifficulty()
{
    return difficultySettings->difficulty;
}

// FUNCTION: PURBLEPLACE 0x0103ef47
bool BuildAPurbleGame::SetDifficulty(int value)
{
    difficultySettings->difficulty = value;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103ef7f
bool BuildAPurbleGame::LoadGameUI()
{
    tipManager->tipManager->DestroyTip();
    if (uiInitialized == true)
        return true;
    SortedListW<void*> widgets(0x10);
    bool loaded = PurblePlaceUILoader::LoadWidgets(initXml, uiParent, &widgets, BuildAPurbleUILoader::LoadCustomWidget);
    if (!loaded)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameUI() - Failed to load widgets from xml");
        CleanupGame();
        return false;
    }
    tipManager->MoveToFront();

#define BAP_UI_FAIL(message)                                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleGame::LoadGameUI", message);                             \
        CleanupGame();                                                                                                 \
        return false;                                                                                                  \
    } while (0)

    widgets.TryGet(L"Background", reinterpret_cast<void**>(&background));
    if (!background)
        BAP_UI_FAIL(L"Didn't find the Background.");
    widgets.TryGet(L"GuessButton", reinterpret_cast<void**>(&guessButton));
    if (!guessButton)
        BAP_UI_FAIL(L"Didn't find the Guess button.");
    widgets.TryGet(L"CurtainRod", reinterpret_cast<void**>(&curtainRod));
    if (!curtainRod)
        BAP_UI_FAIL(L"Didn't find the curtain rod.");
    widgets.TryGet(L"Curtain", reinterpret_cast<void**>(&curtain));
    if (!curtain)
        BAP_UI_FAIL(L"Didn't find the Curtain.");
    widgets.TryGet(L"Spotlight", reinterpret_cast<void**>(&spotlight));
    if (!spotlight)
        BAP_UI_FAIL(L"Didn't find the curtain spotlight.");
    widgets.TryGet(L"Spotlight2", reinterpret_cast<void**>(&spotlight2));
    if (!spotlight2)
        BAP_UI_FAIL(L"Didn't find the cabinet spotlight.");
    widgets.TryGet(L"Cabinet", reinterpret_cast<void**>(&featureSet));
    if (!featureSet)
        BAP_UI_FAIL(L"Didn't find the feature set.");
    widgets.TryGet(L"ColorCountWidget", reinterpret_cast<void**>(&colorCount));
    if (!colorCount)
        BAP_UI_FAIL(L"Didn't find the color count widget");
    widgets.TryGet(L"GuessHistory", reinterpret_cast<void**>(&guessHistory));
    if (!guessHistory)
        BAP_UI_FAIL(L"Didn't find the GuessHistory object");
    widgets.TryGet(L"HiddenPurble", reinterpret_cast<void**>(&face));
    if (!face)
        BAP_UI_FAIL(L"Didn't find the HiddenPurble Face object");
    widgets.TryGet(L"GuessPurble", reinterpret_cast<void**>(&winFace));
    if (!winFace)
        BAP_UI_FAIL(L"Didn't find the GuessPurble Face object");
    widgets.TryGet(L"Stage", reinterpret_cast<void**>(&stage));
    if (!stage)
        BAP_UI_FAIL(L"Didn't find the Stage object");
    widgets.TryGet(L"ReturnToMainMenu", reinterpret_cast<void**>(&lockNode));
    if (!lockNode)
        BAP_UI_FAIL(L"Didn't find the return to main menu button");
    lockNode->tabStop = true;
    lockNode->handlesDirectionalFocus = true;
    lockNode->AddListener(static_cast<IEventListener*>(this));
    widgets.TryGet(L"NewGameLabel", reinterpret_cast<void**>(&newGameLabel));
    if (!newGameLabel)
        BAP_UI_FAIL(L"Didn't find the new game label");
    widgets.TryGet(L"ExitGameLabel", reinterpret_cast<void**>(&exitGameLabel));
    if (!exitGameLabel)
        BAP_UI_FAIL(L"Didn't find the exit game label");
    widgets.TryGet(L"GuessCountLabel", reinterpret_cast<void**>(&guessCountLabel));
    if (!guessCountLabel)
        BAP_UI_FAIL(L"Didn't find the guess count label");
    widgets.TryGet(L"NewGame", reinterpret_cast<void**>(&newGameButton));
    if (!newGameButton)
        BAP_UI_FAIL(L"Didn't find the new game button");
    widgets.TryGet(L"ExitGame", reinterpret_cast<void**>(&exitGameButton));
    if (!exitGameButton)
        BAP_UI_FAIL(L"Didn't find the exit game button");
#undef BAP_UI_FAIL

    const XmlNode* winXml = g_pXmlManager->GetXml(L"UI\\BuildAPurble\\win_animation.xml");
    if (!winXml)
        return false;
    winContainer = NodeBase::CreateFromType(ConUI::baseNodeType, uiParent, true);
    winContainer->SetPosition(-160, 0);
    winMovie = new PurblePlaceMovie();
    winMovie->InitFromXml(winXml, winContainer, false);
    if (!winMovie)
        return false;
    for (int i = 0; i < static_cast<int>(winMovie->instances.count); ++i)
    {
        PPMovieInstance* instance = winMovie->instances.data[i];
        const wchar_t* emitterPath =
            (rand() % 2 == 1) ? L"UI\\BuildAPurble\\Emitter.xml" : L"UI\\BuildAPurble\\Emitter2.xml";
        NodeEmitter* emitter = static_cast<NodeEmitter*>(NodeBase::Create(emitterPath, instance->node));
        emitter->onUpdate = ParticleStarUpdate;
        emitter->SetMaterial(1u);
        emitter->SetAlpha(50);
        emitter->localOrigin = false;
        emitter->SetPosition(-10, -10);
        emitter->setState(NodeEmitter::Running);
        emitter->onCreate = ParticleStarCreation;
        emitter->SetVisible(false);
    }
    winMovie->ResetAndHide();
    winMovie->SetLooping(false);

    if (Engine_IsMediaCenter())
    {
        if (IsRTL())
        {
            newGameButton->SetPosition(549, newGameButton->y);
            newGameLabel->SetPosition(549, newGameLabel->y);
            exitGameButton->SetPosition(0, exitGameButton->y);
            exitGameLabel->SetPosition(0, exitGameLabel->y);
        }
        newGameButton->tabStop = true;
        newGameButton->handlesDirectionalFocus = true;
        exitGameButton->tabStop = true;
        exitGameButton->handlesDirectionalFocus = true;
        newGameButton->AddListener(static_cast<IEventListener*>(this));
        exitGameButton->AddListener(static_cast<IEventListener*>(this));
    }
    else
    {
        if (newGameButton)
        {
            newGameButton->DeleteSelf();
            newGameButton = 0;
        }
        if (exitGameButton)
        {
            exitGameButton->DeleteSelf();
            exitGameButton = 0;
        }
        if (newGameLabel)
        {
            newGameLabel->DeleteSelf();
            newGameLabel = 0;
        }
        if (exitGameLabel)
        {
            exitGameLabel->DeleteSelf();
            exitGameLabel = 0;
        }
        if (guessCountLabel)
        {
            guessCountLabel->DeleteSelf();
            guessCountLabel = 0;
        }
    }
    g_pUserInterface->SetInitialTabOverride(static_cast<IEventListener*>(this));
    uiInitialized = true;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103f471
void BuildAPurbleGame::CleanupGame()
{
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    FreeGameUI();
    for (int i = 0; i < 3; ++i)
    {
        history[i].count = 0;
        history[i].FreeExtra();
    }
}

// FUNCTION: PURBLEPLACE 0x0103f4b5
bool BuildAPurbleGame::NewGame(bool reset)
{
    resumedDefaultSave = false;
    Log(0x40000u, L"BuildAPurbleGame::NewGame()");
    started = false;
    unsigned int difficulty = static_cast<unsigned int>(difficultySettings->difficulty);
    gameSettings->gameDifficulty = static_cast<int>(difficulty);
    if (!ApplyTemplateToAllFaces(difficulty, forcedTemplateId))
    {
        Log(0x40001u, L"BuildAPurbleGame::NewGame() - Unable to apply the new face template for difficulty: %u",
            difficulty);
        return false;
    }
    forcedTemplateId = -1;
    guessHistory->ClearHistory();
    unsigned int count = g_bapColorLimits[difficulty];
    featureSet->Reset(count, count, true);
    face->GenerateRandom(count, count);
    curtain->Close();
    gameSettings->guesses = 0;
    gameSettings->rcrf = 0;
    gameSettings->rcwf = 0;
    if (difficulty == 2)
        colorCount->SetCounts(0, 0);
    else
        colorCount->SetCount(0);
    colorCount->SkipAnimation();
    colorCount->HideCounts();
    tipManager->OnNewGameCreated(reset);
    gameSettings->gamePoints = static_cast<unsigned int>(constants->initialPoints);
    gameSettings->hintBonus = 0;
    gameSettings->finalScore = 0;
    gameSettings->timePlaying = 0.0f;
    for (unsigned int i = 0; i < 5; ++i)
        featureResults[i] = false;
    UpdateStatusBar(3);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103f5c1
void BuildAPurbleGame::OnEnterWonGameState()
{
    Log(0x40000u, L"BuildAPurbleGame::OnEnterWonGameState()");
    SetLocked(true);
    tipManager->HideTip();
    BAPRoundData* round = gameSettings;
    unsigned int difficulty = static_cast<unsigned int>(round->gameDifficulty);
    if (difficulty > 2)
        difficulty = 2;
    BAPGeneralData* general = difficultySettings;
    float averageValue = static_cast<float>(general->gamesWon[difficulty]);
    averageValue =
        (general->guessAverage[difficulty] * averageValue + static_cast<double>(round->guesses)) / (averageValue + 1.0);
    if (averageValue < 1.0f)
        averageValue = 1.0f;
    general->guessAverage[difficulty] = averageValue;
    ++general->gamesPlayed[difficulty];
    ++general->gamesWon[difficulty];
    if (general->gamesPlayed[difficulty] > 999999)
        general->gamesPlayed[difficulty] = 999999;
    if (general->gamesWon[difficulty] > 999999)
        general->gamesWon[difficulty] = 999999;
    CalculateScore();
    int score = static_cast<int>(gameSettings->finalScore);
    __time64_t now;
    _time64(&now);
    if (score > 0)
    {
        unsigned int* highScores = difficultySettings->highScores;
        unsigned __int64* scoreDates = difficultySettings->scoreDates;
        if (score > static_cast<int>(highScores[5 * difficulty + 4]))
        {
            highScores[5 * difficulty + 4] = static_cast<unsigned int>(score);
            scoreDates[5 * difficulty + 4] = static_cast<unsigned __int64>(now);
            for (int i = 4; i > 0; --i)
            {
                if (highScores[5 * difficulty + i] < highScores[5 * difficulty + i - 1])
                    break;
                unsigned int tmpScore = highScores[5 * difficulty + i - 1];
                highScores[5 * difficulty + i - 1] = highScores[5 * difficulty + i];
                highScores[5 * difficulty + i] = tmpScore;
                unsigned __int64 tmpDate = scoreDates[5 * difficulty + i - 1];
                scoreDates[5 * difficulty + i - 1] = scoreDates[5 * difficulty + i];
                scoreDates[5 * difficulty + i] = tmpDate;
            }
        }
    }
    if (!SaveGameStats())
        Log(0x40000u, L"BuildAPurbleGame::OnEnterWonGameState(): Unable to save the statistics of the game");
    StartWinAnimation();
}
// FUNCTION: PURBLEPLACE 0x0103f79a
int BuildAPurbleGame::OnWinAnimStop()
{
    Log(0x40000u, L"BuildAPurbleGame::OnWinAnimStop()");
    winMovie->ResetAndHide();
    GameAudio::PlaySoundProto(6, false, 0);
    g_pRenderManager->Render(true);
    int result = ShowBuildAPurbleGameWonDialog();
    GameAudio::StopSound(0x45, 0);
    GameAudio::StopSound(6, 0);
    if (result == 1086)
    {
        NewGame(false);
        return 0;
    }
    if (result == 1087)
        PostMessageW(g_hWnd, 0x10u, 0, 0);
    return 5;
}

// FUNCTION: PURBLEPLACE 0x0103f81c
int BuildAPurbleGame::OnLoseAnimStop()
{
    Log(0x40000u, L"BuildAPurbleGame::OnLoseAnimStop()");
    GameAudio::PlaySoundProto(2, false, 0);
    g_pRenderManager->Render(true);
    int result = ShowBuildAPurbleGameLoseDialog();
    GameAudio::StopSound(0x45, 0);
    GameAudio::StopSound(2, 0);
    if (result == 1059)
    {
        NewGame(false);
        return 0;
    }
    if (result == 1063)
        PostMessageW(g_hWnd, 0x10u, 0, 0);
    return 5;
}
// FUNCTION: PURBLEPLACE 0x0103f896
void BuildAPurbleGame::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::ButtonClick:
    {
        if (state != 2)
            return;
        NodeBase* source = event->sender;
        if (source == lockNode)
        {
            ReturnToMainMenu();
            return;
        }
        if (source == newGameButton)
            SendMessageW(g_hWnd, 0x111u, 0x9C4Bu, 0);
        else if (source == exitGameButton)
            SendMessageW(g_hWnd, 0x111u, 0x9C4Au, 0);
        return;
    }
    case Event::MouseDown:
    {
        Event_Mouse* mouseEvent = static_cast<Event_Mouse*>(event);
        if (mouseEvent->button == 1 && Engine_IsMediaCenter())
        {
            Engine_ShowContextMenu(true, 0, 0);
            mouseEvent->handled = true;
            return;
        }
        int st = state;
        if (st <= 1)
        {
            if (!tipManager->GetIsTipActive())
                SetState(2);
            return;
        }
        if (st == 3)
            StopWinAnimation();
        else if (st == 4)
            StopLoseAnimation();
        return;
    }
    case Event::Timer:
        gameSettings->timePlaying += 1.0f;
        UpdateStatusBar(1);
        return;
    case Event::FocusGetNodeAtDir:
    {
        Event_FocusGetNodeAtDir* move = static_cast<Event_FocusGetNodeAtDir*>(event);
        NodeBase* target;
        if (g_pUserInterface->GetCurrentFocus() == lockNode)
        {
            if (move->direction != 1 || (target = newGameButton) == 0)
            {
                if (move->direction)
                    return;
                target = guessButton->button;
            }
        }
        else if (g_pUserInterface->GetCurrentFocus() == newGameButton && newGameButton)
        {
            int direction = move->direction;
            if (direction)
            {
                int remaining = direction - 2;
                if (remaining)
                {
                    if (remaining != 1 || IsRTL())
                        return;
                }
                else if (!IsRTL())
                {
                    return;
                }
                target = exitGameButton;
            }
            else
            {
                target = lockNode;
            }
        }
        else if (g_pUserInterface->GetCurrentFocus() == exitGameButton && exitGameButton)
        {
            int direction = move->direction;
            if (direction)
            {
                int remaining = direction - 2;
                if (remaining)
                {
                    if (remaining != 1 || !IsRTL())
                        return;
                }
                else if (IsRTL())
                {
                    return;
                }
                featureSet->returnFocus = 0;
                target = newGameButton;
            }
            else
            {
                FaceFeatureButton* selected = g_pBuildAPurbleGame->featureSet->returnFocus;
                if (!selected)
                {
                    move->tabIndex = g_pBuildAPurbleGame->featureSet->GetLeftMostTabIndex();
                    return;
                }
                target = selected->button;
            }
        }
        else
        {
            if (g_pUserInterface->GetCurrentFocus())
                return;
            target = event->sender;
        }
        move->tabIndex = target->GetTabIndex();
        return;
    }
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        NodeButton* historyPrevious = guessHistory->previousButton;
        NodeButton* historyNext = guessHistory->nextButton;
        unsigned int tabIndex = static_cast<unsigned int>(-1);
        NodeBase* guessNode = guessButton->button;
        if (tab->shiftHeld)
        {
            NodeBase* source = event->sender;
            if (source == lockNode)
            {
                if (historyNext->alpha != 255)
                {
                    NodeBase* target = historyNext;
                    if (historyPrevious->alpha == 255)
                        target = historyPrevious;
                    else
                        target = guessNode;
                    tab->tabIndex = target->GetTabIndex();
                    return;
                }
                tab->tabIndex = historyNext->GetTabIndex();
                return;
            }
            if (source == newGameButton && newGameButton)
            {
                tab->tabIndex = lockNode->GetTabIndex();
                return;
            }
            if (source != exitGameButton || !exitGameButton)
            {
                tab->tabIndex = tabIndex;
                return;
            }
            tab->tabIndex = newGameButton->GetTabIndex();
            return;
        }
        NodeBase* source = event->sender;
        if (source == lockNode)
        {
            NodeBase* target = newGameButton;
            if (target)
            {
                tab->tabIndex = target->GetTabIndex();
                return;
            }
        }
        else if (source == newGameButton && newGameButton)
        {
            NodeBase* target = exitGameButton;
            tab->tabIndex = target->GetTabIndex();
            return;
        }
        else if (source != exitGameButton || !exitGameButton)
        {
            tab->tabIndex = tabIndex;
            return;
        }
        tab->tabIndex = featureSet->GetLeftMostTabIndex();
        return;
    }
    case Event::KeyDown:
    {
        Event_Key* keyEvent = static_cast<Event_Key*>(event);
        switch (keyEvent->key)
        {
        case 27:
        case 32:
        case 13:
        {
            int st = state;
            if (st < 2)
            {
                if (!tipManager->GetIsTipActive())
                {
                    SetState(2);
                    keyEvent->handled = true;
                }
                return;
            }
            if (st == 3)
                StopWinAnimation();
            else if (st == 4)
                StopLoseAnimation();
            return;
        }
        case 17:
            controlHeld = true;
            return;
        case 166:
            ReturnToMainMenu();
            return;
        default:
            return;
        }
    }
    case Event::KeyUp:
    {
        Event_Key* keyEvent = static_cast<Event_Key*>(event);
        if (keyEvent->key == 17)
            controlHeld = false;
        return;
    }
    default:
        return;
    }
}
// FUNCTION: PURBLEPLACE 0x0103fbfc
bool BuildAPurbleGame::LoadGameState(const XmlNode* node)
{
    Log(0x40000u, L"BuildAPurbleGame::LoadGameState()");
    const XmlNode* roundNode = node->XPathElementSearchSingle(L"/RoundData");
    if (!roundNode)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Failed to get the round data node.");
        return false;
    }
    if (!gameSettings->FromXml(roundNode))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Couldn't validate and load the round data.");
        return false;
    }
    unsigned int difficulty = static_cast<unsigned int>(gameSettings->gameDifficulty);
    if (!ApplyTemplateToAllFaces(difficulty, gameSettings->faceTemplateId))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Unable to apply face template diff=%u, id=%u",
            static_cast<unsigned int>(gameSettings->gameDifficulty),
            static_cast<unsigned int>(gameSettings->faceTemplateId));
        return false;
    }
    if (gameSettings->gameDifficulty == 2)
        colorCount->SetCounts(gameSettings->rcrf, gameSettings->rcwf);
    else
        colorCount->SetCount(gameSettings->rcrf);
    colorCount->SkipAnimation();
    colorCount->HideCounts();
    if (!featureSet->FromXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Error loading the feature set");
        return false;
    }
    if (!guessHistory->FromXml(node))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Error loading the history window");
        return false;
    }
    const XmlNode* hiddenNode = node->XPathElementSearchSingle(L"/HiddenFace");
    if (!hiddenNode)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Can't find <HiddenFace> node");
        return false;
    }
    if (!face->FromXml(hiddenNode))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Error loading the hidden face");
        return false;
    }
    face->GetContainer()->SetVisible(false);
    if (curtainNode)
        curtainNode->SetVisible(false);
    curtain->closingSprite->SetVisible(false);
    const XmlNode* guessNode = node->XPathElementSearchSingle(L"/GuessFace");
    if (!guessNode)
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Can't find <GuessFace> node");
        return false;
    }
    if (!winFace->FromXml(guessNode))
    {
        Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Error loading the guess face");
        return false;
    }
    state = 2;
    face->Compare(featureResults, &gameSettings->rcrf, &gameSettings->rcwf, winFace);
    UpdateStatusBar(3);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0103fdac
BuildAPurbleGame::~BuildAPurbleGame()
{
    if (inputRegistered && g_pUserInterface)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->RemoveGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = false;
    }
    CleanupGame();
    if (tipManager && tipManager->tipManager)
        tipManager->tipManager->DestroyTip();
    delete tipManager;
    delete constants;
    delete difficultySettings;
    delete gameSettings;
}

// FUNCTION: PURBLEPLACE 0x0103fe5d
bool BuildAPurbleGame::Show()
{
    resumedDefaultSave = false;
    Log(0x40000u, L"BuildAPurbleGame::Show()");
    if (!inputRegistered)
    {
        g_pUserInterface->AddGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->AddGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = true;
    }
    tipManager->tipManager->AttachGlobalListeners();
    TipManager* tips = tipManager->tipManager;
    tips->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    g_pRenderManager->Render(true);
    Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
    if (!LoadGameUI())
        return false;
    uiParent->SetVisible(true);
    started = false;
    bool gameReady = true;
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
        wcscpy_s(path, 0x104, BAP_SAVE_FILENAME);
        csidl = 0x28;
    }
    if (XmlStash::FileExists(path, csidl) == true)
    {
        XmlNode* file = XmlStash::LoadXMLFile(path, csidl);
        if (file)
        {
            bool shouldLoad;
            if (g_pPurblePlaceManager->settings->autoLoad || fromCommandLine)
            {
                shouldLoad = g_pPurblePlaceManager->previousState != 1;
            }
            else if (g_pPurblePlaceManager->previousState != 1)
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
            if (!shouldLoad)
            {
                gameReady = NewGame(false);
                delete file;
            }
            else if (LoadGameState(file))
            {
                started = true;
                resumedDefaultSave = csidl == 0x28 && !wcscmp(path, BAP_SAVE_FILENAME);
                delete file;
            }
            else
            {
                Log(0x40001u, L"BuildAPurbleGame::Show() - Failed to load saved game.");
                SharedDialogs::CorruptSaveDialog::Show();
                gameReady = NewGame(false);
                delete file;
            }
        }
        else
        {
            Log(0x40001u, L"BuildAPurbleGame::LoadGameState() - Unable to load the stash file: %s", path);
            SharedDialogs::CorruptSaveDialog::Show();
            gameReady = NewGame(false);
            DeleteSavedGameState();
        }
    }
    else
    {
        gameReady = NewGame(false);
    }
    if (!gameReady)
    {
        Log(0x40001u, L"BuildAPurbleGame::OnEnterIntroGameState() - Failed to start a new game.");
        return false;
    }
    GameAudio::Pin(0);
    GameAudio::Pin(1);
    GameAudio::Pin(3);
    GameAudio::Pin(4);
    GameAudio::Pin(5);
    if (started == true)
    {
        SetState(2);
        if (!statsLoaded)
            tipManager->ShowStartGameTip();
    }
    else
    {
        SetState(0);
    }
    curtainActive = false;
    EatUserInputMessages(true, true);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01040151
void BuildAPurbleGame::OnEnterState(int next)
{
    Log(0x40000u, L"BuildAPurbleGame::OnEnterState()::iNewState == %d", next);
    switch (next)
    {
    case 0:
        OnEnterCurtainIntroGameState();
        break;
    case 1:
        OnEnterStageIntroGameState();
        break;
    case 2:
        OnEnterRunGameState();
        break;
    case 3:
        OnEnterWonGameState();
        break;
    case 4:
        OnEnterLoseGameState();
        break;
    case 5:
        g_pPurblePlaceManager->SetState(0);
        break;
    default:
        Log(0x40001u, L"BuildAPurbleGame::OnEnterState(): Invalid State: %d", next);
        break;
    }
}
// FUNCTION: PURBLEPLACE 0x010401e3
int BuildAPurbleGame::OnRunState(int current)
{
    int next = current;
    switch (state)
    {
    case 0:
        if (curtain->activeAnimations <= 0)
            next = 1;
        if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
            next = 2;
        break;
    case 1:
        if (stage->animationCount <= 0 || !g_pPurblePlaceManager->settings->GetPlayAnimations())
            next = 2;
        break;
    case 2:
        next = OnRunGameState();
        break;
    case 3:
        if (!winMovie->playing)
            next = OnWinAnimStop();
        break;
    case 4:
        if (curtain->activeAnimations <= 0 && !colorCount->animating)
            next = OnLoseAnimStop();
        break;
    }
    return next;
}
// FUNCTION: PURBLEPLACE 0x0104b92d
int __stdcall ShowBuildAPurbleGameLoseDialog()
{
    Engine_ToggleCursor(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 225 : 114), g_hWnd,
                                            DialogBAPLoseProc, 2, false, 0x4a1, 0);
    Engine_ToggleCursor(false);
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104c26b
int __stdcall ShowBuildAPurbleGameWonDialog()
{
    Engine_ToggleCursor(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 227 : 112), g_hWnd,
                                            DialogBAPWonProc, 0, false, 0x46c, 0);
    Engine_ToggleCursor(false);
    return result;
}

// FUNCTION: PURBLEPLACE 0x0105b9bd
bool BAPConstants::Init(const XmlNode* node)
{
    maxGuessesINT = node->GetXmlUInt(L"/MaxGuessesINT", maxGuessesINT);
    maxGuessesADV = node->GetXmlUInt(L"/MaxGuessesADV", maxGuessesADV);
    rcrfPoints = node->GetXmlUInt(L"/RCRFPoints", rcrfPoints);
    rcwfPoints = node->GetXmlUInt(L"/RCWFPoints", rcwfPoints);
    initialPoints = node->GetXmlUInt(L"/InitialPoints", initialPoints);
    negHintGuessLimit = node->GetXmlUInt(L"/NegHintGuessLimit", negHintGuessLimit);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105ba3b
BAPConstants::BAPConstants()
    : maxGuessesINT(15), maxGuessesADV(15), rcrfPoints(10), rcwfPoints(5), initialPoints(100), negHintGuessLimit(4)
{
    for (unsigned int i = 0; i < 15; ++i)
    {
        arrays[0].Add(g_bapConstantsA[i]);
        arrays[1].Add(g_bapConstantsB[i]);
        arrays[2].Add(g_bapConstantsC[i]);
    }
}
// FUNCTION: PURBLEPLACE 0x0105bac5
void BAPGeneralData::ResetToDefault()
{
    version = 5;
    ZeroMemory(highScores, sizeof highScores);
    ZeroMemory(scoreDates, sizeof scoreDates);
    ZeroMemory(gamesPlayed, sizeof gamesPlayed);
    ZeroMemory(gamesWon, sizeof gamesWon);
    ZeroMemory(guessAverage, sizeof guessAverage);
    difficulty = 0;
}
// FUNCTION: PURBLEPLACE 0x0105bb1a
void BAPRoundData::ResetToDefault()
{
    version = 13;
    guesses = 0;
    gameDifficulty = 0;
    faceTemplateId = 0;
    timePlaying = 0.0f;
    rcrf = 0;
    rcwf = 0;
    gamePoints = 0;
    numHints = 0;
    hintBonus = 0;
    finalScore = 0;
}

// FUNCTION: PURBLEPLACE 0x0105bb44
bool BAPRoundData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"RoundData");
    if (!root)
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, SettingsXml::versionKey, static_cast<unsigned int>(version)))
    {
        Log(0x40001u, L"ComfyCakesRoundData::ToXml() - Failed to create the version node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", static_cast<unsigned int>(gameDifficulty)))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the difficulty node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"NumGuesses", guesses))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the number of guesses node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"FaceTemplateID", static_cast<unsigned int>(faceTemplateId)))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the face template id node.");
        return false;
    }
    if (!SerializableData::AppendFloat(root, L"TimePlaying", timePlaying))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the time playing node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"RCRF", rcrf))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the RCRF node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"RCWF", rcwf))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the RCWF node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"GamePoints", gamePoints))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the game points node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"NumHints", numHints))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the num hints node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"HintBonus", hintBonus))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the hint bonus node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"FinalScore", finalScore))
    {
        Log(0x40001u, L"BAPRoundData::ToXml() - Failed to create the final score node.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105bcac
BAPGeneralData::BAPGeneralData()
{
    ResetToDefault();
}
// FUNCTION: PURBLEPLACE 0x0105bcba
bool BAPGeneralData::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"GeneralData");
    if (!root)
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, SettingsXml::versionKey, version))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to record the version number.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Difficulty", static_cast<unsigned int>(difficulty)))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to record the difficulty.");
        return false;
    }
    if (!AppendUIntArray2(root, L"HighScores", reinterpret_cast<unsigned int (*)[5]>(highScores), 3u, 5u))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the high scores array.");
        return false;
    }
    if (!AppendUInt64Array2(root, L"ScoreDates", reinterpret_cast<unsigned __int64 (*)[5]>(scoreDates), 3u, 5u))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the time array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesPlayed", gamesPlayed, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the games played array.");
        return false;
    }
    if (!SerializableData::AppendUIntArray(root, L"GamesWon", gamesWon, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the games won array.");
        return false;
    }
    if (!SerializableData::AppendFloatArray(root, L"GuessAverage", guessAverage, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::ToXml() - Failed to create the average guess array.");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105bdd4
BAPRoundData::BAPRoundData()
{
    ResetToDefault();
}

// GLOBAL: PURBLEPLACE 0x01008664
const wchar_t BuildAPurbleGame::BAP_SAVE_FILENAME[] = L"Purble Shop.PurbleShopSave-ms";

// FUNCTION: PURBLEPLACE 0x0105bde2
bool BAPRoundData::FromXml(const XmlNode* node)
{
    if (node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff) != 13)
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Tried to load save data from an invalid version.");
        return false;
    }
    unsigned int difficulty = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (difficulty > 2)
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Invalid difficulty level in save file.");
        return false;
    }
    unsigned int maxGuesses = g_pBuildAPurbleGame->constants->maxGuessesINT;
    if (difficulty == 2)
        maxGuesses = g_pBuildAPurbleGame->constants->maxGuessesADV;
    unsigned int guessesValue = node->GetXmlUInt(L"/NumGuesses", 0xffffffff);
    if (difficulty && guessesValue >= maxGuesses)
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Invalid number of guesses in save file.");
        return false;
    }
    unsigned int faceTemplate = node->GetXmlUInt(L"/FaceTemplateID", 0xffffffff);
    if (faceTemplate >= g_pBuildAPurbleGame->history[difficulty].count)
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Invalid face template id in the save file.");
        return false;
    }
    unsigned int rcrfValue = node->GetXmlUInt(L"/RCRF", 0xffffffff);
    unsigned int rcwfValue = node->GetXmlUInt(L"/RCWF", 0xffffffff);
    static const unsigned int colorLimits[3] = {3, 4, 5};
    if (rcrfValue + rcwfValue > colorLimits[difficulty])
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Invalid RCRF/RCWF pair in the save file.");
        return false;
    }
    float timePlayingValue = node->GetXmlFloat(L"/TimePlaying", 0.0f);
    if (timePlayingValue < 0.0f)
    {
        Log(0x40001u, L"BAPRoundData::FromXml() - Timer information in save file invalid.");
        return false;
    }
    unsigned int gamePointsValue = node->GetXmlUInt(L"/GamePoints", 0xffffffff);
    unsigned int numHintsValue = node->GetXmlUInt(L"/NumHints", 0xffffffff);
    unsigned int hintBonusValue = node->GetXmlUInt(L"/HintBonus", 0xffffffff);
    unsigned int finalScoreValue = node->GetXmlUInt(L"/FinalScore", 0xffffffff);
    timePlaying = timePlayingValue;
    guesses = guessesValue;
    faceTemplateId = static_cast<int>(faceTemplate);
    rcrf = rcrfValue;
    rcwf = rcwfValue;
    gamePoints = gamePointsValue;
    numHints = numHintsValue;
    finalScore = finalScoreValue;
    version = 13;
    gameDifficulty = static_cast<int>(difficulty);
    hintBonus = hintBonusValue;
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105bfa4
bool BAPGeneralData::FromXml(const XmlNode* node)
{
    unsigned int loadedVersion = node->GetXmlUInt(SettingsXml::versionPath, 0xffffffff);
    if (loadedVersion != 5)
    {
        Log(0x40001u,
            L"BAPGeneralData::FromXml() - Tried to load settings from an invalid version. Required version: %u, Loaded version: %u",
            5u, loadedVersion);
        return false;
    }
    unsigned int difficulty = node->GetXmlUInt(L"/Difficulty", 0xffffffff);
    if (difficulty > 2)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Invalid difficulty level in save file.");
        return false;
    }
    const XmlNode* highScores = node->XPathElementSearchSingle(L"/HighScores");
    if (!highScores)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to find the high scores arrays.");
        return false;
    }
    unsigned int newScores[15];
    if (!FillUIntArray2(highScores, reinterpret_cast<unsigned int (*)[5]>(newScores), 3u, 5u))
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to parse the high scores array.");
        return false;
    }
    const XmlNode* scoreDates = node->XPathElementSearchSingle(L"/ScoreDates");
    if (!scoreDates)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to find the high score date arrays.");
        return false;
    }
    unsigned __int64 newDates[15];
    if (!FillUInt64Array2(scoreDates, reinterpret_cast<unsigned __int64 (*)[5]>(newDates), 3u, 5u))
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to parse the high score date array.");
        return false;
    }
    const XmlNode* gamesPlayed = node->XPathElementSearchSingle(L"/GamesPlayed");
    if (!gamesPlayed)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to find the games played array.");
        return false;
    }
    unsigned int played[3];
    if (!SerializableData::FillUIntArray(gamesPlayed, played, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::FromString() - Failed to parse the games played array.");
        return false;
    }
    const XmlNode* gamesWon = node->XPathElementSearchSingle(L"/GamesWon");
    if (!gamesWon)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to find the games won array.");
        return false;
    }
    unsigned int won[3];
    if (!SerializableData::FillUIntArray(gamesWon, won, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to parse the games won array.");
        return false;
    }
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (won[i] > played[i])
        {
            Log(0x40001u, L"BAPGeneralData::FromXml() - Invalid number of games won in save file.");
            return false;
        }
    }
    const XmlNode* guessAverage = node->XPathElementSearchSingle(L"/GuessAverage");
    if (!guessAverage)
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to find the average guesses array.");
        return false;
    }
    float average[3];
    if (!SerializableData::FillFloatArray(guessAverage, average, 3u))
    {
        Log(0x40001u, L"BAPGeneralData::FromXml() - Failed to parse the average guesses array.");
        return false;
    }
    version = 5;
    this->difficulty = static_cast<int>(difficulty);
    memcpy(this->highScores, newScores, sizeof(this->highScores));
    memcpy(this->scoreDates, newDates, sizeof(this->scoreDates));
    for (unsigned int i = 0; i < 3; ++i)
    {
        this->gamesPlayed[i] = played[i];
        this->gamesWon[i] = won[i];
        this->guessAverage[i] = average[i];
    }
    return true;
}
