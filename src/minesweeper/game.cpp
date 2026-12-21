#include <new>
#include <time.h>
#include <math.h>
#include <wchar.h>
#include <string.h>
#include <windows.h>
#include "game.h"
#include "board.h"
#include "uiboardcanvas.h"
#include "uitile.h"
#include "uidialogs.h"
#include "serialxml.h"
#include "globals.h"
#include "strings.h"
#include "util.h"
#include "error.h"
#include "mslog.h"
#include "../purbleplace/xmlnode.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/timer.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/widgets.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"

bool Game::CanSetAnimationsEnabled()
{
    return !g_pRenderManager->IsRGBRast();
}

// FUNCTION: MINESWEEPER 0x0101729c
void Game::PlaySound(ESound sound, int volume)
{
    if (soundEnabled && !soundPlayed)
    {
        unsigned int handle = 0;
        GameAudio::PlaySoundProto(static_cast<int>(sound), false, &handle);
        GameAudio::SetSoundVolume(static_cast<int>(sound), volume, handle);
        soundPlayed = true;
    }
}

// FUNCTION: MINESWEEPER 0x010172fe
void Game::RandomizeSeedOnTime()
{
    unsigned int now = static_cast<unsigned int>(time(0));
    SetRandomSeed(now);
}

// FUNCTION: MINESWEEPER 0x0101730e
void Game::ToggleChangeSettingsMenus(bool enabled)
{
    if (g_hMainMenu)
    {
        EnableMenuItem(g_hMainMenu, 0x9c42, enabled ? MF_ENABLED : (MF_DISABLED | MF_GRAYED));
        EnableMenuItem(g_hMainMenu, 0x9c44, enabled ? MF_ENABLED : (MF_DISABLED | MF_GRAYED));
    }
}

// FUNCTION: MINESWEEPER 0x01017350
void Game::RequestSkipAnimation()
{
    if (gameState == GameStateWon || (gameState == GameStateLost && canvas))
    {
        winDialogDelay = 0.0f;
        canvas->ClearAnimations();
        GameAudio::StopAllSounds();
    }
}

