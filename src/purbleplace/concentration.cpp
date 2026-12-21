#include "victory.h"
#include "concentration.h"
#include "stringconstants.h"
#include <time.h>
#include "xmlnode.h"
#include "conrounddata.h"
#include "widgets.h"
#include "../runtime/oberlib/logging.h"
#include "engine.h"
#include "../runtime/oberlib/dialog.h"
#include "handlers.h"
#include "tips.h"
#include "nodebase.h"
#include "xmlstash.h"
#include "board.h"
#include "concentrationui.h"
#include "audio.h"
#include "engine.h"
#include "../runtime/oberlib/dialog.h"
#include "handlers.h"
#include "tips.h"

static int __stdcall ShowConcentrationGameWonDialog();
static int __stdcall ShowConcentrationGameLoseDialog();

extern bool g_bDebugEnabled;

static void __stdcall DialogCONLose_OnInit(HWND window);
static void __stdcall DialogCONLose_OnCommand(HWND window, int command);
static INT_PTR CALLBACK DialogCONWonProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
static void __stdcall DialogCONWon_OnCommand(HWND window, int command);
bool __stdcall DialogCONWon_OnInit(int* rankOut, HWND hDlg);
static HFONT g_wonDialogBoldFont;
static int g_wonDialogRank;
extern const wchar_t emptyPath[];

// GLOBAL: PURBLEPLACE 0x0102c078
const wchar_t ConcentrationGame::CON_SAVE_FILENAME[] = L"Purble Pairs.PurblePairsSave-ms";

// GLOBAL: PURBLEPLACE 0x0102c100
const wchar_t ConcentrationGame::CON_BACKGROUND_FILENAME[] = L"UI\\Concentration\\hearts.xml";

// GLOBAL: PURBLEPLACE 0x010ba3a0
ConcentrationGame* g_pConcentrationGame;

// GLOBAL: PURBLEPLACE 0x010ba850
XmlManager* g_pXmlManager;

// FUNCTION: PURBLEPLACE 0x01044507
__declspec(noinline) unsigned int ConcentrationGame::GetGameDifficulty()
{
    return round->difficulty;
}

// FUNCTION: PURBLEPLACE 0x010605c4
bool ConcentrationGame::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x8000000u, L"ConcentrationGame::Init()::pXML == %u", node);
    Log(0x8000000u, L"ConcentrationGame::Init()::pParent == %u", parent);
    gameRoot = parent;
    gameXml = node;
    CONTipManager* tips = new CONTipManager();
    tipManager = tips;
    tips->Init(L"UI\\Concentration\\Tips.xml", gameRoot);
    return InitGame(node, parent);
}
// FUNCTION: PURBLEPLACE 0x01060643
void ConcentrationGame::Cleanup()
{
    Log(0x8000000u, L"ConcentrationGame::Cleanup()");
    if (!Engine_IsMediaCenter())
    {
        Engine_SetStatusBarText(1, emptyPath);
        Engine_SetStatusBarText(2, emptyPath);
        Engine_SetStatusBarText(0x300, emptyPath);
    }
    CleanupGame();
}

// FUNCTION: PURBLEPLACE 0x0106068c
bool ConcentrationGame::LoadGameUI()
{
    Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
    if (uiInitialized == true)
        return true;
    background = NodeBase::Create(CON_BACKGROUND_FILENAME, gameRoot);
    if (!background)
    {
        Log(0x400001u, L"%s - %s", L"Board::Init()", L"Failed to load up the background sprite.");
        Cleanup();
        return false;
    }
    const XmlNode* node = gameXml->XPathElementSearchSingle(L"/ReturnToMainMenu");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to find the return to main menu button node.");
        Cleanup();
        return false;
    }
    sideButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(node, gameRoot));
    if (!sideButton)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to load the return to main menu button.");
        Cleanup();
        return false;
    }
    IEventListener* listener = static_cast<IEventListener*>(this);
    sideButton->AddListener(listener);
    sideButton->handlesDirectionalFocus = true;
    sideButton->tabStop = true;

    node = gameXml->XPathElementSearchSingle(L"/MatchCountLabel");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()", L"Failed to find the match label button node.");
        Cleanup();
        return false;
    }
    matchCountLabel = PurblePlaceUILoader::LoadLabel(node, gameRoot);
    if (!matchCountLabel)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()", L"Failed to load the match count label.");
        Cleanup();
        return false;
    }

    node = gameXml->XPathElementSearchSingle(L"/NewGameLabel");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to find the new game label button node.");
        Cleanup();
        return false;
    }
    newGameLabel = static_cast<NodeBase*>(PurblePlaceUILoader::LoadLabel(node, gameRoot));
    if (!newGameLabel)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()", L"Failed to load the new game label.");
        Cleanup();
        return false;
    }

    node = gameXml->XPathElementSearchSingle(L"/NewGame");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to find the return to new game button node.");
        Cleanup();
        return false;
    }
    topLeft = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(node, gameRoot));
    if (!topLeft)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to load the return to new game button.");
        Cleanup();
        return false;
    }

    node = gameXml->XPathElementSearchSingle(L"/ExitGameLabel");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to find the return to main menu button node.");
        Cleanup();
        return false;
    }
    exitGameLabel = static_cast<NodeBase*>(PurblePlaceUILoader::LoadLabel(node, gameRoot));
    if (!exitGameLabel)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to load the return to main menu button.");
        Cleanup();
        return false;
    }

    node = gameXml->XPathElementSearchSingle(L"/ExitGame");
    if (!node)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to find the return to main menu button node.");
        Cleanup();
        return false;
    }
    topRight = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(node, gameRoot));
    if (!topRight)
    {
        Log(0x8000001u, L"%s - %s", L"ConcentrationGame::InitGameUI()",
            L"Failed to load the return to main menu button.");
        Cleanup();
        return false;
    }

    if (Engine_IsMediaCenter())
    {
        if (IsRTL())
        {
            topLeft->SetPosition(549, topLeft->y);
            newGameLabel->SetPosition(549, newGameLabel->y);
            topRight->SetPosition(0, topRight->y);
            exitGameLabel->SetPosition(0, exitGameLabel->y);
        }
        topLeft->tabStop = true;
        topLeft->handlesDirectionalFocus = true;
        topRight->tabStop = true;
        topRight->handlesDirectionalFocus = true;
        topLeft->AddListener(listener);
        topRight->AddListener(listener);

        wchar_t* text = LocalizeMessage(L"|58057|CON_UI|Matches Left: %1!d!", 99);
        matchCountLabel->SetText(text);
        unsigned int textWidth, textHeight;
        matchCountLabel->GetTextSize(&textWidth, &textHeight);
        unsigned int buttonWidth, buttonHeight;
        topLeft->GetLayoutSize(&buttonWidth, &buttonHeight);
        matchCountLabel->SetText(emptyPath);
        if (textWidth + 2 * buttonWidth > 800)
        {
            unsigned int labelX = ((800 - textWidth) >> 1) - 10;
            matchCountLabel->SetSize(textWidth + 20, matchCountLabel->height);
            matchCountLabel->SetPosition(labelX, matchCountLabel->y);
            topLeft->SetSize(labelX, topLeft->height);
            newGameLabel->SetSize(labelX, newGameLabel->height);
            topRight->SetSize(labelX, topRight->height);
            exitGameLabel->SetSize(labelX, exitGameLabel->height);
            unsigned int rightX = 800 - labelX;
            NodeBase* rightLabel;
            if (IsRTL())
            {
                topLeft->SetPosition(rightX, topLeft->y);
                rightLabel = newGameLabel;
            }
            else
            {
                topRight->SetPosition(rightX, topRight->y);
                rightLabel = exitGameLabel;
            }
            rightLabel->SetPosition(rightX, rightLabel->y);
        }
    }
    else
    {
        if (topLeft)
        {
            topLeft->DeleteSelf();
            topLeft = 0;
        }
        if (topRight)
        {
            topRight->DeleteSelf();
            topRight = 0;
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
        if (matchCountLabel)
        {
            matchCountLabel->DeleteSelf();
            matchCountLabel = 0;
        }
    }
    g_pUserInterface->SetInitialTabOverride(listener);
    return true;
}

