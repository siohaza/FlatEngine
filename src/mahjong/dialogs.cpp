#include "support.h"
#include "../runtime/oberlib/str_ops.h"
#include "gamesolitaire.h"
#include "gamestats.h"
#include "gamestat.h"
#include "highscore.h"
#include "tilegrid.h"
#include "tileinfo.h"
#include "../purbleplace/widgets.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/engine.h"
#include "../runtime/oberlib/dialog.h"
#include <windows.h>
#include <commctrl.h>
#include <wchar.h>
#include <math.h>
#undef PlaySound

extern "C" float __stdcall _floorf(float value);

// GLOBAL: MAHJONG 0x01075af8
static Str g_layoutNames[6] = {Str(L"|44659|LayoutName|Turtle"), Str(L"|64657|LayoutName|Dragon"),
                               Str(L"|52517|LayoutName|Cat"),    Str(L"|53605|LayoutName|Fortress"),
                               Str(L"|64650|LayoutName|Crab"),   Str(L"|54904|LayoutName|Spider")};
// GLOBAL: MAHJONG 0x01075b40
static Str g_layoutStatNames[6] = {
    Str(L"|49017|LayoutStatName|Turtle Layout Statistics"), Str(L"|48472|LayoutStatName|Dragon Layout Statistics"),
    Str(L"|43533|LayoutStatName|Cat Layout Statistics"),    Str(L"|48833|LayoutStatName|Fortress Layout Statistics"),
    Str(L"|63342|LayoutStatName|Crab Layout Statistics"),   Str(L"|57936|LayoutStatName|Spider Layout Statistics")};
extern Str g_tileSetNames[4];
// GLOBAL: MAHJONG 0x01075a48
static Str g_backgroundNames[5] = {Str(L"|41222|BackgroundNames|Seagrass Mat"),
                                   Str(L"|46323|BackgroundNames|Green Felt"), Str(L"|61480|BackgroundNames|Brown Felt"),
                                   Str(L"|55117|BackgroundNames|Red Felt"),
                                   Str(L"|47550|BackgroundNames|Cherry Blossom")};
// GLOBAL: MAHJONG 0x01075a88
static Str g_tileThumbnails[4] = {Str(L"UI\\Board\\tiles\\TilesThumb.png"), Str(L"UI\\Board\\tiles\\Tiles2Thumb.png"),
                                  Str(L"UI\\Board\\tiles\\Tiles3Thumb.png"),
                                  Str(L"UI\\Board\\tiles\\TilesThumb_MCE.png")};
// GLOBAL: MAHJONG 0x01075ab8
static Str g_backgroundThumbnails[5] = {
    Str(L"UI\\Board\\backgrounds\\seagrassThumb.png"), Str(L"UI\\Board\\backgrounds\\greenfeltThumb.png"),
    Str(L"UI\\Board\\backgrounds\\brownfeltThumb.png"), Str(L"UI\\Board\\backgrounds\\redfeltThumb.png"),
    Str(L"UI\\Board\\backgrounds\\blossomThumb.png")};
// GLOBAL: MAHJONG 0x01075bc4
Str g_defaultSaveName = Str(L"Mahjong Titans") + Str(L".MahjongTitansSave-ms");