// FUNCTION: MINESWEEPER 0x01017376
bool Game::RequestFlagToggle()
{
    bool result = false;
    if (canvas && board && gameState == GameStatePlaying)
    {
        NodeBase* focusedNode = g_pUserInterface->GetCurrentFocus();
        if (focusedNode)
        {
            UITile* tile = canvas->FindTileWithBack(focusedNode);
            if (tile)
            {
                canvas->ToggleFlag(tile);
                result = true;
            }
        }
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x010173fc
void Game::CacheSounds()
{
    if (soundEnabled)
    {
        GameAudio::Pin(0);
        if (canSetAnimations && canvas && !canvas->largeBoardLoseSound)
        {
            GameAudio::Pin(5);
            return;
        }
    }
    else
    {
        GameAudio::Unpin(0);
    }
    GameAudio::Unpin(5);
}

// FUNCTION: MINESWEEPER 0x0101743b
void Game::DoNewBoardAnimation()
{
    if (!canSetAnimations || !canvas || !board)
        return;
    int width = board->width;
    int height = board->height;
    PlayNewBoardSound();
    int mode = rand() % 6;
    if (board->width == 9)
        mode += 2;
    int randomFactor = rand() % 10000 + 1;
    for (int x = 0; x < width; ++x)
    {
        int remainingWidth = width - x;
        for (int y = 0, remainingHeight = height; y < height; ++y, --remainingHeight)
        {
            float delay;
            switch (mode)
            {
            case 0:
            {
                int rowTerm = (x % 2) ? remainingWidth : x;
                int colTerm = (y % 2 == 0) ? y : remainingHeight;
                delay = static_cast<float>(static_cast<double>(rowTerm) * 0.6f / static_cast<double>(width) + 0.0 +
                                           0.6f * static_cast<double>(colTerm) / static_cast<double>(height));
                break;
            }
            case 1:
                delay = static_cast<float>(static_cast<double>(rand() % 80) * 0.01f + 0.0);
                break;
            case 2:
                delay = static_cast<float>(static_cast<double>(rand() % 3) * 0.25 + 0.0);
                break;
            case 3:
                delay = static_cast<float>(static_cast<double>(x) * 0.25 / static_cast<double>(width) + 0.0 +
                                           static_cast<double>(y) * 0.5 / static_cast<double>(height));
                break;
            default:
            {
                int distSq = (x - (width - 1) / 2) * (x - width / 2) + (y - (height - 1) / 2) * (y - height / 2);
                float scaled = (distSq * static_cast<float>(randomFactor * 100.0) / (width * height));
                float root = static_cast<float>(sqrt(static_cast<double>(scaled)));
                float wave = static_cast<float>(cos(static_cast<double>(root)));
                delay = static_cast<float>(static_cast<double>(wave) * 0.3f + 0.3f);
                break;
            }
            }
            canvas->getTile(x, y)->SetTopAlpha(0);
            board->StartAlphaAnimation(x, y, delay, true);
        }
    }
}

// FUNCTION: MINESWEEPER 0x01017680
int Game::AttemptReveal(int x, int y)
{
    return board->AttemptReveal(x, y);
}

// FUNCTION: MINESWEEPER 0x0101768e
void __stdcall Game::OnSecondElapsed()
{
    if (Game::G && Game::G->gameState == GameStatePlaying)
    {
        Game::G->board->timeElapsed += 1.0;
        Game::G->canvas->RefreshLabels();
        InvalidateRect(g_hWnd, 0, 0);
    }
}

// FUNCTION: MINESWEEPER 0x010176ca
bool Game::GetCanvasDimensions(int* width, int* height)
{
    bool result = false;
    XmlNode* bottom = g_pXmlManager->GetXml(baseXml->GetXmlStr(strSharedPanelcus, Str(strString)).text);
    XmlNode* top = g_pXmlManager->GetXml(baseXml->GetXmlStr(strSharedPanelcus_0, Str(strString)).text);
    XmlNode* left = g_pXmlManager->GetXml(baseXml->GetXmlStr(strSharedPanelcus_10, Str(strString)).text);
    XmlNode* right = g_pXmlManager->GetXml(baseXml->GetXmlStr(strSharedPanelcus_5, Str(strString)).text);
    unsigned int tileSize = baseXml->GetXmlUInt(strSharedTilesize, 0xffffffffu);
    if (bottom && top && left && right)
    {
        int columns = board->width;
        int w = right->GetXmlUInt(strSourcewidth, 0) + left->GetXmlUInt(strSourcewidth, 0) + columns * tileSize;
        int rows = board->height;
        int h = top->GetXmlUInt(strSourceheight, 0) + bottom->GetXmlUInt(strSourceheight, 0) + rows * tileSize;
        *width = w;
        *height = h;
        result = true;
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x01017882
void Game::CreateScene()
{
    scene = NodeBase::CreateFromType(strBase, 0, true);
    if (!scene)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
        return;
    }
    scene->SetAccessible(false, 0x3b);
}

// FUNCTION: MINESWEEPER 0x010178b2
void Game::SetTipsEnabled(bool enabled)
{
    tipsEnabled = enabled;
    if (!enabled && canvas)
        canvas->HideTip();
}

// FUNCTION: MINESWEEPER 0x010178d1
void Game::SetAnimationsEnabled(bool enabled)
{
    bool value = g_pRenderManager->IsRGBRast() ? false : enabled;
    canSetAnimations = value;
    if (!value && canvas)
        canvas->ClearAnimations();
}

// FUNCTION: MINESWEEPER 0x01017905
void Game::SetUserOptionAnimationsEnabled(bool enabled)
{
    animationsEnabled = enabled;
    SetAnimationsEnabled(enabled);
}

// FUNCTION: MINESWEEPER 0x0101791a
void Game::SetSoundEnabled(bool enabled)
{
    soundEnabled = g_pAudio->GetDS() ? enabled : false;
    CacheSounds();
}

// FUNCTION: MINESWEEPER 0x01017943
void Game::SetUserOptionSoundEnabled(bool enabled)
{
    userOptionSoundEnabled = enabled;
    SetSoundEnabled(enabled);
}

// FUNCTION: MINESWEEPER 0x010179c0
void Game::RequestSetState(EGameState state)
{
    if (canvas)
        canvas->MakeAllTilesDirty();
    switch (gameState)
    {
    case GameStateNone:
        break;
    case GameStatePlaying:
        break;
    case GameStateDone:
        break;
    case GameStateWon:
        ToggleChangeSettingsMenus(true);
        break;
    case GameStateLost:
        ToggleChangeSettingsMenus(true);
        break;
    default:
        StrErr(Str(strUnknownState), true);
        break;
    }
    gameState = state;
    switch (state)
    {
    case GameStateNone:
        break;
    case GameStatePlaying:
        if (canvas)
            canvas->RefreshLabels();
        break;
    case GameStateDone:
        break;
    case GameStateWon:
        if (canvas)
            canvas->RefreshLabels();
        ToggleChangeSettingsMenus(false);
        break;
    case GameStateLost:
        ToggleChangeSettingsMenus(false);
        break;
    default:
        StrErr(Str(strUnknownState), true);
        break;
    }
}

// FUNCTION: MINESWEEPER 0x01017a64
void Game::freeGameRes(bool freeScene)
{
    if (board)
    {
        delete board;
        board = 0;
    }
    if (freeScene)
    {
        if (scene)
        {
            scene->DeleteSelf();
            scene = 0;
            for (unsigned int i = 0; i < gameStyleNames.count; ++i)
            {
                delete gameStyleNames.data[i];
                gameStyleNames.data[i] = 0;
            }
            for (unsigned int i = 0; i < gameStyleThumbnails.count; ++i)
            {
                delete gameStyleThumbnails.data[i];
                gameStyleThumbnails.data[i] = 0;
            }
            for (unsigned int i = 0; i < boardStyleNames.count; ++i)
            {
                delete boardStyleNames.data[i];
                boardStyleNames.data[i] = 0;
            }
            for (unsigned int i = 0; i < boardStyleThumbnails.count; ++i)
            {
                delete boardStyleThumbnails.data[i];
                boardStyleThumbnails.data[i] = 0;
            }
            if (canvas)
            {
                delete canvas;
                canvas = 0;
            }
        }
    }
}

// FUNCTION: MINESWEEPER 0x01017b4b
bool Game::parseXml(Str& text)
{
    baseXml = g_pXmlManager->GetXml(text.text);
    if (!baseXml)
        return false;
    unsigned int count = 0;
    const XmlNode** styles = baseXml->XPathElementSearch(strGamestylesGame, &count);
    unsigned int index = 0;
    if (g_Flowerbed)
    {
        if (count > 1)
            index = 1;
    }
    for (; index < count; ++index)
    {
        bool found = false;
        Str name = XmlUtil::GetAttrAsStr(true, styles[index], strName_0, &found);
        if (found)
        {
            wchar_t* localized = LocalizeMessage(name.text);
            Str* localizedValue = new Str(localized);
            gameStyleNames.Add(localizedValue);
            LocalFree(localized);
            gameStyles.Add(styles[index]);
            Str thumbnail = XmlUtil::GetAttrAsStr(true, styles[index], strThumbnail, &found);
            Str* thumbValue = new Str(thumbnail.text);
            gameStyleThumbnails.Add(thumbValue);
        }
    }
    count = 0;
    const XmlNode** boardStyleNodes = baseXml->XPathElementSearch(strBoardstylesBoa, &count);
    for (unsigned int i = 0; i < count; ++i)
    {
        bool found = false;
        Str name = XmlUtil::GetAttrAsStr(true, boardStyleNodes[i], strName_0, &found);
        if (found)
        {
            wchar_t* localized = LocalizeMessage(name.text);
            Str* localizedValue = new Str(localized);
            boardStyleNames.Add(localizedValue);
            LocalFree(localized);
            boardStyles.Add(boardStyleNodes[i]);
            Str thumbnail = XmlUtil::GetAttrAsStr(true, boardStyleNodes[i], strThumbnail, &found);
            Str* thumbValue = new Str(thumbnail.text);
            boardStyleThumbnails.Add(thumbValue);
        }
    }
    delete styles;
    delete boardStyleNodes;
    return true;
}

// FUNCTION: MINESWEEPER 0x01017dd9
void Game::UpdateMenu()
{
    HMENU menu;
    if (boardStyles.count == 1 && gameStyles.count == 1)
    {
        if (g_bDebugEnabled)
            menu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xa5));
        else
            menu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xa6));
    }
    else
    {
        if (!g_bDebugEnabled)
            return;
        menu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xa4));
    }
    DestroyMenu(GetMenu(g_hWnd));
    SetMenu(g_hWnd, menu);
    DrawMenuBar(g_hWnd);
}