// FUNCTION: PURBLEPLACE 0x010609fe
void ConcentrationGame::FreeGameUI()
{
    if (g_pUserInterface)
    {
        g_pUserInterface->ClearFocusAndLastFocus();
        g_pUserInterface->SetInitialTabOverride(0);
    }
    if (uiInitialized)
    {
        if (tipManager)
            tipManager->FreeUI();
        if (board)
            board->FreeUI();
        if (topLeft)
            topLeft->DeleteSelf();
        topLeft = 0;
        if (topRight)
            topRight->DeleteSelf();
        topRight = 0;
        if (newGameLabel)
            newGameLabel->DeleteSelf();
        newGameLabel = 0;
        if (exitGameLabel)
            exitGameLabel->DeleteSelf();
        exitGameLabel = 0;
        if (background)
            background->DeleteSelf();
        background = 0;
        if (sideButton)
            sideButton->DeleteSelf();
        sideButton = 0;
        if (matchCountLabel)
            matchCountLabel->DeleteSelf();
        matchCountLabel = 0;
    }
    if (!Engine_IsMediaCenter())
    {
        Engine_SetStatusBarText(0x301, emptyPath);
        Engine_SetStatusBarText(0x302, emptyPath);
        Engine_SetStatusBarText(0x300, emptyPath);
    }
    uiInitialized = false;
}
// FUNCTION: PURBLEPLACE 0x01060ad2
void ConcentrationGame::CleanupGame()
{
    displayedClicks = 0;
    displayedPoints = 0;
    FreeGameUI();
}

// FUNCTION: PURBLEPLACE 0x01060ae2
bool ConcentrationGame::Hide()
{
    Log(0x8000000u, L"ConcentrationGame::Hide()");
    GameAudio::StopAllSounds();
    tipManager->tipManager->DestroyTip();
    tipManager->tipManager->RemoveGlobalListeners();
    if (inputRegistered)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->RemoveGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = false;
    }
    gameRoot->SetVisible(false);
    FreeGameUI();
    return true;
}
// FUNCTION: PURBLEPLACE 0x01060b4f
void ConcentrationGame::SetLocked(bool locked)
{
    Log(0x8000000u, L"ConcentrationGame::SetLocked()::bLocked == ", locked);
    if (locked == true)
        g_pUserInterface->SetFocus(0);
    NodeBase* node = board->container;
    unsigned int role = node->GetAccessRole();
    node->SetAccessible(locked, role);
}

// FUNCTION: PURBLEPLACE 0x01060b9e
void ConcentrationGame::SetHasGameStarted(bool value)
{
    started = value;
}

// FUNCTION: PURBLEPLACE 0x01060bad
bool ConcentrationGame::GetHasGameStarted()
{
    return started;
}

// FUNCTION: PURBLEPLACE 0x01060bb1
bool ConcentrationGame::GetHasGameEnded()
{
    return state == 2 || state == 3;
}

// FUNCTION: PURBLEPLACE 0x01060bc5
void ConcentrationGame::OnLeaveState(int previous)
{
    int state = previous;
    Log(0x8000000u, L"ConcentrationGame::OnLeaveState()::iOldState == %d", state);
    if (state < 0 || state > 4)
        Log(0x8000001u, L"ConcentrationGame::OnLeaveState(): Invalid State: %d", state);
}
// FUNCTION: PURBLEPLACE 0x01060c02
void ConcentrationGame::OnEnterIntroGameState()
{
    Log(0x8000000u, L"ConcentrationGame::OnEnterIntroGameState()");
    SetLocked(true);
}

// FUNCTION: PURBLEPLACE 0x01060c23
void ConcentrationGame::OnEnterRunGameState()
{
    Log(0x8000000u, L"ConcentrationGame::OnEnterRunGameState()");
    SetLocked(false);
}
// FUNCTION: PURBLEPLACE 0x01060c44
void ConcentrationGame::OnEnterLoseGameState()
{
    Log(0x8000000u, L"ConcentrationGame::OnEnterLoseGameState()");
    GameAudio::PlaySoundProto(0x6F, false, 0);
    board->professor->DisplayLose();
}
// FUNCTION: PURBLEPLACE 0x01060c71
void ConcentrationGame::OnWinAnimStop()
{
    Log(0x8000000u, L"ConcentrationGame::OnWinAnimStop()");
    g_pRenderManager->Render(true);
    ShowConcentrationGameWonDialog();
}

