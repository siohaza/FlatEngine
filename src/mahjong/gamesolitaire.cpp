#include "gamesolitaire.h"
#include "../runtime/oberlib/str_ops.h"
#include "serialxml.h"
#include "uisolitairecanvas.h"
#include "tilegrid.h"
#include "tilesolver.h"
#include "../purbleplace/widgets.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/xmlnode.h"
#include "support.h"
#include "../purbleplace/state.h"
#include "tileinfo.h"
#include <windows.h>
#undef PlaySound
#include <wchar.h>
#include <time.h>

int __stdcall GetRandom(int min, int max);

// GLOBAL: MAHJONG 0x010753ec
GameSolitaire* GameSolitaire::G;
// GLOBAL: MAHJONG 0x01075fcc
// GLOBAL: MAHJONG 0x010753e8
const wchar_t* g_SETTINGS_SAVE_FILENAME;
// GLOBAL: MAHJONG 0x01075408
Str Source(L"Mahjong Titans.MahjongTitansSave-ms");

// FUNCTION: MAHJONG 0x01016602
bool GameSolitaire::CanUndo()
{
    return m_tileGrid && m_tileGrid->CanUndo();
}

// FUNCTION: MAHJONG 0x01016619
void GameSolitaire::PlaySound(ESoundId sound)
{
    if (m_options.effectiveSound)
        GameAudio::PlaySoundProto(sound, false, 0);
}

// FUNCTION: MAHJONG 0x01016633
void GameSolitaire::SetTileAppearance(ETileAppearance appearance)
{
    m_options.tileAppearance = appearance;
    if (m_tileGrid)
        m_tileGrid->UpdateTileAppearance();
}

// FUNCTION: MAHJONG 0x0101664e
void GameSolitaire::SetBackgroundAppearance(EBackgroundAppearance appearance)
{
    m_options.backgroundAppearance = appearance;
    if (m_tileGrid)
        m_tileGrid->UpdateBackgroundAppearance(m_state != 0, false);
}

// FUNCTION: MAHJONG 0x010166be
void GameSolitaire::freeGameRes(bool freeScene)
{
    if (freeScene)
    {
        if (m_scene)
        {
            m_scene->DeleteSelf();
            m_scene = 0;
        }
    }
}

// FUNCTION: MAHJONG 0x010166e1
void GameSolitaire::ShowTip(Str tip)
{
    if (m_options.showTips)
        m_canvas->ShowTipMessage(tip.text);
}

// FUNCTION: MAHJONG 0x01016716
void GameSolitaire::HideCurrentTip()
{
    m_canvas->HideTipMessage();
}

// FUNCTION: MAHJONG 0x0101671e
void GameSolitaire::ScoreGame()
{
    bool won = m_tileGrid->m_won && !m_tileGrid->m_lost;
    if (m_tileGrid->m_modified)
    {
        float elapsed = m_tileGrid->m_elapsed;
        m_stats.AddNewSolitaireScore(static_cast<ELayout>(m_layoutIndex), m_tileGrid->GetScore(), elapsed, won);
    }
}

// FUNCTION: MAHJONG 0x0101676f
void GameSolitaire::EndGame(bool showDialog)
{
    bool won = m_tileGrid->m_won && !m_tileGrid->m_lost;
    if (showDialog && m_state)
    {
        if (won)
            G->PlaySound(static_cast<ESoundId>(8));
        else
            G->PlaySound(static_cast<ESoundId>(9));
        MahjongDialogs::StartWinLoseDialog(won);
    }
}

// FUNCTION: MAHJONG 0x010167b7
void GameSolitaire::SetSolitaireState(ESolitaireState state)
{
    if (!m_state && state)
        g_pUserInterface->ClearFocus();
    m_state = state;
    if (m_tileGrid)
        m_tileGrid->SetSolitaireState(state);
    if (m_canvas)
        m_canvas->SetSolitaireState(state);
    UINT enable = 3;
    if (state == static_cast<ESolitaireState>(0))
    {
        EnableMenuItem(g_hMainMenu, 0x9C54u, enable);
        EnableMenuItem(g_hContextMenu, 0x9C54u, enable);
    }
    else
    {
        EnableMenuItem(g_hMainMenu, 0x9C54u, 0);
        EnableMenuItem(g_hContextMenu, 0x9C54u, 0);
    }
    if (G->CanUndo())
    {
        EnableMenuItem(g_hMainMenu, 0x9C55u, 0);
        EnableMenuItem(g_hContextMenu, 0x9C55u, 0);
    }
    else
    {
        EnableMenuItem(g_hMainMenu, 0x9C55u, enable);
        EnableMenuItem(g_hContextMenu, 0x9C55u, enable);
    }
    if (state == static_cast<ESolitaireState>(1))
    {
        EnableMenuItem(g_hMainMenu, 0x9C56u, 0);
        EnableMenuItem(g_hContextMenu, 0x9C56u, 0);
    }
    else
    {
        EnableMenuItem(g_hMainMenu, 0x9C56u, enable);
        EnableMenuItem(g_hContextMenu, 0x9C56u, enable);
    }
    if (state)
        enable = 0;
    else
        enable = 3;
    EnableMenuItem(g_hMainMenu, 0x9C5Cu, enable);
}