// FUNCTION: MAHJONG 0x010214b3
void __stdcall OnSelChanged(HWND hDlg)
{
    LRESULT selection = SendMessageW(GetDlgItem(hDlg, 1063), LB_GETCURSEL, 0, 0);
    GameStats* stats = &GameSolitaire::G->m_stats;
    GameStat* stat = stats->GetSolitaireGameStat(static_cast<ELayout>(selection));
    if (!stat)
        return;
    wchar_t* gamesPlayed = LocalizeMessage(L"|51401|StatDialog|Games played: %1!d! ", stat->gamesPlayed);
    wchar_t* gamesWon = LocalizeMessage(L"|64854|StatDialog|Games won: %1!d! ", stat->gamesWon);
    int percent = static_cast<int>(stat->GetPercentWon() * 100.0);
    wchar_t* percentWon = LocalizeMessage(L"|59156|StatDialog|Win percentage: %1!d!%%", percent);
    SetDlgItemTextW(hDlg, 1064, gamesPlayed);
    SetDlgItemTextW(hDlg, 1065, gamesWon);
    SetDlgItemTextW(hDlg, 1066, percentWon);
    LocalFree(gamesPlayed);
    LocalFree(gamesWon);
    LocalFree(percentWon);

    for (int i = 0; i < 5; ++i)
    {
        HighScore* hs = stat->GetHighScore(i);
        if (hs->score == -1000000000)
        {
            switch (i)
            {
            case 0:
                SetDlgItemTextW(hDlg, 1037, L"");
                SetDlgItemTextW(hDlg, 1047, L"");
                SetDlgItemTextW(hDlg, 1041, L"");
                break;
            case 1:
                SetDlgItemTextW(hDlg, 1038, L"");
                SetDlgItemTextW(hDlg, 1048, L"");
                SetDlgItemTextW(hDlg, 1042, L"");
                break;
            case 2:
                SetDlgItemTextW(hDlg, 1039, L"");
                SetDlgItemTextW(hDlg, 1049, L"");
                SetDlgItemTextW(hDlg, 1043, L"");
                break;
            case 3:
                SetDlgItemTextW(hDlg, 1040, L"");
                SetDlgItemTextW(hDlg, 1050, L"");
                SetDlgItemTextW(hDlg, 1044, L"");
                break;
            case 4:
                SetDlgItemTextW(hDlg, 1045, L"");
                SetDlgItemTextW(hDlg, 1051, L"");
                SetDlgItemTextW(hDlg, 1046, L"");
                break;
            default:
                StrErr(Str(L"Not enough high score fields in dialog"), true);
                break;
            }
        }
        else
        {
            Str scoreText;
            scoreText = ToString(hs->score);
            float timeValue = hs->time;
            int seconds = static_cast<int>(_floorf(timeValue));
            wchar_t* timeText = LocalizeMessage(L"|63859|StatDialog|%1!d! seconds", seconds);
            __int64 date = hs->date;
            switch (i)
            {
            case 0:
                SetDlgItemTextW(hDlg, 1037, scoreText.text);
                SetDlgItemTextW(hDlg, 1047, timeText);
                DialogHelper::SetStaticTextDate(hDlg, 1041, L"|64011|StatDialog|%1", date, true);
                break;
            case 1:
                SetDlgItemTextW(hDlg, 1038, scoreText.text);
                SetDlgItemTextW(hDlg, 1048, timeText);
                DialogHelper::SetStaticTextDate(hDlg, 1042, L"|64011|StatDialog|%1", date, true);
                break;
            case 2:
                SetDlgItemTextW(hDlg, 1039, scoreText.text);
                SetDlgItemTextW(hDlg, 1049, timeText);
                DialogHelper::SetStaticTextDate(hDlg, 1043, L"|64011|StatDialog|%1", date, true);
                break;
            case 3:
                SetDlgItemTextW(hDlg, 1040, scoreText.text);
                SetDlgItemTextW(hDlg, 1050, timeText);
                DialogHelper::SetStaticTextDate(hDlg, 1044, L"|64011|StatDialog|%1", date, true);
                break;
            case 4:
                SetDlgItemTextW(hDlg, 1045, scoreText.text);
                SetDlgItemTextW(hDlg, 1051, timeText);
                DialogHelper::SetStaticTextDate(hDlg, 1046, L"|64011|StatDialog|%1", date, true);
                break;
            default:
                StrErr(Str(L"Not enough high score fields in dialog"), true);
                break;
            }
            LocalFree(timeText);
        }
    }

    bool notEmpty = !GameSolitaire::G->m_stats.IsEmpty();
    HWND resetButton = GetDlgItem(hDlg, 1024);
    if (!notEmpty && GetFocus() == resetButton)
        PostMessageW(hDlg, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(GetDlgItem(hDlg, 1063)), 1);
    EnableWindow(resetButton, notEmpty);
}