// FUNCTION: MINESWEEPER 0x01017e4a
bool Game::InitUi()
{
    g_bMinesweeperStyle = true;
    Engine_SetBackMode(LoadingBackStyle, 0, true);
    CreateScene();
    canvas = new UIBoardCanvas();
    const XmlNode* gameStyle = gameStyles.data[gameStyleIndex];
    const XmlNode* boardStyle = boardStyles.data[boardStyleIndex];
    if (!canvas->Initialize(baseXml, scene, board, boardStyle, gameStyle))
        return false;
    wchar_t* localized = LocalizeMessage(strA54922AccMinesw);
    g_pRenderManager->root->SetAccessName(localized);
    LocalFree(localized);
    RequestSetState(GameStatePlaying);
    canvas->Refresh(true);
    CacheSounds();
    return true;
}

// FUNCTION: MINESWEEPER 0x01017f08
void Game::ResetCanvas()
{
    if (canvas)
    {
        canvas->Reset(board, boardStyles.data[boardStyleIndex], gameStyles.data[gameStyleIndex],
                      Game::G->board->difficulty, 0, true);
        canvas->Refresh(true);
    }
}

// FUNCTION: MINESWEEPER 0x01017f4c
bool Game::IsReadyForInput()
{
    if (gameState != GameStatePlaying)
        return false;
    if (board == 0)
        return false;
    if (board->animations.count > 0)
        return false;
    if (firstPlay)
        return false;
    return readyForInput ? true : false;
}