// FUNCTION: PURBLEPLACE 0x01060c94
bool ConcentrationGame::LoadGameState(const XmlNode* node)
{
    Log(0x8000000u, L"ConcentrationGame::LoadGameState()");
    const XmlNode* roundNode = node->XPathElementSearchSingle(L"/RoundData");
    if (!roundNode)
    {
        Log(0x8000001u, L"ConcentrationGame::LoadGameState() - Failed to get the round data node.");
        return false;
    }
    if (!round->FromXml(roundNode))
    {
        Log(0x8000001u, L"ConcentrationGame::LoadGameState() - Couldn't validate and load the round data.");
        return false;
    }
    if (!board->FromXml(node))
    {
        Log(0x8000001u, L"ConcentrationGame::LoadBoard() - Failed to serialize the board data.");
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01060d05
bool ConcentrationGame::LoadGameStats()
{
    Log(0x400000u, L"ConcentrationGame::LoadGameStats()");
    XmlNode* file = XmlStash::LoadXMLFile(L"ConcentrationScoresAndSettings.xml", 0x1c);
    if (!file)
    {
        Log(0x8000001u, L"ConcentrationGame::LoadGameStats() - Failed to load the general data.");
        return false;
    }
    const XmlNode* node = file->XPathElementSearchSingle(L"/GeneralData");
    if (!node)
    {
        Log(0x8000001u, L"ConcentrationGame::LoadGameStats() - Couldn't get the general data node.");
        delete file;
        return false;
    }
    if (!general->FromXml(node))
    {
        Log(0x8000001u, L"ConcentrationGame::LoadGameStats() - Couldn't validate and load the general data buffer.");
        general->ResetToDefault();
        delete file;
        return false;
    }
    bool result;
    if (tipManager->FromXml(file))
    {
        result = true;
    }
    else
    {
        Log(0x40001u, L"ConcentrationGame::LoadGameStats() - Error loading the tip manager data");
        result = false;
    }
    delete file;
    return result;
}
// FUNCTION: PURBLEPLACE 0x01060dcc
bool ConcentrationGame::DeleteSavedGameState()
{
    Log(0x8000000u, L"ConcentrationGame::DeleteSavedGameState()");
    return XmlStash::RemoveFile(CON_SAVE_FILENAME, 0x28);
}
// FUNCTION: PURBLEPLACE 0x01060dea
bool ConcentrationGame::SaveGameState()
{
    Log(0x8000000u, L"ConcentrationGame::SaveGameState()");
    if (!general || !round)
    {
        Log(0x8000001u, L"ConcentrationGame::SaveGame() - Missing stash object(s)");
        return false;
    }
    if (round->GetTimeLeft() <= 0)
        round->SetTimeLeft(1);
    XmlNode* node = new XmlNode();
    node->SetNodeName(L"ConcentrationSaveGame");
    if (!board->ToXml(node))
    {
        Log(0x8000001u, L"ConcentrationGame::SaveGame() - Failed to serialize the board data.");
        if (node)
            delete node;
        return false;
    }
    if (!round->ToXml(node))
    {
        Log(0x8000001u, L"ConcentrationGame::SaveGame() - Failed to serialize the round data.");
        if (node)
            delete node;
        return false;
    }
    if (!XmlStash::SaveXMLFile(CON_SAVE_FILENAME, node, 0x28, false))
    {
        Log(0x8000001u, L"ConcentrationGame::SaveGame() - Failed to save out the round data stash.");
        if (node)
            delete node;
        return false;
    }
    if (node)
        delete node;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01060ee9
bool ConcentrationGame::SaveGameStats()
{
    Log(0x400000u, L"ConcentrationGame::SaveGeneralData()");
    XmlNode* node = new XmlNode();
    node->SetNodeName(L"SettingsData");
    if (!general->ToXml(node))
    {
        Log(0x400001u, L"ConcentrationGame::SazeStats() - Failed to serialize the general data.");
        if (node)
            delete node;
        return false;
    }
    if (!tipManager->ToXml(node))
    {
        Log(0x400001u, L"ConcentrationGame::SaveGame() - Error saving the tip manager data");
        if (node)
            delete node;
        return false;
    }
    if (!XmlStash::SaveXMLFile(L"ConcentrationScoresAndSettings.xml", node, 0x1c, true))
    {
        Log(0x400001u, L"ConcentrationGame::SaveGeneralData() - Failed to save out the stats.");
        if (node)
            delete node;
        return false;
    }
    if (node)
        delete node;
    return true;
}

// FUNCTION: PURBLEPLACE 0x01060faf
void ConcentrationGame::NewLevel()
{
    board->InitLevel(true);
    board->InitUI(true, gameRoot);
}

// FUNCTION: PURBLEPLACE 0x01060fd2
void ConcentrationGame::UpdateStatusBar()
{
    if (g_pPurblePlaceManager->state != 3)
        return;
    if (Engine_IsMediaCenter())
    {
        if (static_cast<unsigned int>(state) <= 1)
        {
            int cardsLeft = round->GetCardsLeft();
            wchar_t* text;
            if (cardsLeft)
                text = LocalizeMessage(L"|58057|CON_UI|Matches Left: %1!d!", round->GetCardsLeft() >> 1);
            else
                text = LocalizeMessage(L"|58057|CON_UI|Matches Left: %1!d!", 0);
            matchCountLabel->SetText(text);
        }
    }
    else
    {
        if (round->GetPoints() != displayedPoints || !round->GetPoints())
        {
            unsigned int points = round->GetPoints();
            wchar_t* text = LocalizeMessage(L"|63775|CON_UI|Score: %1!d!", points);
            displayedPoints = round->GetPoints();
            if (text)
            {
                if (round->GetPoints())
                    Engine_SetStatusBarText(0x301, text);
                else
                    Engine_SetStatusBarText(1, text);
                LocalFree(text);
            }
        }
        if (round->GetClicks() != displayedClicks)
        {
            unsigned int clicks = round->GetClicks();
            wchar_t* text = LocalizeMessage(L"|51843|CON_UI|Tiles Turned: %1!d!", clicks);
            displayedClicks = round->GetClicks();
            if (text)
            {
                Engine_SetStatusBarText(2, text);
                LocalFree(text);
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010610dc
void ConcentrationGame::ReturnToMainMenu()
{
    if (started != true || GetHasGameEnded())
    {
        SetState(4);
        return;
    }
    board->ForceSneakHide();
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
            Log(0x8000000u, L"ConcentrationGame::ReturnToMainMenu(): Unable to save the statistics of the game");
        if (!SaveGameState())
            Log(0x8000001u, L"ConcentrationGame::HandleEvent(): Unable to save the state of the game");
        SetState(4);
    }
}

// FUNCTION: PURBLEPLACE 0x010611ec
bool ConcentrationGame::SavedGameExists()
{
    return XmlStash::FileExists(CON_SAVE_FILENAME, 0x28);
}

// FUNCTION: PURBLEPLACE 0x010611f9
ConcentrationGame::ConcentrationGame()
    : board(0), general(0), round(0), recordedWinState(0), gameXml(0), gameRoot(0), uiInitialized(false), sideButton(0),
      topRight(0), topLeft(0), exitGameLabel(0), newGameLabel(0), matchCountLabel(0), tipManager(0),
      uiLoader(new ConUILoader()), displayedClicks(static_cast<unsigned int>(-1)), displayedPoints(0),
      boardInitialized(0), statsMissing(false), loadedStats(false), started(false), inputRegistered(false),
      background(0)
{
    state = 4;
    general = new ConGeneralData();
    round = new ConRoundData(general);
}
// FUNCTION: PURBLEPLACE 0x010612fe
int ConcentrationGame::GetDifficulty()
{
    return general->difficulty;
}

// FUNCTION: PURBLEPLACE 0x01061308
bool ConcentrationGame::SetDifficulty(int value)
{
    general->difficulty = value;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0106131f
ConcentrationGame::~ConcentrationGame()
{
    if (inputRegistered && g_pUserInterface)
    {
        g_pUserInterface->RemoveGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->RemoveGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = false;
    }
    Cleanup();
    delete uiLoader;
    delete board;
    delete round;
    delete general;
    delete tipManager;
    if (gameRoot)
        gameRoot->DeleteSelf();
}

// FUNCTION: PURBLEPLACE 0x010613bc
bool ConcentrationGame::InitGame(const XmlNode* node, NodeBase* parent)
{
    Log(0x8000000u, L"ConcentrationGame::InitGame()::pXML == %u", node);
    Log(0x8000000u, L"ConcentrationGame::InitGame()::pParent == %u", parent);
    loadedStats = LoadGameStats();
    statsMissing = !loadedStats;
    board = new Board();
    return true;
}

// FUNCTION: PURBLEPLACE 0x01061438
void ConcentrationGame::OnGameExit(bool save)
{
    Log(0x8000000u, L"ConcentrationGame::OnGameExit()");
    if (started == true)
    {
        if (!SaveGameStats())
            Log(0x8000001u, L"ConcentrationGame::OnGameExit(): Unable to save the statistics of the game");
        if (state == 1 && save == true && !SaveGameState())
            Log(0x8000001u, L"ConcentrationGame::OnGameExit(): Unable to save the state of the game");
    }
}

// FUNCTION: PURBLEPLACE 0x0106149f
void ConcentrationGame::Update(float deltaTime)
{
    RunStateMachine();
    if (state != 4)
    {
        sideButton->MoveToFront();
        UpdateStatusBar();
        if (g_bDebugEnabled)
        {
            HMENU menu = GetMenu(g_hWnd);
            int timeLeft = round->GetTimeLeft();
            wchar_t* text = LocalizeMessage(L"|String|Debug Time|Time Left: %1!d!", timeLeft / 30);
            ModifyMenuW(menu, 0x9CF0u, 0, 0x9CF0u, text);
        }
        if (board)
            board->Update(deltaTime);
    }
}

// FUNCTION: PURBLEPLACE 0x01061526
void ConcentrationGame::ResetStatistics()
{
    if (!general)
    {
        Log(0x8000001u, L"ConcentrationGame::ResetStatistics() - Settings data is NULL");
        return;
    }
    for (unsigned int mode = 0; mode < 3; ++mode)
    {
        for (unsigned int place = 0; place < 5; ++place)
        {
            general->highScores[mode][place] = 0;
            general->scoreDates[mode][place] = 0;
        }
        general->turnAverage[mode] = 0;
        general->gamesPlayed[mode] = 0;
        general->gamesWon[mode] = 0;
        general->percentWon[mode] = 0;
        general->tilesMatched[mode] = 0;
        general->tilesTurned[mode] = 0;
    }
    if (!SaveGameStats())
        Log(0x8000001u, L"ConcentrationGame::ResetStatistics() - Failed to save erased stats out to disk.");
}

// FUNCTION: PURBLEPLACE 0x010615bc
bool ConcentrationGame::NewGame(bool unused)
{
    resumedDefaultSave = false;
    Log(0x8000000u, L"ConcentrationGame::NewGame()");
    started = false;
    round->difficulty = general->difficulty;
    if (!boardInitialized)
    {
        board->Init(gameXml);
        boardInitialized = true;
    }
    board->InitGame(true);
    if (!board->InitUI(true, g_pConcentrationGame->gameRoot))
    {
        Log(0x8000000u, L"Failed to Init UI");
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01061634
void ConcentrationGame::RecordLoss()
{
    Log(0x8000000u, L"ConcentrationGame::RecordLoss()");
    round->UpdateAllGameMatches();
    unsigned int mode = round->difficulty;
    if (mode > 2)
        mode = 2;
    ++general->gamesPlayed[mode];
    if (general->gamesPlayed[mode] > 999999)
        general->gamesPlayed[mode] = 999999;
    double percent = 0.0;
    if (general->gamesPlayed[mode] > 0)
        percent = static_cast<double>(general->gamesWon[mode]) / static_cast<double>(general->gamesPlayed[mode]) *
                  percentScale;
    general->percentWon[mode] = static_cast<unsigned int>(percent);
    if (!SaveGameStats())
        Log(0x8000001u, L"ConcentrationGame::RecordLoss() - Unable to save the statistics of the game");
}

// FUNCTION: PURBLEPLACE 0x010616f3
void ConcentrationGame::OnUserEndedGame()
{
    Log(0x8000000u, L"ConcentrationGame::OnUserEndedGame()");
    if (started == true && !GetHasGameEnded())
        RecordLoss();
    board->CleanUpGame();
}

// FUNCTION: PURBLEPLACE 0x01061728
int ConcentrationGame::OnRunState(int current)
{
    int next = current;
    switch (state)
    {
    case 0:
        next = 1;
        break;
    case 1:
        next = 1;
        break;
    }
    return next;
}

// FUNCTION: PURBLEPLACE 0x01061742
void ConcentrationGame::OnEnterWonGameState()
{
    if (recordedWinState != state)
    {
        round->UpdateAllGameMatches();
        Log(0x8000000u, L"ConcentrationGame::OnEnterWonGameState()");
        round->CalcRoundTimeBonus();
        round->CalcEndGame();
        unsigned int mode = round->difficulty;
        if (mode > 2)
            mode = 2;
        ++general->gamesPlayed[mode];
        ++general->gamesWon[mode];
        if (general->gamesPlayed[mode] > 999999)
            general->gamesPlayed[mode] = 999999;
        if (general->gamesWon[mode] > 999999)
            general->gamesWon[mode] = 999999;
        int finalScore = round->GetFinalScore();
        __time64_t now;
        _time64(&now);
        if (finalScore > 0)
        {
            if (finalScore > static_cast<int>(general->highScores[mode][4]))
            {
                general->highScores[mode][4] = static_cast<unsigned int>(finalScore);
                general->scoreDates[mode][4] = now;
                for (int i = 4; i > 0; --i)
                {
                    if (general->highScores[mode][i] < general->highScores[mode][i - 1])
                        break;
                    unsigned int tmpScore = general->highScores[mode][i - 1];
                    general->highScores[mode][i - 1] = general->highScores[mode][i];
                    general->highScores[mode][i] = tmpScore;
                    __int64 tmpDate = general->scoreDates[mode][i - 1];
                    general->scoreDates[mode][i - 1] = general->scoreDates[mode][i];
                    general->scoreDates[mode][i] = tmpDate;
                }
            }
        }
        general->tilesMatched[mode] += round->GetAllGameMatches();
        general->tilesTurned[mode] += round->GetClicks();
        double percent = 0.0;
        if (general->gamesPlayed[mode] > 0)
            percent = static_cast<double>(general->gamesWon[mode]) / static_cast<double>(general->gamesPlayed[mode]) *
                      percentScale;
        general->percentWon[mode] = static_cast<unsigned int>(percent);
        int turns = 0;
        if (general->tilesMatched[mode] > 0)
        {
            double ratio =
                static_cast<double>(general->tilesTurned[mode]) / static_cast<double>(general->gamesWon[mode]);
            turns = static_cast<int>(ratio) + ((ratio - static_cast<int>(ratio)) >= 0.5);
        }
        general->turnAverage[mode] = static_cast<unsigned int>(turns);
        if (!SaveGameStats())
            Log(0x8000000u, L"ConcentrationGame::OnEnterWonGameState(): Unable to save the statistics of the game");
        board->progress->DisplayFinal();
        board->professor->DisplayWin();
    }
}

// FUNCTION: PURBLEPLACE 0x010619f9
void ConcentrationGame::OnLoseAnimStop()
{
    Log(0x8000000u, L"ConcentrationGame::OnLoseAnimStop()");
    RecordLoss();
    g_pRenderManager->Render(true);
    ShowConcentrationGameLoseDialog();
}

// FUNCTION: PURBLEPLACE 0x01061a29
void ConcentrationGame::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::ButtonClick:
    {
        if (state != 1)
            return;
        NodeBase* source = event->sender;
        if (source == sideButton)
        {
            ReturnToMainMenu();
            return;
        }
        if (source == topLeft)
            SendMessageW(g_hWnd, 0x111u, 0x9CDBu, 0);
        else if (source == topRight)
            SendMessageW(g_hWnd, 0x111u, 0x9C4Au, 0);
        break;
    }
    case Event::MouseDown:
    {
        Board* boardPtr = board;
        if (boardPtr)
        {
            if (!boardPtr->introDone || state == 2 || state == 3 || boardPtr->jar->exploding == 1)
            {
                boardPtr->introStopped = true;
            }
            Event_Mouse* mouseEvent = static_cast<Event_Mouse*>(event);
            if (mouseEvent->button == 1 && Engine_IsMediaCenter())
            {
                Engine_ShowContextMenu(true, 0, 0);
                mouseEvent->handled = true;
            }
        }
        break;
    }
    case Event::FocusGetNodeAtDir:
    {
        NodeBase* source = event->sender;
        Event_FocusGetNodeAtDir* focusEvent = static_cast<Event_FocusGetNodeAtDir*>(event);
        unsigned int tabIndex = static_cast<unsigned int>(-1);
        NodeBase* side = sideButton;
        NodeBase* right = topRight;
        NodeBase* left = topLeft;
        Board* boardPtr = board;
        if (source == side)
        {
            int direction = focusEvent->direction;
            if (direction == 2)
            {
                tabIndex = boardPtr->GetTabIndex();
            }
            else if (direction == 3)
            {
                SneakPeakArea* sneak = boardPtr->sneak;
                tabIndex = sneak->GetTabIndex();
                if (tabIndex == static_cast<unsigned int>(-1))
                    tabIndex = boardPtr->GetTabIndex();
            }
            else if (direction > 1)
            {
                tabIndex = static_cast<unsigned int>(-1);
            }
            else if (Engine_IsMediaCenter())
            {
                tabIndex = topRight->GetTabIndex();
            }
            else
            {
                tabIndex = boardPtr->GetTabIndex();
            }
        }
        else if (source == right)
        {
            int direction = focusEvent->direction;
            switch (direction)
            {
            case 1:
            case 3:
                if (IsRTL())
                    tabIndex = topLeft->GetTabIndex();
                else
                    tabIndex = sideButton->GetTabIndex();
                break;
            case 0:
                tabIndex = boardPtr->GetTabIndex();
                break;
            case 2:
                if (!IsRTL())
                    tabIndex = topLeft->GetTabIndex();
                else
                    tabIndex = sideButton->GetTabIndex();
                break;
            default:
                tabIndex = static_cast<unsigned int>(-1);
                break;
            }
        }
        else if (source == left)
        {
            int direction = focusEvent->direction;
            switch (direction)
            {
            case 1:
            case 2:
                if (!IsRTL())
                {
                    tabIndex = boardPtr->sneak->GetTabIndex();
                }
                else
                {
                    tabIndex = topRight->GetTabIndex();
                }
                break;
            case 0:
                tabIndex = boardPtr->GetTabIndex();
                break;
            case 3:
                if (IsRTL())
                {
                    tabIndex = boardPtr->sneak->GetTabIndex();
                }
                else
                {
                    tabIndex = topRight->GetTabIndex();
                }
                break;
            default:
                tabIndex = static_cast<unsigned int>(-1);
                break;
            }
        }
        focusEvent->tabIndex = tabIndex;
        break;
    }
    case Event::FocusGetNextTabNode:
    {
        NodeBase* source = event->sender;
        Event_FocusGetNextTabNode* focusEvent = static_cast<Event_FocusGetNextTabNode*>(event);
        NodeBase* side = sideButton;
        NodeBase* right = topRight;
        NodeBase* left = topLeft;
        Board* boardPtr = board;
        unsigned int tabIndex = static_cast<unsigned int>(-1);
        if (source == side)
        {
            if (focusEvent->shiftHeld)
            {
                tabIndex = boardPtr->GetTabIndex();
            }
            else if (right)
            {
                tabIndex = topLeft->GetTabIndex();
            }
            else
            {
                tabIndex = boardPtr->sneak->GetTabIndex();
                if (tabIndex == static_cast<unsigned int>(-1))
                    tabIndex = boardPtr->GetTabIndex();
            }
        }
        else if (source == right)
        {
            if (focusEvent->shiftHeld)
            {
                tabIndex = topLeft->GetTabIndex();
            }
            else
            {
                tabIndex = boardPtr->sneak->GetTabIndex();
                if (tabIndex == static_cast<unsigned int>(-1))
                    tabIndex = boardPtr->GetTabIndex();
            }
        }
        else if (source == left)
        {
            NodeBase* node = side;
            if (!focusEvent->shiftHeld)
                node = right;
            tabIndex = node->GetTabIndex();
        }
        focusEvent->tabIndex = tabIndex;
        break;
    }
    case Event::KeyDown:
    {
        Event_Key* keyEvent = static_cast<Event_Key*>(event);
        short key = keyEvent->key;
        if (key == 166)
        {
            ReturnToMainMenu();
            return;
        }
        if (key == 13)
        {
            Board* boardPtr = board;
            if (state == 2 || state == 3 || boardPtr->jar->exploding == 1 || !boardPtr->introDone)
            {
                boardPtr->introStopped = true;
            }
        }
        return;
    }
    default:
        return;
    }
}

// FUNCTION: PURBLEPLACE 0x01061c98
bool ConcentrationGame::Show()
{
    resumedDefaultSave = false;
    Log(0x8000000u, L"ConcentrationGame::Show()");
    if (!inputRegistered)
    {
        g_pUserInterface->AddGlobalKeyHandler(static_cast<IEventListener*>(this));
        g_pUserInterface->AddGlobalMouseHandler(static_cast<IEventListener*>(this));
        inputRegistered = true;
    }
    tipManager->tipManager->AttachGlobalListeners();
    tipManager->tipManager->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    g_pRenderManager->Render(true);
    g_pRenderManager->SetBack(0);
    g_pRenderManager->SetBackground(true, 0);
    if (!LoadGameUI())
        return false;
    gameRoot->SetVisible(true);
    started = false;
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
        wcscpy_s(path, 0x104, CON_SAVE_FILENAME);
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
                shouldLoad = g_pPurblePlaceManager->previousState != 3;
            }
            else if (g_pPurblePlaceManager->previousState != 3)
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
                bool newGame = NewGame(false);
                delete file;
                if (!newGame)
                {
                    Log(0x8000001u, L"ConcentrationGame::OnEnterIntroGameState() - Failed to start a new game.");
                    return false;
                }
            }
            else if (LoadGameState(file))
            {
                resumedDefaultSave = csidl == 0x28 && !wcscmp(path, CON_SAVE_FILENAME);
                delete file;
            }
            else
            {
                Log(0x8000001u, L"ConcentrationGame::Show() - Failed to load saved game.");
                SharedDialogs::CorruptSaveDialog::Show();
                delete file;
                if (!NewGame(false))
                {
                    Log(0x8000001u, L"ConcentrationGame::OnEnterIntroGameState() - Failed to start a new game.");
                    return false;
                }
            }
        }
        else
        {
            Log(0x8000001u, L"ConcentrationGame::LoadGameState() - Unable to load the stash file: %s",
                CON_SAVE_FILENAME);
            SharedDialogs::CorruptSaveDialog::Show();
            DeleteSavedGameState();
            if (!NewGame(false))
            {
                Log(0x8000001u, L"ConcentrationGame::OnEnterIntroGameState() - Failed to start a new game.");
                return false;
            }
        }
    }
    else if (!NewGame(false))
    {
        Log(0x8000001u, L"ConcentrationGame::OnEnterIntroGameState() - Failed to start a new game.");
        return false;
    }
    if (started == true)
        SetState(1);
    else
        SetState(0);
    statsMissing = false;
    EatUserInputMessages(true, true);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01061f62
void ConcentrationGame::OnEnterState(int next)
{
    Log(0x8000000u, L"ConcentrationGame::OnEnterState()::iNewState == %d", next);
    switch (next)
    {
    case 0:
        OnEnterIntroGameState();
        break;
    case 1:
        OnEnterRunGameState();
        break;
    case 2:
        OnEnterWonGameState();
        break;
    case 3:
        OnEnterLoseGameState();
        break;
    case 4:
        g_pPurblePlaceManager->SetState(0);
        break;
    default:
        Log(0x8000001u, L"ConcentrationGame::OnEnterState(): Invalid State: %d", next);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x010645a9
static void __stdcall DialogCONLose_OnInit(HWND window)
{
    DialogHelper::CenterDialog(window);
    unsigned int difficulty = g_pConcentrationGame->GetGameDifficulty();
    if (difficulty > 2)
        difficulty = 2;
    ConGeneralData* general = g_pConcentrationGame->general;
    bool mce = Engine_IsMediaCenter();
    int value = static_cast<int>(general->gamesPlayed[difficulty]);
    if (mce)
        DialogHelper::SetStaticTextI(
            window, 0x498, L"|57627|CONLOST_MCE|Games played: %1!d!// Shows the total number of games played.", value,
            1);
    else
        DialogHelper::SetStaticTextI(
            window, 0x498, L"|57001|CONLOST|Games played: %1!d!// Shows the total number of games played.", value, 1);
    mce = Engine_IsMediaCenter();
    value = static_cast<int>(general->gamesWon[difficulty]);
    if (mce)
        DialogHelper::SetStaticTextI(window, 0x49b,
                                     L"|53975|CONLOST_MCE|Games won: %1!d!// Shows the number of games won.", value, 1);
    else
        DialogHelper::SetStaticTextI(window, 0x49b, L"|53961|CONLOST|Games won: %1!d!// Shows the number of games won.",
                                     value, 1);
    mce = Engine_IsMediaCenter();
    value = static_cast<int>(general->highScores[difficulty][0]);
    if (mce)
        DialogHelper::SetStaticTextI(
            window, 0x497, L"|60137|CONLOST_MCE|High score: %1!d!// Shows the high score on the game lost dialog.",
            value, 1);
    else
        DialogHelper::SetStaticTextI(
            window, 0x497, L"|63890|CONLOST|High score: %1!d!// Shows the high score on the game lost dialog.", value,
            1);
    mce = Engine_IsMediaCenter();
    value = static_cast<int>(general->turnAverage[difficulty]);
    if (mce)
        DialogHelper::SetStaticTextI(
            window, 0x496,
            L"|58024|CONLOST_MCE|Average tiles turned per game: %1!d!// Used to display the average number of tile turnes.",
            value, 1);
    else
        DialogHelper::SetStaticTextI(
            window, 0x496,
            L"|42197|CONLOST|Average tiles turned per game: %1!d!// Used to display the average number of tile turnes.",
            value, 1);
    mce = Engine_IsMediaCenter();
    value = static_cast<int>(general->percentWon[difficulty]);
    if (mce)
        DialogHelper::SetStaticTextI(
            window, 0x499,
            L"|46038|CONLOST_MCE|Win percentage: %1!d!%%// Shows the percentage lost on the game lost dialog.", value,
            1);
    else
        DialogHelper::SetStaticTextI(
            window, 0x499,
            L"|44448|CONLOST|Win percentage: %1!d!%%// Shows the percentage lost on the game lost dialog.", value, 1);
    bool notMce = !Engine_IsMediaCenter();
    __int64 date = general->scoreDates[difficulty][0];
    if (notMce)
        DialogHelper::SetStaticTextDate(
            window, 0x49a, L"|47045|CONLOST|Date: %1// Shows the date of the high score on the game lost dialog.", date,
            1);
    else
        DialogHelper::SetStaticTextDate(
            window, 0x49a, L"|56859|CONLOST_MCE|Date: %1// Shows the date of the high score on the game lost dialog.",
            date, 1);
    if (!general->highScores[difficulty][0])
    {
        ShowWindow(GetDlgItem(window, 1175), 0);
        ShowWindow(GetDlgItem(window, 1178), 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0106472b
static void __stdcall DialogCONLose_OnCommand(HWND window, int command)
{
    enum Command
    {
        MainMenu = 1180,
        ExitGame = 1181,
        PlayAgain = 1182
    };
    switch (command)
    {
    case MainMenu:
        DialogHelper::DismissDialog(window, MainMenu);
        g_pConcentrationGame->ReturnToMainMenu();
        break;
    case ExitGame:
        DialogHelper::DismissDialog(window, ExitGame);
        PostMessageW(g_hWnd, WM_CLOSE, 0, 0);
        break;
    case IDCANCEL:
    case PlayAgain:
        DialogHelper::DismissDialog(window, PlayAgain);
        g_pConcentrationGame->board->CleanUpGame();
        g_pConcentrationGame->board->CleanUpLevel();
        g_pConcentrationGame->board->InitGame(true);
        g_pConcentrationGame->board->InitUI(true, g_pConcentrationGame->gameRoot);
        g_pConcentrationGame->SetState(1);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x010647dc
static INT_PTR CALLBACK DialogCONLoseProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    switch (message)
    {
    case WM_INITDIALOG:
        DialogCONLose_OnInit(window);
        break;
    case WM_COMMAND:
        DialogCONLose_OnCommand(window, LOWORD(wParam));
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x01064811
static __declspec(noinline) int __stdcall ShowConcentrationGameLoseDialog()
{
    Engine_ToggleCursor(true);
    g_pConcentrationGame->tipManager->tipManager->DestroyLastTip();
    g_pRenderManager->Render(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 234 : 223), g_hWnd,
                                            DialogCONLoseProc, 2, false, 0x4a1, 0);
    Engine_ToggleCursor(false);
    return result;
}

// FUNCTION: PURBLEPLACE 0x01064dce
bool __stdcall DialogCONWon_OnInit(int* rankOut, HWND hDlg)
{
    ConRoundData* roundData = g_pConcentrationGame->round;
    unsigned int YPos = roundData->GetDifficulty();
    *rankOut = static_cast<int>(roundData->GetRank());
    DialogHelper::CenterDialog(hDlg);
    if (YPos > 2)
        YPos = 2;
    HWND dlgItem = GetDlgItem(hDlg, 1132);
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(dlgItem, 0x31u, 0, 0));
    LOGFONTW pv;
    memset(&pv, 0, sizeof(pv));
    if (GetObjectW(font, 92, &pv))
    {
        pv.lfWeight = 700;
        HDC hdc = GetDC(hDlg);
        int height;
        if (Engine_IsMediaCenter())
        {
            int dc = GetDeviceCaps(hdc, 90);
            int size = DialogHelper::GetMCEFontSize(true) + 4;
            height = MulDiv(size, dc, 72);
        }
        else
        {
            int dc = GetDeviceCaps(hdc, 90);
            height = MulDiv(10, dc, 72);
        }
        pv.lfHeight = -height;
        ReleaseDC(hDlg, hdc);
        g_wonDialogBoldFont = CreateFontIndirectW(&pv);
    }
    SendMessageW(GetDlgItem(hDlg, 1132), 0x30u, reinterpret_cast<WPARAM>(g_wonDialogBoldFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1133), 0x30u, reinterpret_cast<WPARAM>(g_wonDialogBoldFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1169), 0x30u, reinterpret_cast<WPARAM>(g_wonDialogBoldFont), 1);

    SetDlgItemInt(hDlg, 1157, roundData->GetClicks(), 0);
    SetDlgItemInt(hDlg, 1156, roundData->GetPoints(), 0);
    if (roundData->IsTimed() && YPos > 0)
    {
        SetDlgItemInt(hDlg, 1161, roundData->GetBonusTime(), 0);
        SetDlgItemInt(hDlg, 1163, g_pConcentrationGame->board->GetRevealDuration(), 1);
    }
    else
    {
        SetDlgItemTextW(hDlg, 1160, emptyPath);
        SetDlgItemTextW(hDlg, 1162, emptyPath);
        SetDlgItemTextW(hDlg, 1161, emptyPath);
        SetDlgItemTextW(hDlg, 1163, emptyPath);
    }
    SetDlgItemInt(hDlg, 1178, roundData->GetFlipBonus(), 0);
    SetDlgItemInt(hDlg, 1183, roundData->GetAvgFlips(), 0);
    SetDlgItemInt(hDlg, 1185, roundData->GetClicks(), 0);

    unsigned int finalScore = roundData->GetFinalScore();
    DialogHelper::SetStaticTextI(hDlg, 0x491,
                                 L"|57409|CONWon|Final Score: %1!d!// Shows the final score on the game won dialog.",
                                 finalScore, 1);
    if (!DialogHelper::SetStaticText(hDlg, 0x46Du, roundData->GetRankTitle()))
        Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit", L"Error updating the final score label");

    ConGeneralData* general = g_pConcentrationGame->general;
    DialogHelper::SetStaticTextI(hDlg, 0x48D,
                                 L"|60339|CONWon|Games played: %1!d!// Shows the total number of games played.",
                                 general->gamesPlayed[YPos], 1);
    DialogHelper::SetStaticTextI(hDlg, 0x494, L"|44134|CONWon|Games won: %1!d!// Shows the total number of games won.",
                                 general->gamesWon[YPos], 1);
    DialogHelper::SetStaticTextI(hDlg, 0x490,
                                 L"|60653|CONWon|High score: %1!d!// Shows the high score on the game won dialog.",
                                 general->highScores[YPos][0], 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x48E,
        L"|61905|ConStats|Average tiles turned per game: %1!d!// Used to display the average number turns per match.",
        general->turnAverage[YPos], 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x48C, L"|54421|CONWon|Win percentage: %1!d!%%// Shows the percentage won on the game won dialog.",
        general->percentWon[YPos], 1);
    __int64 scoreDate = general->scoreDates[YPos][0];
    typedef bool(__stdcall * SetStaticTextDateFn)(HWND, unsigned int, const wchar_t*, __int64, bool);
    return (static_cast<SetStaticTextDateFn>(DialogHelper::SetStaticTextDate))(
               hDlg, 0x48Fu, L"|46696|CONWon|Date: %1// Shows the date of the high score on the game won dialog.",
               scoreDate, true) != 0;
}

// FUNCTION: PURBLEPLACE 0x01065132
__declspec(noinline) static void __stdcall DialogCONWon_OnCommand(HWND window, int command)
{
    enum Command
    {
        MainMenu = 1170,
        ExitGame = 1171,
        PlayAgain = 1182
    };
    switch (command)
    {
    case MainMenu:
        DialogHelper::DismissDialog(window, MainMenu);
        g_pConcentrationGame->ReturnToMainMenu();
        break;
    case ExitGame:
        DialogHelper::DismissDialog(window, ExitGame);
        PostMessageW(g_hWnd, WM_CLOSE, 0, 0);
        break;
    case IDCANCEL:
    case PlayAgain:
        DialogHelper::DismissDialog(window, PlayAgain);
        g_pConcentrationGame->board->CleanUpGame();
        g_pConcentrationGame->board->CleanUpLevel();
        g_pConcentrationGame->board->InitGame(true);
        g_pConcentrationGame->board->InitUI(true, g_pConcentrationGame->gameRoot);
        g_pConcentrationGame->SetState(1);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x010651e5
static INT_PTR CALLBACK DialogCONWonProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_PAINT)
    {
        PaintVictoryRank(hDlg, PurblePairs, g_wonDialogRank);
        return 0;
    }
    if (message == 272)
    {
        DialogCONWon_OnInit(&g_wonDialogRank, hDlg);
        return 1;
    }
    if (message == 273)
    {
        DialogCONWon_OnCommand(hDlg, LOWORD(wParam));
        DeleteObject(reinterpret_cast<HGDIOBJ>(g_wonDialogBoldFont));
        return 1;
    }
    if (message == 312)
    {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        HWND control = reinterpret_cast<HWND>(lParam);
        if (control == GetDlgItem(hDlg, 1133) || control == GetDlgItem(hDlg, 1169))
        {
            SetTextColor(hdc, 0xD54600u);
            SetBkMode(hdc, 1);
            return reinterpret_cast<INT_PTR>(GetStockObject(NULL_BRUSH));
        }
    }
    return 0;
}

// FUNCTION: PURBLEPLACE 0x01065542
static __declspec(noinline) int __stdcall ShowConcentrationGameWonDialog()
{
    Engine_ToggleCursor(true);
    g_pConcentrationGame->tipManager->tipManager->DestroyLastTip();
    g_pRenderManager->Render(true);
    int result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 236 : 221), g_hWnd,
                                            DialogCONWonProc, 0, false, 0x46c, 0);
    Engine_ToggleCursor(false);
    return result;
}