// FUNCTION: MAHJONG 0x010168b8
bool GameSolitaire::Init(const XmlNode* node)
{
    NodeBase* scene = m_scene;
    if (m_tileGrid->Load(node, scene))
        return true;
    return false;
}

// FUNCTION: MAHJONG 0x010168d5
void GameSolitaire::Update(float elapsed)
{
    m_canvas->Update(elapsed);
    m_tileGrid->Update(elapsed);
}

// FUNCTION: MAHJONG 0x01016900
void GameSolitaire::CreateScene()
{
    m_scene = NodeBase::CreateFromType(L"Base", 0, true);
}

// FUNCTION: MAHJONG 0x01016918
bool GameSolitaire::RemoveSaveFile()
{
    return m_xml->RemoveFile(Source.text, 0x28u);
}

// FUNCTION: MAHJONG 0x01016929
bool GameSolitaire::SaveFileExists(const wchar_t* fileName, unsigned long csidl)
{
    return m_xml->FileExists(fileName, csidl);
}

// FUNCTION: MAHJONG 0x01016937
bool GameSolitaire::StatsFileExists()
{
    return m_xml->FileExists(L"MahjongTitansStats.xml", 0x1Cu);
}

// FUNCTION: MAHJONG 0x01016947
void GameSolitaire::SetSoundEnabled(bool enabled)
{
    bool sound = g_pAudio->GetDS() ? enabled : false;
    g_pAudio->SetMasterVolume(sound == true ? 100 : 0);
    m_options.effectiveSound = sound;
    if (m_tileGrid)
        m_tileGrid->CacheSounds();
}

// FUNCTION: MAHJONG 0x01016993
bool GameSolitaire::OptionsFileExists()
{
    return m_xml->FileExists(g_SETTINGS_SAVE_FILENAME, 0x1Cu);
}

// FUNCTION: MAHJONG 0x01016dd2
bool __stdcall Ober_ReadFile(const wchar_t* fileName, unsigned char** buffer, unsigned int* size)
{
    Str path(fileName);
    return Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(path, buffer, size);
}

// FUNCTION: MAHJONG 0x01016e2d
void GameSolitaire::LoadSeedBins()
{
    for (unsigned int i = 0; i < 6; ++i)
    {
        Str path;
        unsigned int size = 0;
        unsigned char* data;
        path.Format(L"UI/Board/LayoutSeeds/Layout%dSeeds.bin", i);
        if (Ober_ReadFile(path.text, &data, &size) && size > 0)
        {
            unsigned int count = size >> 2;
            m_seedBins[i] = new Array<int>(16);
            m_seedBins[i]->Reserve(count);
            m_seedBins[i]->count = count;
            int* destination = m_seedBins[i]->data;
            memcpy(destination, data, size);
            delete[] data;
        }
    }
}

// FUNCTION: MAHJONG 0x01016f06
void GameSolitaire::SetShowTips(bool show)
{
    m_options.showTips = show;
    if (!show)
        m_canvas->HideTipMessage();
}

// FUNCTION: MAHJONG 0x01016f21
bool GameSolitaire::LoadGame()
{
    SetSolitaireState(static_cast<ESolitaireState>(1));
    g_pRenderManager->Render(true);
    m_xml->Reset();
    wchar_t destination[260];
    unsigned int csidl = 0;
    if (!GetCommandLineFilename(destination, 0x104u))
    {
        wcscpy_s(destination, 0x104u, Source.text);
        csidl = 40;
    }
    else if (!wcschr(destination, L'\\') && !wcschr(destination, L'/') && !wcschr(destination, L':'))
    {
        csidl = 40;
    }
    if (m_xml->ReadFile(destination, csidl))
    {
        XmlNode* root = m_xml->root;
        bool result = FromXML(m_xml, root);
        if (result)
        {
            m_resumedDefaultSave = csidl == 0x28 && !wcscmp(destination, Source.text);
            m_tileGrid->SetTimerEnabled(true);
            m_tileGrid->m_modified = true;
            m_tileGrid->UpdateAccessibility();
        }
        return result;
    }
    return false;
}