// FUNCTION: MINESWEEPER 0x01017f75
void Game::SetTimerEnabled(bool enabled)
{
    if (enabled != timerEnabled)
    {
        timerEnabled = enabled;
        if (enabled)
            Engine_RegisterSecondTimer(OnSecondElapsed);
        else
            Engine_RegisterSecondTimer(0);
    }
}

// FUNCTION: MINESWEEPER 0x01017fda
Game::~Game()
{
    freeGameRes(true);
    if (this == Game::G)
        Game::G = 0;
}

// FUNCTION: MINESWEEPER 0x01018056
void Game::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(strGame, true);
    xml->ToXML(3, strSaveversion_0);
    gameStats.ToXML(xml);
    xml->ToXML(firstPlay, strFirstplay);
    xml->ToXML(autoContinueSaveGames, strAutocontinuesa);
    xml->ToXML(userOptionSoundEnabled, strSoundenabled);
    xml->ToXML(animationsEnabled, strAnimationsenab);
    xml->ToXML(questionMarksEnabled, strQuestionmarkse);
    xml->ToXML(tipsEnabled, strTipsenabled);
    xml->ToXML(userPrefersKeyboard, strUserpreferskey);
    xml->ToXML(useRandomArt, strUserandomart);
    xml->ToXML(difficulty, strPreferreddiffi);
    xml->ToXML(customWidth, strCustomwidth);
    xml->ToXML(customHeight, strCustomheight);
    xml->ToXML(customMines, strCustommines);
    xml->ToXML(boardStyleIndex, strBoardstyleinde);
    xml->ToXML(gameStyleIndex, strGamestyleindex);
    xml->ToXML(autoSaveGameOnExit, strAutosavegameon);
    xml->ToXML(winLoseDialogX, strWinlosedialogx);
    xml->ToXML(winLoseDialogY, strWinlosedialogy);
    xml->WriteEndTag(strGame, true);
}

// FUNCTION: MINESWEEPER 0x010181c5
bool Game::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!gameStats.FromXML(xml, node->XPathElementSearchSingle((Str(strSlash) + Str(strGamestats)).text)))
        return false;
    if (!xml->FromXML(firstPlay, node->XPathElementSearchSingle((Str(strSlash) + Str(strFirstplay)).text)))
        return false;
    if (!xml->FromXML(autoContinueSaveGames,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strAutocontinuesa)).text)))
        return false;
    if (!xml->FromXML(userOptionSoundEnabled,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strSoundenabled)).text)))
        return false;
    if (!xml->FromXML(animationsEnabled, node->XPathElementSearchSingle((Str(strSlash) + Str(strAnimationsenab)).text)))
        return false;
    if (!xml->FromXML(questionMarksEnabled,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strQuestionmarkse)).text)))
        return false;
    if (!xml->FromXML(tipsEnabled, node->XPathElementSearchSingle((Str(strSlash) + Str(strTipsenabled)).text)))
        return false;
    unsigned int preferredDifficulty = 0;
    if (!xml->FromXML(userPrefersKeyboard,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strUserpreferskey)).text)))
        return false;
    if (!xml->FromXML(useRandomArt, node->XPathElementSearchSingle((Str(strSlash) + Str(strUserandomart)).text)))
        return false;
    if (!xml->FromXML(preferredDifficulty,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strPreferreddiffi)).text)))
        return false;
    difficulty = static_cast<EDifficulty>(preferredDifficulty);
    if (!xml->FromXML(customWidth, node->XPathElementSearchSingle((Str(strSlash) + Str(strCustomwidth)).text)))
        return false;
    if (!xml->FromXML(customHeight, node->XPathElementSearchSingle((Str(strSlash) + Str(strCustomheight)).text)))
        return false;
    if (!xml->FromXML(customMines, node->XPathElementSearchSingle((Str(strSlash) + Str(strCustommines)).text)))
        return false;
    if (!xml->FromXML(boardStyleIndex, node->XPathElementSearchSingle((Str(strSlash) + Str(strBoardstyleinde)).text)))
        return false;
    if (!xml->FromXML(gameStyleIndex, node->XPathElementSearchSingle((Str(strSlash) + Str(strGamestyleindex)).text)))
        return false;
    if (!xml->FromXML(autoSaveGameOnExit,
                      node->XPathElementSearchSingle((Str(strSlash) + Str(strAutosavegameon)).text)))
        return false;
    if (!xml->FromXML(winLoseDialogX, node->XPathElementSearchSingle((Str(strSlash) + Str(strWinlosedialogx)).text)))
        return false;
    if (!xml->FromXML(winLoseDialogY, node->XPathElementSearchSingle((Str(strSlash) + Str(strWinlosedialogy)).text)))
        return false;
    return true;
}