// FUNCTION: MAHJONG 0x01021859
INT_PTR CALLBACK StatsDlgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(hWnd);
        Str username = RequestGetUsername(256);
        bool hasName;
        {
            Str empty(L"");
            hasName = !username.Equals(empty);
        }
        wchar_t* title;
        if (hasName)
            title = LocalizeMessage(
                L"|56799|UI_STATS|Mahjong Titans Statistics - %1// statistics dialog title (with username)",
                username.text);
        else
            title = LocalizeMessage(
                L"|44069|UI_STATS|Mahjong Titans Statistics// statistics dialog title (no username)", username.text);
        SetWindowTextW(hWnd, title);
        LocalFree(title);
        HWND combo = GetDlgItem(hWnd, 1063);
        for (unsigned int i = 0; i < 6; ++i)
        {
            wchar_t* layoutName = LocalizeMessage(g_layoutNames[i].text);
            SendMessageW(combo, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>((layoutName ? layoutName : L"")));
            if (layoutName)
                LocalFree(layoutName);
        }
        unsigned int layout = GameSolitaire::G->m_layoutIndex;
        SendMessageW(combo, LB_SETCURSEL, layout, 0);
        OnSelChanged(hWnd);
        PostMessageW(hWnd, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(GetDlgItem(hWnd, 1063)), 1);
        return 1;
    }
    case WM_COMMAND:
    {
        switch (static_cast<int>(wParam & 0xFFFFu))
        {
        case 2:
            DialogHelper::DismissDialog(hWnd, 0);
            return 1;
        case 1024:
            if (MahjongTaskDialogs::StartResetStatsDialog(hWnd))
                OnSelChanged(hWnd);
            return 1;
        case 1063:
            if (HIWORD(wParam) == 1)
                OnSelChanged(hWnd);
            return 1;
        default:
            return 1;
        }
    }
    case WM_NOTIFY:
        if (reinterpret_cast<const NMHDR*>(lParam)->code == TCN_SELCHANGING)
            OnSelChanged(hWnd);
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: MAHJONG 0x010219df
void __stdcall MahjongDialogs::StartStatsDialog()
{
    Engine_ToggleCursor(true);
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x6c), g_hWnd, StatsDlgProc, 2, false, 0, 0);
    Engine_ToggleCursor(false);
}

// FUNCTION: MAHJONG 0x01021a08
void __stdcall MahjongDialogs::StartAboutDialog()
{
    HICON icon = LoadIconW(g_hInstance, MAKEINTRESOURCEW(0x66));
    ShellAboutW(g_hWnd, Str(0xAD83).text, Str(0x398).text, icon);
    Engine_ResetTimer();
}

static void __stdcall HandleWinLoseCommand(HWND hWnd, int id)
{
    switch (id)
    {
    case 1:
        GameSolitaire::G->RestartGame(true, false, true, false);
        break;
    case 2:
        GameSolitaire::G->SetSolitaireState(static_cast<ESolitaireState>(0));
        break;
    case 0x40f:
        g_bSaveOnExit = false;
        PostQuitMessage(0);
        break;
    default:
        return;
    }
    DialogHelper::DismissDialog(hWnd, 0);
}