// FUNCTION: MAHJONG 0x01017017
void GameSolitaire::SaveGame()
{
    m_xml->Reset();
    ToXML(m_xml);
    m_xml->WriteFile(Source.text, 0x28u, false);
}

// FUNCTION: MAHJONG 0x01017042
void GameSolitaire::SaveStats()
{
    m_xml->Reset();
    m_stats.ToXML(m_xml);
    m_xml->WriteFile(L"MahjongTitansStats.xml", 0x1Cu, true);
}

// FUNCTION: MAHJONG 0x0101706c
void GameSolitaire::SaveOptions()
{
    m_xml->Reset();
    m_options.ToXML(m_xml);
    m_xml->WriteFile(g_SETTINGS_SAVE_FILENAME, 0x1Cu, true);
}

// FUNCTION: MAHJONG 0x010170ed
bool GameSolitaire::RestartGame(bool newLayout, bool recreateGrid, bool findMatches, bool resumeSavedGame)
{
    if (m_restartRequested)
    {
        m_restartRequested = false;
        SetSolitaireState(static_cast<ESolitaireState>(0));
        newLayout = true;
    }
    if (recreateGrid)
    {
        m_canvas->DestroyLastTip();
        g_pRenderManager->Render(true);
        UserInterface* ui = g_pUserInterface;
        ui->lastHoverNode = 0;
        ui->mouseDownNodes[0] = 0;
        ui->mouseDownNodes[1] = 0;
        ui->mouseDownNodes[2] = 0;
        if (m_tileGrid)
            delete m_tileGrid;
        m_tileGrid = 0;
        m_tileGrid = new TileGrid();
        if (m_solver)
            delete m_solver;
        m_solver = 0;
        TileSolver* solver = new TileSolver();
        m_solver = solver;
        solver->SetTileGrid(m_tileGrid);
        XmlNode* xml = g_pXmlManager->GetXml(g_layoutXmlNames[m_layoutIndex].text);
        if (!Init(xml))
        {
            MessageBoxW(0, L"Error initializing solitaire game", L"Error", 0);
            return false;
        }
        m_tileGrid->InitSolitaireTiles();
    }
    if (m_options.randomAppearance && !resumeSavedGame)
    {
        ETileAppearance tileAppearance = static_cast<ETileAppearance>(GetRandom(0, 3));
        SetTileAppearance(tileAppearance);
        m_tileGrid->ShowAllTiles(false);
        EBackgroundAppearance backgroundAppearance = static_cast<EBackgroundAppearance>(GetRandom(0, 4));
        SetBackgroundAppearance(backgroundAppearance);
    }
    m_tileGrid->ShowAllTiles(false);
    m_resumedDefaultSave = false;
    m_tileGrid->Reset(newLayout, false, findMatches);
    SetSolitaireState(static_cast<ESolitaireState>(1));
    if (m_initialGame)
        m_initialGame = false;
    if (!resumeSavedGame)
        m_tileGrid->StartNewGameFallInMovementAnimations();
    return true;
}

// FUNCTION: MAHJONG 0x01017265
void GameSolitaire::ShowLoadGame()
{
    unsigned int csidl = 0;
    SetSolitaireState(static_cast<ESolitaireState>(0));
    wchar_t destination[260];
    if (!GetCommandLineFilename(destination, 0x104u))
    {
        wcscpy_s(destination, 0x104u, Source.text);
        csidl = 40;
    }
    else if (!wcschr(destination, L'\\') && !wcschr(destination, L'/') && !wcschr(destination, L':'))
    {
        csidl = 40;
    }
    if (!m_xml->FileExists(destination, csidl) || CheckCommandLineArg(L"-newgame"))
    {
        if (GetCommandLineFilename(0, 0))
            SharedDialogs::CorruptSaveDialog::Show();
        if (G->m_options.firstPlay)
            G->ShowTip(Str(L"ChooseLayout"));
    }
    else if (m_options.autoloadFromSave || GetCommandLineFilename(0, 0))
    {
        if (LoadGame())
        {
            SaveGame();
        }
        else
        {
            SharedDialogs::CorruptSaveDialog::Show();
            SetSolitaireState(static_cast<ESolitaireState>(0));
        }
    }
    else
    {
        MahjongTaskDialogs::StartLoadSavedDialog(g_hWnd);
    }
}