// FUNCTION: MINESWEEPER 0x01018a02
void Game::Save(bool saveGame, bool saveSettings)
{
    if (saveSettings)
    {
        int boardDifficulty = Game::G->board->difficulty;
        EDifficulty preferredDifficulty = Game::G->difficulty;
        if (preferredDifficulty != static_cast<EDifficulty>(boardDifficulty))
        {
            Game::G->difficulty = static_cast<EDifficulty>(boardDifficulty);
        }
        else if (preferredDifficulty == Custom && boardDifficulty == Custom)
        {
            Game::G->customWidth = Game::G->board->width;
            Game::G->customHeight = Game::G->board->height;
            Game::G->customMines = Game::G->board->mineCount;
        }
    }
    SerialXML settings;
    Game::G->ToXML(&settings);
    if (!settings.WriteFile(settingsFilename, 0x1c, true))
        StrErr(Str(strCouldnTWriteSe), true);
    if (saveGame)
    {
        SerialXML save;
        board->ToXML(&save);
        if (!save.WriteFile(saveGameFilename, 0x28, false))
            StrErr(Str(strCouldnTWriteGa), true);
    }
}

// FUNCTION: MINESWEEPER 0x01018b1a
bool Game::DoesSaveExist()
{
    SerialXML xml;
    return xml.FileExists(saveGameFilename, 0x28);
}

// FUNCTION: MINESWEEPER 0x01018b58
void Game::RemoveSavedGame()
{
    SerialXML xml;
    xml.RemoveFile(saveGameFilename, 0x28);
}

// FUNCTION: MINESWEEPER 0x01018b92
void Game::DisarmBoard()
{
    if (gameState != GameStatePlaying)
        return;
    EDifficulty difficulty = board->difficulty;
    if (difficulty != Custom)
    {
        gameStats.AddNewScore(difficulty, static_cast<int>(_floorf(board->timeElapsed)), true);
        Game::G->Save(false, false);
    }
    RequestSetState(GameStateWon);
    if (soundEnabled)
    {
        GameAudio::ForceLoadResource(1, false);
        PlaySound(static_cast<ESound>(1), 100);
    }
    canvas->DoDisarmAction();
}

// FUNCTION: MINESWEEPER 0x01018c07
void Game::ExplodeBoard()
{
    if (gameState != GameStatePlaying)
        return;
    EDifficulty difficulty = board->difficulty;
    if (difficulty != Custom)
    {
        gameStats.AddNewScore(difficulty, static_cast<int>(_floorf(board->timeElapsed)), false);
        Game::G->Save(false, false);
    }
    if (soundEnabled)
    {
        if (canSetAnimations && canvas && canvas->largeBoardLoseSound)
        {
            if (board->difficulty != Beginner &&
                (board->difficulty != Custom ||
                 (board->width > (EDifficultyToWidth(Intermediate) + EDifficultyToWidth(Beginner)) / 2) ||
                 (board->height > (EDifficultyToHeight(Intermediate) + EDifficultyToHeight(Beginner)) / 2)))
            {
                if (board->difficulty == Intermediate ||
                    (board->difficulty == Custom &&
                     board->width <= (EDifficultyToWidth(Expert) + EDifficultyToWidth(Intermediate)) / 2 &&
                     board->height <= (EDifficultyToHeight(Expert) + EDifficultyToHeight(Intermediate)) / 2))
                {
                    GameAudio::ForceLoadResource(6, false);
                    PlaySound(static_cast<ESound>(6), 100);
                }
                else
                {
                    GameAudio::ForceLoadResource(7, false);
                    PlaySound(static_cast<ESound>(7), 100);
                }
            }
            else
            {
                GameAudio::ForceLoadResource(5, false);
                PlaySound(static_cast<ESound>(5), 100);
            }
        }
        else
        {
            GameAudio::ForceLoadResource(5, false);
            PlaySound(static_cast<ESound>(5), 100);
        }
    }
    if (canSetAnimations)
    {
        RequestSetState(GameStateLost);
        canvas->DoMineExplodeAction();
    }
    else
    {
        RequestSetState(GameStateDone);
        UIDialogs::StartLoseDialog();
    }
}