// FUNCTION: MAHJONG 0x01021ac8
INT_PTR CALLBACK WinLoseDlgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(hWnd);
        wchar_t* title;
        wchar_t* text;
        if (lParam != 0)
        {
            title = LocalizeMessage(L"|48566|WinLoseDialog|Game Won");
            text = LocalizeMessage(L"|41049|WinLoseDialog|Congratulations! You won the game! ");
        }
        else
        {
            title = LocalizeMessage(L"|42369|WinLoseDialog|Game Lost");
            text = LocalizeMessage(L"|63423|WinLoseDialog|Sorry, you lost this game. Better luck next time! ");
        }
        SetWindowTextW(hWnd, title);
        SetDlgItemTextW(hWnd, 0x42d, text);
        LocalFree(title);
        LocalFree(text);
        wchar_t* layoutStatName = LocalizeMessage(g_layoutStatNames[GameSolitaire::G->m_layoutIndex].text);
        SetDlgItemTextW(hWnd, 0x42e, layoutStatName ? layoutStatName : L"");
        if (layoutStatName)
            LocalFree(layoutStatName);

        text = LocalizeMessage(L"|64858|WinLoseDialog|Points: %1!d! ", GameSolitaire::G->m_tileGrid->GetScore());
        SetDlgItemTextW(hWnd, 0x414, text);
        LocalFree(text);
        float elapsed = GameSolitaire::G->m_tileGrid->m_elapsed;
        int seconds = static_cast<int>(_floorf(elapsed));
        text = LocalizeMessage(L"|60917|WinLoseDialog|Time: %1!d! ", seconds);
        SetDlgItemTextW(hWnd, 0x415, text);
        LocalFree(text);

        GameStat* stat =
            GameSolitaire::G->m_stats.GetSolitaireGameStat(static_cast<ELayout>(GameSolitaire::G->m_layoutIndex));
        if (stat->GetHighScore(0)->score == -1000000000)
        {
            ShowWindow(GetDlgItem(hWnd, 0x418), 0);
            ShowWindow(GetDlgItem(hWnd, 0x419), 0);
        }
        else
        {
            text = LocalizeMessage(L"|64860|WinLoseDialog|High score: %1!d! ", stat->GetHighScore(0)->score);
            SetDlgItemTextW(hWnd, 0x418, text);
            LocalFree(text);
        }
        HighScore* highScore = stat->GetHighScore(0);
        DialogHelper::SetStaticTextDate(hWnd, 0x419, L"|64861|WinLoseDialog|Date: %1", highScore->date, true);
        text = LocalizeMessage(L"|41281|WinLoseDialog|Games played: %1!d! ", stat->gamesPlayed);
        SetDlgItemTextW(hWnd, 0x41a, text);
        LocalFree(text);
        text = LocalizeMessage(L"|64217|WinLoseDialog|Games won: %1!d! ", stat->gamesWon);
        SetDlgItemTextW(hWnd, 0x41b, text);
        LocalFree(text);
        int percent = static_cast<int>(stat->GetPercentWon() * 100.0);
        text = LocalizeMessage(L"|54443|WinLoseDialog|Win percentage: %1!d!%%", percent);
        SetDlgItemTextW(hWnd, 0x41c, text);
        LocalFree(text);
        return 1;
    }
    case WM_COMMAND:
    {
        int id = static_cast<int>(static_cast<unsigned short>(wParam));
        HandleWinLoseCommand(hWnd, id);
        return 1;
    }
    default:
        return 0;
    }
}

// FUNCTION: MAHJONG 0x01021cfd
void __stdcall MahjongDialogs::StartWinLoseDialog(bool won)
{
    Engine_ToggleCursor(true);
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 0x92 : 0x71), g_hWnd, WinLoseDlgProc, 2, false,
                               0x45C, won ? 1 : 0);
    Engine_ToggleCursor(false);
}

static int __stdcall ChangeAppearanceStreamCallback(int, wchar_t*)
{
    return 0;
}

// FUNCTION: MAHJONG 0x01021d46
void __stdcall ChangeAppearanceDialog::Show()
{
    Array<wchar_t*> tileNames(16);
    Array<wchar_t*> tileThumbs(16);
    Array<wchar_t*> backgroundNames(16);
    Array<wchar_t*> backgroundThumbs(16);
    for (unsigned int i = 0; i < 4; ++i)
        tileNames.Add(g_tileSetNames[i].text);
    for (unsigned int i = 0; i < 5; ++i)
        backgroundNames.Add(g_backgroundNames[i].text);
    for (unsigned int i = 0; i < 4; ++i)
        tileThumbs.Add(g_tileThumbnails[i].text);
    for (unsigned int i = 0; i < 5; ++i)
        backgroundThumbs.Add(g_backgroundThumbnails[i].text);

    SharedDialogs::ChangeAppearance::SShowInfo info;
    info.instance = g_hInstance;
    info.owner = g_hWnd;
    info.streamFromFile = reinterpret_cast<void*>(DialogHelper::StreamFromFileCallback);
    info.streamCallback = reinterpret_cast<void*>(ChangeAppearanceStreamCallback);
    info.randomArt = GameSolitaire::G->m_options.randomAppearance;
    info.gameStyleThumbnails = &tileThumbs;
    info.gameStyleNames = &tileNames;
    info.gameStyleLabel = L"|62139|ChangeApp|Select Tile Set// Label above top listview";
    info.selectedGameStyle = GameSolitaire::G->m_options.tileAppearance;
    info.boardStyleThumbnails = &backgroundThumbs;
    info.boardStyleNames = &backgroundNames;
    info.boardStyleLabel = L"|62140|ChangeApp|Select Background// Label above second listview";
    info.selectedBoardStyle = GameSolitaire::G->m_options.backgroundAppearance;
    info.randomLabel = L"|62141|ChangeApp|&Randomly choose tile set and background// Checkbox for random selection";

    if (SharedDialogs::ChangeAppearance::Show(info) == true)
    {
        if (info.selectedGameStyle != -1 && static_cast<unsigned int>(info.selectedGameStyle) < tileNames.count)
            GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(info.selectedGameStyle));
        if (info.selectedBoardStyle != -1 && static_cast<unsigned int>(info.selectedBoardStyle) < backgroundNames.count)
            GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(info.selectedBoardStyle));
        GameSolitaire::G->m_options.randomAppearance = info.randomArt;
        if (info.randomArt == true)
        {
            GameSolitaire::G->SetTileAppearance(static_cast<ETileAppearance>(GetRandom(0, 3)));
            GameSolitaire::G->SetBackgroundAppearance(static_cast<EBackgroundAppearance>(GetRandom(0, 4)));
        }
        GameSolitaire::G->m_tileGrid->UpdateAccessibility();
    }
}