// FUNCTION: MAHJONG 0x0101739c
bool GameSolitaire::LoadStats()
{
    m_xml->Reset();
    bool loaded = m_xml->ReadFile(L"MahjongTitansStats.xml", 0x1Cu);
    if (!loaded)
        return loaded;
    XmlNode* root = m_xml->root;
    bool result = m_stats.FromXML(m_xml, root);
    SaveStats();
    return result;
}

// FUNCTION: MAHJONG 0x010173df
bool GameSolitaire::LoadOptions()
{
    m_xml->Reset();
    bool loaded = m_xml->ReadFile(g_SETTINGS_SAVE_FILENAME, 0x1Cu);
    if (!loaded)
        return loaded;
    XmlNode* root = m_xml->root;
    bool result = m_options.FromXML(m_xml, root);
    SaveOptions();
    return result;
}

// FUNCTION: MAHJONG 0x0101746f
void GameSolitaire::StopAllAnimations(bool stop)
{
    if (m_tileGrid)
        m_tileGrid->StopAllAnimations(stop, true);
}

// FUNCTION: MAHJONG 0x01017489
void GameSolitaire::SetAnimationsEnabled(bool enabled)
{
    bool animations;
    if (!g_pRenderManager->IsRGBRast())
        animations = enabled;
    else
        animations = false;
    bool old = m_options.effectiveAnimations;
    m_options.effectiveAnimations = animations;
    if (old != animations && !enabled)
        StopAllAnimations(true);
}

// FUNCTION: MAHJONG 0x010174c3
GameSolitaire::GameSolitaire()
    : m_initialGame(true), m_tileGrid(0), m_solver(0), m_xml(0), m_canvas(0), m_layoutIndex(0),
      m_restartRequested(false), m_uiReady(false), m_resumedDefaultSave(false)
{
    g_SETTINGS_SAVE_FILENAME = Engine_IsMediaCenter() ? L"MahjongTitansMCE.xml" : L"MahjongTitans.xml";
    m_xml = new SerialXML();
    m_audio.Initialize();
    GameAudio::LoadGameAudio(true);
    LoadSeedBins();
    G = this;
    int t = static_cast<int>(time(0));
    SetRandomSeed(t * t);
    m_options.effectiveSound = true;
    m_options.effectiveAnimations = true;
    m_options.randomAppearance = false;
    m_options.tileAppearance = Engine_IsMediaCenter() ? 3 : 0;
    m_options.autoloadFromSave = false;
    m_options.backgroundAppearance = 0;
    if (OptionsFileExists())
    {
        LoadOptions();
        if (m_options.randomAppearance)
        {
            m_options.backgroundAppearance = GetRandom(0, 4);
            m_options.tileAppearance = GetRandom(0, 3);
        }
    }
    bool soundEnabled = m_options.soundEnabled;
    SetSoundEnabled(soundEnabled);
    bool animationsEnabled = m_options.animationsEnabled;
    SetAnimationsEnabled(animationsEnabled);
    if (StatsFileExists())
        LoadStats();
    CreateScene();
    m_canvas = new UISolitaireCanvas();
    m_tileGrid = new TileGrid();
    m_solver = new TileSolver();
    m_solver->SetTileGrid(m_tileGrid);
    g_pRenderManager->root->SetAccessName(L"|61048|AccessTitle|Mahjong Titans");
    g_pUserInterface->AddGlobalKeyHandler(this);
    g_pUserInterface->AddGlobalMouseHandler(this);
    wchar_t destination[260];
    unsigned int csidl = 0;
    if (!GetCommandLineFilename(destination, 0x104u))
    {
        wcscpy_s(destination, 0x104u, Source.text);
        csidl = 40;
    }
    else if (!wcschr(destination, L'\\') && !wcschr(destination, L'/') && !wcschr(destination, L':'))
    {
        csidl = 40;
    }
    if (m_xml->FileExists(destination, csidl) && m_options.autoloadFromSave)
        SetSolitaireState(static_cast<ESolitaireState>(1));
    else
        SetSolitaireState(static_cast<ESolitaireState>(0));
}