// FUNCTION: MINESWEEPER 0x01018d9a
void __stdcall Game::PrintFatalErrorAndQuit(int errorCode)
{
    DialogHelper::ShowMessageBox(0x66, errorCode, 1, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
    if (Game::G)
    {
        delete Game::G;
        Game::G = 0;
    }
    PostQuitMessage(1);
}

// FUNCTION: MINESWEEPER 0x01018dda
void Game::RebuildCanvas()
{
    if (canvas)
    {
        delete canvas;
        canvas = 0;
    }
    canvas = new UIBoardCanvas();
    const XmlNode* gameStyle = gameStyles.data[gameStyleIndex];
    const XmlNode* boardStyle = boardStyles.data[boardStyleIndex];
    if (!canvas->Initialize(baseXml, scene, board, boardStyle, gameStyle))
        PrintFatalErrorAndQuit(0x69);
    else
        ResetCanvas();
}

// FUNCTION: MINESWEEPER 0x01018e63
bool Game::SetArt(int gameStyle, int boardStyle, bool rebuildCanvas)
{
    if (gameStyle == gameStyleIndex && boardStyle == boardStyleIndex)
        return false;
    boardStyleIndex = boardStyle;
    gameStyleIndex = gameStyle;
    if (rebuildCanvas)
    {
        int reveals = board->revealsAttempted;
        board->revealsAttempted = 1;
        RebuildCanvas();
        board->revealsAttempted = reveals;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x01018eae
bool Game::RandomizeArt(bool rebuildCanvas)
{
    int gameStyle = GetRandom(0, static_cast<int>(gameStyles.count) - 1);
    int boardStyle = GetRandom(0, static_cast<int>(boardStyles.count) - 1);
    return SetArt(gameStyle, boardStyle, rebuildCanvas);
}

// FUNCTION: MINESWEEPER 0x01018ee6
bool Game::Load(bool loadSettings, bool loadGame, bool chooseDifficulty)
{
    int width = board ? board->width : customWidth;
    int height = board ? board->height : customHeight;
    int mines = board ? board->mineCount : customMines;
    EDifficulty difficulty = board ? board->difficulty : this->difficulty;
    bool reloadCanvas = false;

    if (!loadGame)
    {
        SerialXML settingsXml;
        if (settingsXml.FileExists(settingsFilename, 0x1c))
        {
            if (settingsXml.ReadFile(settingsFilename, 0x1c, false))
            {
                const XmlNode* version = settingsXml.root->XPathElementSearchSingle(strSaveversion);
                if (version)
                {
                    wchar_t* text = version->GetNodeValue();
                    bool differs = !Str(text).Equals(Str::FromNumber(3));
                    if (differs)
                    {
                        settingsXml.RemoveFile(settingsFilename, 0x1c);
                    }
                    else if (FromXML(&settingsXml, settingsXml.root))
                    {
                        if (useRandomArt && loadSettings)
                        {
                            RandomizeArt(false);
                            reloadCanvas = true;
                        }
                    }
                    else
                    {
                        StrErr(Str(strXmlSettingsLoa), true);
                        settingsXml.RemoveFile(settingsFilename, 0x1c);
                        PrintFatalErrorAndQuit(0x6d);
                    }
                    delete text;
                }
                else
                {
                    settingsXml.RemoveFile(settingsFilename, 0x1c);
                }
            }
            else
            {
                settingsXml.RemoveFile(settingsFilename, 0x1c);
            }
        }
    }

    bool loaded = false;
    bool failed = false;
    bool corrupt = false;
    SerialXML saveXml;
    wchar_t destination[0x104];
    unsigned long csidl = 0;
    if (!GetCommandLineFilename(destination, 0x104))
    {
        wcscpy_s(destination, 0x104, saveGameFilename);
        csidl = 40;
    }
    else if (!wcschr(destination, L'\\') && !wcschr(destination, L'/') && !wcschr(destination, L':'))
    {
        csidl = 40;
    }

    if (loadGame && saveXml.FileExists(destination, csidl) && !CheckCommandLineArg(strNewgame))
    {
        if (!saveXml.ReadFile(destination, csidl, false))
        {
            saveXml.RemoveFile(destination, csidl);
            corrupt = true;
        }
        else
        {
            const XmlNode* version = saveXml.root->XPathElementSearchSingle(strSaveversion);
            if (!version)
            {
                saveXml.RemoveFile(destination, csidl);
                Log(0x40000u, strNoVersionExist);
                corrupt = true;
            }
            else
            {
                wchar_t* text = version->GetNodeValue();
                bool differs = !Str(text).Equals(Str::FromNumber(3));
                if (differs)
                {
                    saveXml.RemoveFile(destination, csidl);
                    failed = true;
                    Log(0x40000u, (Str(strSettingsSaveDi) + Str(version->GetNodeValue()) + Str(strVs) +
                                   Str::FromNumber(3) + Str(strCreatingNew))
                                      .text);
                }
                else
                {
                    bool useSave = autoContinueSaveGames || GetCommandLineFilename(0, 0);
                    if (!autoContinueSaveGames && !GetCommandLineFilename(0, 0))
                    {
                        UIDialogs::LoadOldBoard = false;
                        UIDialogs::StartLoadBoardDialog(g_hWnd);
                        useSave = UIDialogs::LoadOldBoard;
                    }
                    if (useSave)
                    {
                        board->ResetBoard();
                        if (board->FromXML(&saveXml, saveXml.root) && board->Validate())
                        {
                            if (board->GetNumTilesActuallyPlayed() > 0)
                                SetTimerEnabled(true);
                            reloadCanvas = true;
                            resumedDefaultSave = csidl == 40 && !wcscmp(destination, saveGameFilename);
                            loaded = true;
                        }
                        else
                        {
                            StrErr(Str(strXmlSettingsLoa), true);
                            saveXml.RemoveFile(destination, csidl);
                            delete board;
                            board = 0;
                            failed = true;
                        }
                    }
                }
                delete text;
            }
        }
    }

    if (corrupt)
    {
        SharedDialogs::CorruptSaveDialog::Show();
        if (chooseDifficulty)
            UIDialogs::StartChooseDifficultyDialog();
        EDifficulty newDifficulty = this->difficulty;
        int newWidth, newHeight, newMines;
        if (newDifficulty == Custom)
        {
            newWidth = customWidth;
            newHeight = customHeight;
            newMines = customMines;
        }
        else
        {
            newWidth = EDifficultyToWidth(newDifficulty);
            newHeight = EDifficultyToHeight(newDifficulty);
            newMines = EDifficultyToMineCount(newDifficulty);
        }
        delete board;
        board =
            new Board(newDifficulty, newWidth, newHeight, newMines, static_cast<unsigned int>(time(0)), -1, -1, false);
        reloadCanvas = true;
        if (reloadCanvas)
            ResetCanvas();
        return loaded;
    }

    if (!loaded)
    {
        if (failed)
            SharedDialogs::CorruptSaveDialog::Show();
        if (chooseDifficulty)
            UIDialogs::StartChooseDifficultyDialog();
        EDifficulty newDifficulty = this->difficulty;
        int newWidth, newHeight, newMines;
        if (newDifficulty == Custom)
        {
            newWidth = customWidth;
            newHeight = customHeight;
            newMines = customMines;
        }
        else
        {
            newWidth = EDifficultyToWidth(newDifficulty);
            newHeight = EDifficultyToHeight(newDifficulty);
            newMines = EDifficultyToMineCount(newDifficulty);
        }
        if (chooseDifficulty || newDifficulty != difficulty || newWidth != width || newHeight != height ||
            newMines != mines || !board)
        {
            delete board;
            board = new Board(newDifficulty, newWidth, newHeight, newMines, static_cast<unsigned int>(time(0)), -1, -1,
                              false);
            reloadCanvas = true;
        }
    }
    if (reloadCanvas)
        ResetCanvas();
    return loaded;
}

// FUNCTION: MINESWEEPER 0x010195de
bool Game::initLogic(Str gameXmlParam)
{
    if (!parseXml(gameXmlParam))
        return false;
    Load(true, false, false);
    return true;
}

// FUNCTION: MINESWEEPER 0x01019623
void Game::Reset(bool resetGame, bool restartLast, bool unused)
{
    SetTimerEnabled(false);
    bool reloadedBoard = false;
    if (!restartLast && board)
    {
        if (board->revealsAttempted > 0 && Game::G->gameState == GameStatePlaying)
        {
            if (board->difficulty != Custom)
            {
                gameStats.AddNewScore(board->difficulty, static_cast<int>(_floorf(board->timeElapsed)), false);
                Game::G->Save(false, false);
            }
        }
    }
    EDifficulty diff = difficulty;
    winDialogDelay = 1.0f;
    int width, height, mines;
    if (restartLast && board)
    {
        diff = board->difficulty;
        width = board->width;
        height = board->height;
        mines = board->mineCount;
    }
    else if (diff == Custom)
    {
        width = customWidth;
        height = customHeight;
        mines = customMines;
    }
    else
    {
        width = EDifficultyToWidth(diff);
        height = EDifficultyToHeight(diff);
        mines = EDifficultyToMineCount(diff);
    }
    if (restartLast && board)
    {
        int firstX = board->firstClickX;
        int firstY = board->firstClickY;
        unsigned int seed = board->randSeed;
        delete board;
        board = new Board(diff, width, height, mines, seed, firstX, firstY, true);
        board->revealsAttempted = 0;
        RandomizeSeedOnTime();
        reloadedBoard = true;
    }
    else
    {
        delete board;
        board = new Board(diff, width, height, mines, static_cast<unsigned int>(time(0)), -1, -1, false);
    }
    newHighScore = false;
    if (useRandomArt && RandomizeArt(true))
    {
    }
    else if (resetGame)
    {
        if (animationsEnabled)
            canvas->SetAllTilesTopAlpha(0);
        ResetCanvas();
    }
    if (resetGame)
    {
        RequestSetState(GameStatePlaying);
        canvas->Refresh(true);
        DoNewBoardAnimation();
    }
    if (reloadedBoard)
        canvas->ShowTipMessage(const_cast<wchar_t*>(strRestart));
    if (unused)
    {
        g_pUserInterface->ProcessMouseMove(true);
        Engine_ResetTimer();
    }
    if (restartLast)
        board->revealsAttempted = 1;
    boardChanged = false;
    resumedDefaultSave = false;
}

// FUNCTION: MINESWEEPER 0x0101985b
void Game::Update(float deltaTime)
{
    if (!readyForInput)
    {
        if (!Load(false, true, firstPlay))
            DoNewBoardAnimation();
        if (firstPlay)
        {
            canvas->ShowTipMessage(const_cast<wchar_t*>(strStart));
            firstPlay = false;
        }
        RequestSetState(GameStatePlaying);
        readyForInput = true;
    }
    else
    {
        if (soundResetCounter % 3 == 0 || GetRandom(1, 2) == 1)
        {
            soundPlayed = false;
            soundResetCounter = 1;
        }
        else
        {
            ++soundResetCounter;
        }
        board->Update(0.033333335f, canvas);
        if (gameState == GameStatePlaying)
        {
            if (!timerEnabled && board->GetNumTilesActuallyPlayed() > 0)
            {
                SetTimerEnabled(true);
                OnSecondElapsed();
            }
            canvas->Update();
        }
        else if (gameState == GameStateWon)
        {
            if (canvas->IsDisarmComplete())
            {
                if (winDialogDelay <= 0.0f)
                {
                    canvas->Refresh(true);
                    RequestSetState(GameStateDone);
                    UIDialogs::StartWinDialog();
                }
                else
                {
                    winDialogDelay -= 0.033333335f;
                }
            }
            else
            {
                canvas->CheckForMineDisarm();
            }
        }
        else if (gameState == GameStateLost)
        {
            if (canvas->IsMineTripComplete())
            {
                canvas->Refresh(true);
                RequestSetState(GameStateDone);
                UIDialogs::StartLoseDialog();
            }
        }
    }
}

// FUNCTION: MINESWEEPER 0x010199ac
Game::Game()
{
    Game::G = this;
    winLoseDialogX = -1;
    winLoseDialogY = -1;
    board = 0;
    canvas = 0;
    scene = 0;
    timerEnabled = false;
    gameState = GameStateDone;
    boardStyleIndex = 0;
    gameStyleIndex = 0;
    boardChanged = false;
    resumedDefaultSave = false;
    firstPlay = true;
    useRandomArt = false;
    autoContinueSaveGames = false;
    autoSaveGameOnExit = false;
    soundPlayed = false;
    soundResetCounter = 0;
    soundEnabled = true;
    canSetAnimations = true;
    userOptionSoundEnabled = true;
    animationsEnabled = true;
    questionMarksEnabled = true;
    tipsEnabled = true;
    userPrefersKeyboard = false;
    difficulty = Beginner;
    customWidth = EDifficultyToWidth(difficulty);
    customHeight = EDifficultyToHeight(difficulty);
    customMines = EDifficultyToMineCount(difficulty);
    RandomizeSeedOnTime();
    Reset(false, false, false);
    RequestSetState(GameStateNone);
    readyForInput = false;
    newHighScore = false;
}

// FUNCTION: MINESWEEPER 0x01019ade
void Game::RequestStartNewGame()
{
    if (Game::G->board->revealsAttempted > 0 && gameState == GameStatePlaying)
        UIDialogs::StartNewGameDialog();
    else
        Reset(true, false, true);
}

// FUNCTION: MINESWEEPER 0x01019b03
void Game::RestartLast()
{
    Reset(true, true, true);
}

// FUNCTION: MINESWEEPER 0x01019b0f
Game* __stdcall Game::SafeGetSingleton()
{
    if (!Game::G)
    {
        Game::G = new Game();
        if (!Game::G || !Game::G->initLogic(Str(gameXml)))
            PrintFatalErrorAndQuit(0x67);
    }
    return Game::G;
}

// FUNCTION: MINESWEEPER 0x0101aae4
void Game::AddLoss()
{
    Board* currentBoard = board;
    gameStats.AddNewScore(currentBoard->difficulty, static_cast<int>(_floorf(currentBoard->timeElapsed)), false);
}