// FUNCTION: MAHJONG 0x01021f17
void __stdcall MahjongDialogs::StartChangeAppearanceDialog()
{
    ChangeAppearanceDialog::Show();
}

static void __stdcall HandleOptionCommand(HWND hDlg, int id)
{
    switch (id)
    {
    case 1:
        GameSolitaire::G->SetUserOptionSoundEnabled(IsDlgButtonChecked(hDlg, 0x3f1) == 1);
        GameSolitaire::G->SetUserOptionAnimationsEnabled(IsDlgButtonChecked(hDlg, 0x3f2) == 1);
        GameSolitaire::G->SetShowTips(IsDlgButtonChecked(hDlg, 0x3f5) == 1);
        GameSolitaire::G->m_options.autoloadFromSave = IsDlgButtonChecked(hDlg, 0x3f3) == 1;
        GameSolitaire::G->m_options.autoSaveGameOnExit = IsDlgButtonChecked(hDlg, 0x42f) == 1;
        Engine_SetDPI(IsDlgButtonChecked(hDlg, 0x3f4) == 1);
        DialogHelper::DismissDialog(hDlg, 0);
        break;
    case 2:
        DialogHelper::DismissDialog(hDlg, 0);
        break;
    }
}

// FUNCTION: MAHJONG 0x01021fec
INT_PTR CALLBACK OptionDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        DialogHelper::CenterDialog(hDlg);
        if (!g_pAudio->GetDS())
            EnableWindow(GetDlgItem(hDlg, 0x3f1), false);
        CheckDlgButton(hDlg, 0x3f1, GameSolitaire::G->m_options.soundEnabled != 0);
        if (g_pRenderManager->IsRGBRast())
            EnableWindow(GetDlgItem(hDlg, 0x3f2), false);
        CheckDlgButton(hDlg, 0x3f2, GameSolitaire::G->m_options.animationsEnabled != 0);
        CheckDlgButton(hDlg, 0x3f3, GameSolitaire::G->m_options.autoloadFromSave != 0);
        CheckDlgButton(hDlg, 0x3f4, g_bDoubleDPI != 0);
        CheckDlgButton(hDlg, 0x3f5, GameSolitaire::G->m_options.showTips != 0);
        CheckDlgButton(hDlg, 0x42f, GameSolitaire::G->m_options.autoSaveGameOnExit != 0);
        return 1;
    case WM_COMMAND:
        HandleOptionCommand(hDlg, static_cast<int>(static_cast<unsigned short>(wParam)));
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: MAHJONG 0x010220fa
void __stdcall MahjongDialogs::StartOptionDialog()
{
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(Engine_IsMediaCenter() ? 0x91 : 0x69), g_hWnd, OptionDlgProc, 0x3f2,
                               true, 0x45C, 0);
}