// FUNCTION: MAHJONG 0x0101776c
void GameSolitaire::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(L"GameSolitaire", true);
    m_tileGrid->ToXML(xml);
    xml->ToXML(m_layoutIndex, L"LayoutIndex");
    xml->ToXML(m_state, L"SolitaireState");
    xml->WriteEndTag(L"GameSolitaire", true);
}

// FUNCTION: MAHJONG 0x010177c0
bool GameSolitaire::FromXML(SerialXML* xml, const XmlNode* node)
{
    if (!xml->FromXML(m_layoutIndex, node->XPathElementSearchSingle((Str(L"/") + Str(L"LayoutIndex")).text)))
        return false;
    RestartGame(false, true, false, true);
    if (!m_tileGrid->FromXML(xml, node->XPathElementSearchSingle((Str(L"/") + Str(L"TileGrid")).text)))
        return false;
    if (!xml->FromXML(m_state, node->XPathElementSearchSingle((Str(L"/") + Str(L"SolitaireState")).text)))
        return false;
    return true;
}

// FUNCTION: MAHJONG 0x0101793a
GameSolitaire::~GameSolitaire()
{
    freeGameRes(true);
    for (int i = 0; i < 6; ++i)
    {
        if (m_seedBins[i])
            delete m_seedBins[i];
        m_seedBins[i] = 0;
    }
    m_audio.Cleanup();
    GameAudio::CleanupGameAudio();
    if (m_canvas)
        delete m_canvas;
    m_canvas = 0;
    if (m_tileGrid)
        delete m_tileGrid;
    m_tileGrid = 0;
    if (m_solver)
        delete m_solver;
    m_solver = 0;
    if (m_xml)
        delete m_xml;
    m_xml = 0;
    g_pUserInterface->RemoveGlobalKeyHandler(this);
    g_pUserInterface->RemoveGlobalMouseHandler(this);
}

// FUNCTION: MAHJONG 0x01017a05
void GameSolitaire::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case 4:
        if (m_state != 1)
            return;
        {
            TileGrid* grid = G->m_tileGrid;
            if (!grid)
                return;
            if (grid->m_animationMgr.IsAnimationPlaying(static_cast<ETileAnimationType>(1)))
            {
                G->m_tileGrid->StopAllAnimations(false, true);
                static_cast<Event_Mouse*>(event)->handled = true;
                return;
            }
            if (g_pUserInterface->HitTest())
                return;
            int code = static_cast<Event_Mouse*>(event)->button;
            if (code == 1)
            {
                if (Engine_IsMediaCenter())
                {
                    Engine_ShowContextMenu(true, 0, 0);
                    static_cast<Event_Mouse*>(event)->handled = true;
                    return;
                }
                TileGrid* solveGrid = G->m_tileGrid;
                if (!solveGrid->m_autoSolveAttempted)
                    solveGrid->DoAutoSolveSingle(true);
                return;
            }
            if (code == 0)
                G->m_tileGrid->ClearSelectedTile();
            StopAllAnimations(false);
            return;
        }
    case 29:
        if (m_state == 0)
        {
            unsigned short key = static_cast<Event_Key*>(event)->key;
            if ((key == 37 || key == 38 || key == 39 || key == 40 || key == 9) && !g_pUserInterface->GetCurrentFocus())
                m_canvas->SetFocusOnLayout(0);
            return;
        }
        {
            TileGrid* grid = G->m_tileGrid;
            if (!grid)
                return;
            if (grid->m_animationMgr.IsAnimationPlaying(static_cast<ETileAnimationType>(1)))
            {
                G->m_tileGrid->StopAllAnimations(false, true);
            }
            else if (!G->m_tileGrid->StopAllAnimations(false, true))
            {
                if (!g_pUserInterface->GetCurrentFocus())
                    G->m_tileGrid->SelectFirstAvailableTile();
                return;
            }
            static_cast<Event_Key*>(event)->handled = true;
            return;
        }
    }
}

// FUNCTION: MAHJONG 0x01021479
void GameSolitaire::SetUserOptionSoundEnabled(bool enabled)
{
    m_options.soundEnabled = enabled;
    SetSoundEnabled(enabled);
}

// FUNCTION: MAHJONG 0x01021f1c
void GameSolitaire::SetUserOptionAnimationsEnabled(bool enabled)
{
    m_options.animationsEnabled = enabled;
    SetAnimationsEnabled(enabled);
}
