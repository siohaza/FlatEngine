#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include <new>
#include <wchar.h>
#include <time.h>
#include <windows.h>
#include <commctrl.h>
#include "uidialogs.h"
#include "board.h"
#include "game.h"
#include "gamestats.h"
#include "gamestat.h"
#include "highscore.h"
#include "uiboardcanvas.h"
#include "uitile.h"
#include "globals.h"
#include "strings.h"
#include "error.h"
#include "util.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/handlers.h"
#include "../purbleplace/widgets.h"
#include "../runtime/oberlib/dialog.h"
#include "../runtime/oberlib/logging.h"

// GLOBAL: MINESWEEPER 0x0107116c
bool UIDialogs::SaveOnExit;
// GLOBAL: MINESWEEPER 0x0107387c
bool UIDialogs::CancelClose;
// GLOBAL: MINESWEEPER 0x0107387d
bool UIDialogs::LoadOldBoard;
// GLOBAL: MINESWEEPER 0x0107387e
bool UIDialogs::ResetGameStats;

// FUNCTION: MINESWEEPER 0x0101f8b6
int UIBoardCanvas::GetMaxMinesAllowed(int width, int height)
{
    return static_cast<int>(static_cast<double>(Board::GetMineableTileCount(width, height)) *
                            (static_cast<double>(maxMinesPercent) / 100.0));
}

// FUNCTION: MINESWEEPER 0x0101f8e7
int __stdcall UIDialogs::GetIntFromEditControl(HWND hDlg, unsigned short control)
{
    wchar_t buffer[16];
    int result = 0;
    wchar_t length = static_cast<wchar_t>(SendDlgItemMessageW(hDlg, control, EM_LINELENGTH, 0, 0));
    if (length)
    {
        buffer[0] = length;
        SendDlgItemMessageW(hDlg, control, EM_GETLINE, 0, reinterpret_cast<LPARAM>(buffer));
        buffer[length] = 0;
        result = static_cast<int>(wcstol(buffer, 0, 10));
        for (int i = 0; result && i < length; ++i)
        {
            wchar_t c = buffer[i];
            if (c < L'0' || c > L'9')
                result = 0;
        }
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x0101f98b
bool __stdcall UIDialogs::ValidateOptions(HWND hDlg)
{
    int width = GetIntFromEditControl(hDlg, 0x3f3);
    int height = GetIntFromEditControl(hDlg, 0x3fb);
    int mines = GetIntFromEditControl(hDlg, 0x3f4);
    UIBoardCanvas* canvas = Game::G->canvas;
    if (width > canvas->maxBoardWidth)
    {
        SetDlgItemInt(hDlg, 1011, canvas->maxBoardWidth, false);
        DialogHelper::ShowEditBalloonTip(GetDlgItem(hDlg, 1011), 109, 110, 1);
        return false;
    }
    if (width < canvas->minBoardWidth)
    {
        SetDlgItemInt(hDlg, 1011, canvas->minBoardWidth, false);
        DialogHelper::ShowEditBalloonTip(GetDlgItem(hDlg, 1011), 109, 111, 1);
        return false;
    }
    if (height > canvas->maxBoardHeight)
    {
        SetDlgItemInt(hDlg, 1019, canvas->maxBoardHeight, false);
        DialogHelper::ShowEditBalloonTip(GetDlgItem(hDlg, 1019), 109, 110, 1);
        return false;
    }
    if (height < canvas->minBoardHeight)
    {
        SetDlgItemInt(hDlg, 1019, canvas->minBoardHeight, false);
        DialogHelper::ShowEditBalloonTip(GetDlgItem(hDlg, 1019), 109, 111, 1);
        return false;
    }
    int maxAllowed = canvas->GetMaxMinesAllowed(width, height);
    int minMines = canvas->minMines;
    int messageMax;
    if (mines > maxAllowed)
    {
        messageMax = maxAllowed;
    }
    else if (mines >= minMines)
    {
        return true;
    }
    else
    {
        messageMax = minMines;
    }
    if (messageMax)
    {
        SetDlgItemInt(hDlg, 1012, maxAllowed, false);
        wchar_t* message = LocalizeMessage(strA58436OptionsTh, minMines, maxAllowed);
        wchar_t title[256] = L"";
        LoadStringW(GetModuleHandleW(0), 0x6d, title, 256);
        EDITBALLOONTIP tip = {sizeof(tip), title, message, 1};
        SendMessageW(GetDlgItem(hDlg, 1012), EM_SHOWBALLOONTIP, 0, reinterpret_cast<LPARAM>(&tip));
        LocalFree(message);
        return false;
    }
    return true;
}

static void __stdcall ChangeAppearanceLogCallback(int eventId, const wchar_t* message)
{
    if (eventId == 1)
        Log(1, message);
    else if (eventId == 2)
        Log(4, message);
}

// FUNCTION: MINESWEEPER 0x0101fc1a
void __stdcall UIDialogs::UpdateStatsDlg(HWND hDlg, HWND hWnd)
{
    int selected = static_cast<int>(SendMessageW(hWnd, LB_GETCURSEL, 0, 0));
    if (selected != -1)
    {
        int difficulty = static_cast<int>(SendMessageW(hWnd, LB_GETITEMDATA, selected, 0));
        GameStats& stats = Game::G->gameStats;
        GameStat* stat = stats.GetGameStat(static_cast<EDifficulty>(difficulty));
        wchar_t* text = LocalizeMessage(strA44427UiStatsdl, stat->gamesPlayed);
        SetDlgItemTextW(hDlg, 1053, text);
        LocalFree(text);
        text = LocalizeMessage(strA55748UiStatsdl, stat->gamesWon);
        SetDlgItemTextW(hDlg, 1054, text);
        LocalFree(text);
        text = LocalizeMessage(strA53163UiStatsdl, stat->GetPercentWon());
        SetDlgItemTextW(hDlg, 1056, text);
        LocalFree(text);
        text = LocalizeMessage(strA61345UiStatsdl, stat->longestLoseStreak);
        SetDlgItemTextW(hDlg, 1050, text);
        LocalFree(text);
        text = LocalizeMessage(strA58458UiStatsdl, stat->longestWinStreak);
        SetDlgItemTextW(hDlg, 1048, text);
        LocalFree(text);
        const wchar_t* message;
        if (stat->currentStreakTypeIsWin)
        {
            message = strA49206UiStatsdl;
            if (stat->currentStreak != 1)
                message = strA43725UiStatsdl;
        }
        else
        {
            message = strA49052UiStatsdl;
            if (stat->currentStreak != 1)
                message = strA45651UiStatsdl;
        }
        text = LocalizeMessage(message, stat->currentStreak);
        SetDlgItemTextW(hDlg, 1052, text);
        LocalFree(text);
        for (int i = 0; i < 5; ++i)
        {
            WORD scoreControl;
            WORD timeControl;
            switch (i)
            {
            case 0:
                scoreControl = 1037;
                timeControl = 1041;
                break;
            case 1:
                scoreControl = 1038;
                timeControl = 1042;
                break;
            case 2:
                scoreControl = 1039;
                timeControl = 1043;
                break;
            case 3:
                scoreControl = 1040;
                timeControl = 1044;
                break;
            case 4:
                scoreControl = 1045;
                timeControl = 1046;
                break;
            default:
                StrErr(Str(strTooManyHighSco), true);
                continue;
            }
            HighScore* high = stat->GetHighScore(i);
            if (high->score)
            {
                SetDlgItemTextW(hDlg, scoreControl, high->GetFormattedScore().text);
                DialogHelper::SetStaticTextDate(hDlg, timeControl, 0, high->time, false);
            }
            else
            {
                SetDlgItemTextW(hDlg, scoreControl, strString);
                SetDlgItemTextW(hDlg, timeControl, strString);
            }
        }
        bool any = !Game::G->gameStats.IsEmpty();
        HWND reset = GetDlgItem(hDlg, 1001);
        if (!any && GetFocus() == reset)
            PostMessageW(hDlg, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(GetDlgItem(hDlg, 1018)), true);
        EnableWindow(reset, any);
    }
    else
    {
        StrErr(Str(strNoListItemSele), true);
    }
}

// FUNCTION: MINESWEEPER 0x0101fed4
void __stdcall UIDialogs::StartAboutDialog()
{
    g_pRenderManager->Render(true);
    HICON icon;
    if (g_Flowerbed)
        icon = LoadIconW(g_hInstance, MAKEINTRESOURCEW(0x6f));
    else
        icon = LoadIconW(g_hInstance, MAKEINTRESOURCEW(0x6e));
    GameAudio::StopAllSounds();
    ShellAboutW(g_hWnd, Str(0x66).text, Str(0x6c).text, icon);
    Engine_ResetTimer();
}

// FUNCTION: MINESWEEPER 0x0101ff5d
void __stdcall UIDialogs::StartNewGameDialog()
{
    g_pRenderManager->Render(true);
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[3];
    unsigned int results[3];
    config.dwFlags = TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(4027);
    config.pszMainInstruction = MAKEINTRESOURCEW(4017);
    buttons[0].nButtonID = -1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(4018);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(4019);
    buttons[2].nButtonID = 2;
    buttons[2].pszButtonText = MAKEINTRESOURCEW(4020);
    Board* board = Game::G->board;
    if (board && board->revealsAttempted > 0)
        buttons[0].pszButtonText = MAKEINTRESOURCEW(4026);
    config.pButtons = buttons;
    config.cButtons = 3;
    config.nDefaultButton = 1035;
    results[0] = 1035;
    results[1] = 1034;
    results[2] = 2;
    GameAudio::StopAllSounds();
    switch (DialogHelper::ShowDialog(&config, 0x9c, results, 3, 0, 0))
    {
    case 1035:
        Game::G->Reset(true, false, true);
        break;
    case 1034:
        Game::G->RestartLast();
        break;
    }
}

// FUNCTION: MINESWEEPER 0x0102004e
int __stdcall UIDialogs::ChangesWillStartNewGameDialog(HWND hWnd)
{
    if (!Game::G->board->revealedCount)
        return true;
    g_pRenderManager->Render(true);
    return SharedDialogs::OptionsChanged::Show(hWnd, Engine_IsMediaCenter());
}

// FUNCTION: MINESWEEPER 0x01020088
void __stdcall UIDialogs::StartExitGameDialog(HWND hWnd, bool inProgress)
{
    g_pRenderManager->Render(true);
    bool remember = false;
    if (inProgress)
    {
        int result = SharedDialogs::ExitGame::Show(hWnd, false, &remember);
        switch (result)
        {
        case 2:
            CancelClose = false;
            SaveOnExit = false;
            break;
        case 3:
            CancelClose = true;
            break;
        default:
            CancelClose = false;
            SaveOnExit = true;
            if (Game::G->DoesSaveExist())
            {
                int overwrite = SharedDialogs::OverwriteSavedGame::Show();
                switch (overwrite)
                {
                case 6:
                    Game::G->RemoveSavedGame();
                    break;
                case 7:
                    CancelClose = true;
                    SaveOnExit = false;
                    break;
                }
            }
            break;
        }
    }
    else
    {
        CancelClose = false;
        SaveOnExit = false;
    }
    if (remember && SaveOnExit && !CancelClose)
        Game::G->autoSaveGameOnExit = true;
}

// FUNCTION: MINESWEEPER 0x0102012c
void __stdcall UIDialogs::StartResetStatsDialog(HWND parent)
{
    ResetGameStats = SharedDialogs::ResetStatistics::Show(parent);
}

// FUNCTION: MINESWEEPER 0x01020142
void __stdcall UIDialogs::StartLoadBoardDialog(HWND parent)
{
    bool useAutoload = false;
    LoadOldBoard = SharedDialogs::LoadGame::Show(parent, false, &useAutoload);
    if (useAutoload)
        Game::G->autoContinueSaveGames = true;
}

static void ConfigureDifficultyDialog(TASKDIALOGCONFIG& config, TASKDIALOG_BUTTON* buttons)
{
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(4004);
    config.pszMainInstruction = MAKEINTRESOURCEW(4005);
    config.pszFooter = MAKEINTRESOURCEW(4006);
    config.nDefaultButton = 2;
    buttons[0].nButtonID = 2;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(4007);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(4008);
    buttons[2].nButtonID = -3;
    buttons[2].pszButtonText = MAKEINTRESOURCEW(4009);
    config.cButtons = 3;
    config.pButtons = buttons;
}

static INT_PTR CALLBACK DifficultyDialog(HWND dialog, UINT message, WPARAM key, LPARAM)
{
    if (message == WM_INITDIALOG)
    {
        DialogHelper::CenterDialog(dialog);
        SendMessageW(dialog, DM_SETDEFID, IDCANCEL, 0);
        SetFocus(GetDlgItem(dialog, IDCANCEL));
        return FALSE;
    }
    if (message != WM_COMMAND || HIWORD(key) != BN_CLICKED)
        return FALSE;
    EndDialog(dialog, LOWORD(key));
    return TRUE;
}

int UIDialogs::ChooseDifficulty(HWND owner, HMODULE language)
{
    if (!language)
        return Beginner;
    typedef HRESULT(WINAPI * ShowTaskDialog)(const TASKDIALOGCONFIG*, int*, int*, BOOL*);
    HMODULE controls = GetModuleHandleW(L"comctl32.dll");
    ShowTaskDialog show =
        controls ? reinterpret_cast<ShowTaskDialog>(GetProcAddress(controls, "TaskDialogIndirect")) : 0;
    if (show)
    {
        TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
        TASKDIALOG_BUTTON buttons[3];
        ConfigureDifficultyDialog(config, buttons);
        config.hwndParent = owner;
        config.hInstance = language;
        int selected = IDCANCEL;
        if (SUCCEEDED(show(&config, &selected, 0, 0)))
        {
            if (selected == -2)
                return Intermediate;
            if (selected == -3)
                return Expert;
            return Beginner;
        }
    }
    INT_PTR selected = DialogBoxParamW(language, MAKEINTRESOURCEW(151), owner, DifficultyDialog, 0);
    if (selected == 1008)
        return Intermediate;
    if (selected == 1009)
        return Expert;
    return Beginner;
}

// FUNCTION: MINESWEEPER 0x01020175
void __stdcall UIDialogs::StartChooseDifficultyDialog()
{
    g_pRenderManager->Render(true);
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[3];
    unsigned int results[3];
    ConfigureDifficultyDialog(config, buttons);
    results[0] = 2;
    results[1] = 1008;
    results[2] = 1009;
    GameAudio::StopAllSounds();
    switch (DialogHelper::ShowDialog(&config, 0x97, results, 3, 0, 0))
    {
    case 2:
        Game::G->difficulty = Beginner;
        break;
    case 1008:
        Game::G->difficulty = Intermediate;
        break;
    case 1009:
        Game::G->difficulty = Expert;
        break;
    }
}

// FUNCTION: MINESWEEPER 0x01020268
void __stdcall UIDialogs::OnLoseCommand(HWND hWnd, int command, HWND control, unsigned int notification)
{
    int x;
    int y;
    DialogHelper::GetDialogPosition(hWnd, &x, &y);
    Game::G->winLoseDialogX = x;
    Game::G->winLoseDialogY = y;
    switch (command)
    {
    case 2:
        Game::G->Reset(true, false, true);
        break;
    case 1004:
        PostMessageW(GetParent(hWnd), WM_CLOSE, 0, 0);
        break;
    case 1005:
        Game::G->RestartLast();
        break;
    default:
        return;
    }
    DialogHelper::DismissDialog(hWnd, 0);
}

// FUNCTION: MINESWEEPER 0x010202e9
INT_PTR CALLBACK UIDialogs::LoseDlgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        int x = Game::G->winLoseDialogX;
        int y = Game::G->winLoseDialogY;
        if (x >= 0 && y >= 0)
            DialogHelper::PositionDialog(hWnd, x, y);
        else
            DialogHelper::CenterDialog(hWnd);
        Str title;
        title.Format(strA44981ClaUiDial);
        wchar_t* titleText = LocalizeMessage(title.text);
        SetWindowTextW(hWnd, titleText);
        LocalFree(titleText);
        if (Game::G->board->difficulty != Custom)
        {
            GameStat* stat = Game::G->gameStats.GetGameStat(Game::G->board->difficulty);
            wchar_t* text = LocalizeMessage(strA42103UiLosedlg, stat->gamesPlayed);
            SetDlgItemTextW(hWnd, 1028, text);
            LocalFree(text);
            text = LocalizeMessage(strA63054UiLosedlg, stat->gamesWon);
            SetDlgItemTextW(hWnd, 1029, text);
            LocalFree(text);
            text = LocalizeMessage(strA44696UiLosedlg, stat->GetPercentWon());
            SetDlgItemTextW(hWnd, 1030, text);
            LocalFree(text);
            int bestTime = stat->GetHighScore(0)->score;
            if (bestTime != 1)
                text = LocalizeMessage(strA52124UiLosedlg, stat->GetHighScore(0)->score);
            else
                text = LocalizeMessage(strA52125UiLosedlg, stat->GetHighScore(0)->score);
            SetDlgItemTextW(hWnd, 1032, text);
            LocalFree(text);
            __time64_t now;
            _time64(&now);
            DialogHelper::SetStaticTextDate(hWnd, 1033, strA50159UiLosedlg, now, true);
            int elapsed = static_cast<int>(_floorf(Game::G->board->timeElapsed));
            if (elapsed != 1)
                text = LocalizeMessage(strA56310UiLosedlg, elapsed);
            else
                text = LocalizeMessage(strA56311UiLosedlg, 1);
            SetDlgItemTextW(hWnd, 1031, text);
            LocalFree(text);
            if (stat->GetHighScore(0)->score == 0)
            {
                ShowWindow(GetDlgItem(hWnd, 1032), SW_HIDE);
                ShowWindow(GetDlgItem(hWnd, 1033), SW_HIDE);
            }
        }
        else
        {
            HWND control = GetDlgItem(hWnd, 1004);
            HWND previous = GetWindow(GetDlgItem(hWnd, 1031), GW_HWNDPREV);
            WINDOWINFO info = {sizeof(info)};
            GetWindowInfo(hWnd, &info);
            int borderHeight = info.rcWindow.bottom - info.rcWindow.top + info.rcClient.top - info.rcClient.bottom -
                               2 * info.cyWindowBorders;
            RECT rect = {0};
            GetWindowRect(control, &rect);
            POINT point = {rect.right, rect.top};
            ScreenToClient(hWnd, &point);
            SetWindowPos(previous, 0, 0, (point.y - borderHeight) / 2, point.x, point.y, 0);
            SetWindowLongW(previous, GWL_STYLE, GetWindowLongW(previous, GWL_STYLE) | SS_CENTER);
            ShowWindow(GetDlgItem(hWnd, 1028), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1029), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1030), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1032), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1033), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1031), SW_HIDE);
            SetDlgItemTextW(hWnd, 1028, strString);
            SetDlgItemTextW(hWnd, 1029, strString);
            SetDlgItemTextW(hWnd, 1030, strString);
            SetDlgItemTextW(hWnd, 1032, strString);
            SetDlgItemTextW(hWnd, 1033, strString);
            SetDlgItemTextW(hWnd, 1031, strString);
        }
        return true;
    }
    case WM_COMMAND:
        OnLoseCommand(hWnd, LOWORD(wParam), reinterpret_cast<HWND>(lParam), HIWORD(wParam));
        return true;
    case WM_CLOSE:
        OnLoseCommand(hWnd, 2, 0, 0);
        return true;
    default:
        return false;
    }
}

// FUNCTION: MINESWEEPER 0x01020695
void __stdcall UIDialogs::StartLoseDialog()
{
    UITile::ClearRumble();
    g_pRenderManager->Render(true);
    GameAudio::StopAllSounds();
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x88), g_hWnd, LoseDlgProc, 2, false, 0, 0);
}

// FUNCTION: MINESWEEPER 0x010206c9
void __stdcall UIDialogs::OnWinCommand(HWND hWnd, int command, HWND control, unsigned int notification)
{
    HWND window = hWnd;
    int x;
    int y;
    DialogHelper::GetDialogPosition(window, &x, &y);
    Game::G->winLoseDialogX = x;
    Game::G->winLoseDialogY = y;
    switch (command)
    {
    case 2:
        Game::G->Reset(true, false, true);
        break;
    case 1027:
        PostMessageW(GetParent(window), WM_CLOSE, 0, 0);
        break;
    default:
        return;
    }
    DialogHelper::DismissDialog(window, 0);
}

// FUNCTION: MINESWEEPER 0x01020738
INT_PTR CALLBACK UIDialogs::WinDlgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        int x = Game::G->winLoseDialogX;
        int y = Game::G->winLoseDialogY;
        if (x >= 0 && y >= 0)
            DialogHelper::PositionDialog(hWnd, x, y);
        else
            DialogHelper::CenterDialog(hWnd);
        Str title;
        title.Format(strA43236ClaUiDial);
        wchar_t* titleText = LocalizeMessage(title.text);
        SetWindowTextW(hWnd, titleText);
        LocalFree(titleText);
        if (Game::G->board->difficulty != Custom)
        {
            GameStat* stat = Game::G->gameStats.GetGameStat(Game::G->board->difficulty);
            wchar_t* text = LocalizeMessage(strA59264UiWindlgG, stat->gamesPlayed);
            SetDlgItemTextW(hWnd, 1022, text);
            LocalFree(text);
            text = LocalizeMessage(strA59196UiWindlgG, stat->gamesWon);
            SetDlgItemTextW(hWnd, 1023, text);
            LocalFree(text);
            text = LocalizeMessage(strA55124UiWindlgP, stat->GetPercentWon());
            SetDlgItemTextW(hWnd, 1024, text);
            LocalFree(text);
            text = LocalizeMessage(strA52894UiWindlgB, stat->GetHighScore(0)->score);
            SetDlgItemTextW(hWnd, 1021, text);
            LocalFree(text);
            __time64_t now;
            _time64(&now);
            DialogHelper::SetStaticTextDate(hWnd, 1025, strA49826UiWindlgD, now, true);
            int elapsed = static_cast<int>(_floorf(Game::G->board->timeElapsed));
            text = LocalizeMessage(strA63615UiWindlgT, elapsed);
            SetDlgItemTextW(hWnd, 1020, text);
            LocalFree(text);
            if (Game::G->newHighScore)
                ShowWindow(GetDlgItem(hWnd, 1046), SW_SHOW);
        }
        else
        {
            HWND control = GetDlgItem(hWnd, 1027);
            HWND custom = GetDlgItem(hWnd, 1047);
            RECT rect = {0};
            GetWindowRect(control, &rect);
            POINT point = {rect.right, rect.top};
            ScreenToClient(hWnd, &point);
            SetWindowPos(custom, 0, 0, 0, point.x, point.y, 0);
            SetWindowLongW(custom, GWL_STYLE, GetWindowLongW(custom, GWL_STYLE) | SS_CENTER | SS_CENTERIMAGE);
            ShowWindow(GetDlgItem(hWnd, 1022), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1023), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1024), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1021), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1025), SW_HIDE);
            ShowWindow(GetDlgItem(hWnd, 1020), SW_HIDE);
            SetDlgItemTextW(hWnd, 1022, strString);
            SetDlgItemTextW(hWnd, 1023, strString);
            SetDlgItemTextW(hWnd, 1024, strString);
            SetDlgItemTextW(hWnd, 1021, strString);
            SetDlgItemTextW(hWnd, 1025, strString);
            SetDlgItemTextW(hWnd, 1020, strString);
        }
        return true;
    }
    case WM_COMMAND:
        OnWinCommand(hWnd, LOWORD(wParam), reinterpret_cast<HWND>(lParam), HIWORD(wParam));
        return true;
    case WM_CLOSE:
        OnWinCommand(hWnd, 2, 0, 0);
        return true;
    default:
        return false;
    }
}

// FUNCTION: MINESWEEPER 0x01020a56
void __stdcall UIDialogs::StartWinDialog()
{
    g_pRenderManager->Render(true);
    GameAudio::StopAllSounds();
    if (g_Flowerbed)
        DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0xa7), g_hWnd, WinDlgProc, 2, false, 0, 0);
    else
        DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x89), g_hWnd, WinDlgProc, 2, false, 0, 0);
}

// FUNCTION: MINESWEEPER 0x01020a94
void __stdcall UIDialogs::OnOptionCommand(HWND hDlg, int id, HWND control, unsigned int notification)
{
    if (id == 1)
    {
        EDifficulty difficulty = Game::G->difficulty;
        if (IsDlgButtonChecked(hDlg, 1014) == BST_CHECKED)
            difficulty = Beginner;
        else if (IsDlgButtonChecked(hDlg, 1015) == BST_CHECKED)
            difficulty = Intermediate;
        else if (IsDlgButtonChecked(hDlg, 1016) == BST_CHECKED)
            difficulty = Expert;
        else if (IsDlgButtonChecked(hDlg, 1010) == BST_CHECKED)
            difficulty = Custom;
        int mines = GetIntFromEditControl(hDlg, 0x3f4);
        int width = GetIntFromEditControl(hDlg, 0x3f3);
        int height = GetIntFromEditControl(hDlg, 0x3fb);
        bool startNew = true;
        if (difficulty == Custom)
        {
            if (Game::G->difficulty == Custom && width == Game::G->customWidth && height == Game::G->customHeight &&
                mines == Game::G->customMines)
            {
                startNew = false;
            }
            else
            {
                if (!ValidateOptions(hDlg))
                    return;
                if (Game::G->gameState == GameStatePlaying)
                    startNew = ChangesWillStartNewGameDialog(hDlg) != 0;
                Game::G->difficulty = Custom;
                Game::G->customWidth = width;
                Game::G->customHeight = height;
                Game::G->customMines = mines;
            }
        }
        else
        {
            if (difficulty == Game::G->difficulty)
            {
                startNew = false;
            }
            else
            {
                if (Game::G->gameState == GameStatePlaying && !ChangesWillStartNewGameDialog(hDlg))
                    startNew = false;
                Game::G->difficulty = difficulty;
            }
        }
        if (startNew)
            Game::G->Reset(true, false, true);
        Game::G->SetUserOptionSoundEnabled(IsDlgButtonChecked(hDlg, 1017) == BST_CHECKED);
        Game::G->SetUserOptionAnimationsEnabled(IsDlgButtonChecked(hDlg, 1002) == BST_CHECKED);
        Game::G->questionMarksEnabled = IsDlgButtonChecked(hDlg, 1013) == BST_CHECKED;
        Game::G->autoContinueSaveGames = IsDlgButtonChecked(hDlg, 1020) == BST_CHECKED;
        Game::G->SetTipsEnabled(IsDlgButtonChecked(hDlg, 1018) == BST_CHECKED);
        Game::G->autoSaveGameOnExit = IsDlgButtonChecked(hDlg, 1044) == BST_CHECKED;
        DialogHelper::DismissDialog(hDlg, 0);
        return;
    }
    if (id == 2)
    {
        DialogHelper::DismissDialog(hDlg, 0);
        return;
    }
    if (id == 1010 || id == 1014 || id == 1015 || id == 1016)
    {
        if (notification == BN_CLICKED)
        {
            EnableWindow(GetDlgItem(hDlg, 1011), id == 1010);
            EnableWindow(GetDlgItem(hDlg, 1019), id == 1010);
            EnableWindow(GetDlgItem(hDlg, 1012), id == 1010);
            EnableWindow(GetDlgItem(hDlg, 1041), id == 1010);
            EnableWindow(GetDlgItem(hDlg, 1042), id == 1010);
            EnableWindow(GetDlgItem(hDlg, 1043), id == 1010);
        }
        return;
    }
    if (id >= 1011 && id <= 1012 || id == 1019)
    {
        UIBoardCanvas* canvas = Game::G->canvas;
        int width = GetIntFromEditControl(hDlg, 0x3f3);
        int height = GetIntFromEditControl(hDlg, 0x3fb);
        int mines = GetIntFromEditControl(hDlg, 0x3f4);
        if (notification == EN_CHANGE)
        {
            HWND def = GetDlgItem(hDlg, 2);
            if (GetFocus() == def)
                return;
            ValidateOptions(hDlg);
        }
        if (width != canvas->maxBoardWidth || height != canvas->maxBoardHeight || mines != canvas->maxMines)
        {
            CheckDlgButton(hDlg, 1014, BST_UNCHECKED);
            CheckDlgButton(hDlg, 1015, BST_UNCHECKED);
            CheckDlgButton(hDlg, 1016, BST_UNCHECKED);
            CheckDlgButton(hDlg, 1010, BST_CHECKED);
        }
    }
}

// FUNCTION: MINESWEEPER 0x01020e37
INT_PTR CALLBACK UIDialogs::OptionDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(hDlg);
        SendDlgItemMessageW(hDlg, 1012, EM_SETLIMITTEXT, 5, 0);
        SendDlgItemMessageW(hDlg, 1011, EM_SETLIMITTEXT, 5, 0);
        SendDlgItemMessageW(hDlg, 1019, EM_SETLIMITTEXT, 5, 0);
        SetDlgItemInt(hDlg, 1012, Game::G->customMines, false);
        SetDlgItemInt(hDlg, 1011, Game::G->customWidth, false);
        SetDlgItemInt(hDlg, 1019, Game::G->customHeight, false);
        if (!g_pAudio->GetDS())
            EnableWindow(GetDlgItem(hDlg, 1017), false);
        CheckDlgButton(hDlg, 1017, Game::G->userOptionSoundEnabled != 0);
        if (g_pRenderManager->IsRGBRast())
            EnableWindow(GetDlgItem(hDlg, 1002), false);
        CheckDlgButton(hDlg, 1002, Game::G->animationsEnabled != 0);
        CheckDlgButton(hDlg, 1013, Game::G->questionMarksEnabled != 0);
        CheckDlgButton(hDlg, 1020, Game::G->autoContinueSaveGames != 0);
        CheckDlgButton(hDlg, 1018, Game::G->tipsEnabled != 0);
        CheckDlgButton(hDlg, 1044, Game::G->autoSaveGameOnExit != 0);
        EDifficulty difficulty = Game::G->difficulty;
        CheckDlgButton(hDlg, 1014, difficulty == Beginner);
        CheckDlgButton(hDlg, 1015, difficulty == Intermediate);
        CheckDlgButton(hDlg, 1016, difficulty == Expert);
        CheckDlgButton(hDlg, 1010, difficulty == Custom);
        bool isCustom = difficulty == Custom;
        EnableWindow(GetDlgItem(hDlg, 1011), isCustom);
        EnableWindow(GetDlgItem(hDlg, 1019), isCustom);
        EnableWindow(GetDlgItem(hDlg, 1012), isCustom);
        EnableWindow(GetDlgItem(hDlg, 1041), isCustom);
        EnableWindow(GetDlgItem(hDlg, 1042), isCustom);
        EnableWindow(GetDlgItem(hDlg, 1043), isCustom);
        return true;
    }
    case WM_COMMAND:
        OnOptionCommand(hDlg, LOWORD(wParam), reinterpret_cast<HWND>(lParam), HIWORD(wParam));
        return true;
    case WM_CLOSE:
        DialogHelper::DismissDialog(hDlg, 0);
        return true;
    default:
        return false;
    }
}

// FUNCTION: MINESWEEPER 0x010210af
void __stdcall UIDialogs::StartOptionDialog()
{
    g_pRenderManager->Render(true);
    GameAudio::StopAllSounds();
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x93), g_hWnd, OptionDlgProc, 2, false, 0, 0);
}

// FUNCTION: MINESWEEPER 0x010210de
void __stdcall ChangeAppearanceDialog::Show()
{
    Array<wchar_t*> gameStyleNames(16);
    Array<wchar_t*> gameStyleThumbnails(16);
    Array<wchar_t*> boardStyleNames(16);
    Array<wchar_t*> boardStyleThumbnails(16);
    for (int i = 0; i < static_cast<int>(Game::G->gameStyleNames.count); ++i)
        gameStyleNames.Add(Game::G->gameStyleNames.data[i]->text);
    for (int i = 0; i < static_cast<int>(Game::G->boardStyleNames.count); ++i)
        boardStyleNames.Add(Game::G->boardStyleNames.data[i]->text);
    for (int i = 0; i < static_cast<int>(Game::G->gameStyleNames.count); ++i)
        gameStyleThumbnails.Add(Game::G->gameStyleThumbnails.data[i]->text);
    for (int i = 0; i < static_cast<int>(Game::G->boardStyleNames.count); ++i)
        boardStyleThumbnails.Add(Game::G->boardStyleThumbnails.data[i]->text);
    SharedDialogs::ChangeAppearance::SShowInfo info;
    info.instance = g_hInstance;
    info.owner = g_hWnd;
    info.streamFromFile = reinterpret_cast<void*>(&DialogHelper::StreamFromFileCallback);
    info.streamCallback = reinterpret_cast<void*>(&ChangeAppearanceLogCallback);
    info.randomArt = Game::G->useRandomArt;
    info.gameStyleThumbnails = &gameStyleThumbnails;
    info.gameStyleNames = &gameStyleNames;
    info.gameStyleLabel = strA42350Changeapp;
    info.selectedGameStyle = Game::G->gameStyleIndex;
    info.boardStyleThumbnails = &boardStyleThumbnails;
    info.boardStyleNames = &boardStyleNames;
    info.boardStyleLabel = strA42351Changeapp;
    info.selectedBoardStyle = Game::G->boardStyleIndex;
    info.randomLabel = strA42352Changeapp;
    if (SharedDialogs::ChangeAppearance::Show(info) == true)
    {
        int gameStyle = Game::G->gameStyleIndex;
        if (info.selectedGameStyle != -1 && static_cast<unsigned int>(info.selectedGameStyle) < gameStyleNames.count)
            gameStyle = info.selectedGameStyle;
        int boardStyle = Game::G->boardStyleIndex;
        if (info.selectedBoardStyle != -1 && static_cast<unsigned int>(info.selectedBoardStyle) < boardStyleNames.count)
            boardStyle = info.selectedBoardStyle;
        Game::G->useRandomArt = info.randomArt;
        if (info.randomArt)
            Game::G->RandomizeArt(true);
        else
            Game::G->SetArt(gameStyle, boardStyle, true);
    }
}

// FUNCTION: MINESWEEPER 0x010212b7
void __stdcall UIDialogs::StartChangeAppearanceDialog()
{
    g_pRenderManager->Render(true);
    GameAudio::StopAllSounds();
    ChangeAppearanceDialog::Show();
}

// FUNCTION: MINESWEEPER 0x010212ce
void __stdcall UIDialogs::OnStatisticsCommand(HWND hDlg, int id, HWND control, unsigned int notification)
{
    switch (id)
    {
    case 2:
        DialogHelper::DismissDialog(hDlg, 0);
        break;
    case 1001:
        StartResetStatsDialog(hDlg);
        if (ResetGameStats)
        {
            for (int i = 1; i <= 3; ++i)
            {
                GameStats* stats = &Game::G->gameStats;
                GameStat* stat = stats->GetGameStat(static_cast<EDifficulty>(i));
                stat->Reset(true);
            }
        }
        UpdateStatsDlg(hDlg, GetDlgItem(hDlg, 1018));
        break;
    case 1018:
        UpdateStatsDlg(hDlg, control);
        break;
    default:
        break;
    }
}

// FUNCTION: MINESWEEPER 0x01021349
INT_PTR CALLBACK UIDialogs::StatsDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(hDlg);
        HWND list = GetDlgItem(hDlg, 1018);
        for (unsigned int i = 0; i < 3; ++i)
        {
            Str name = EDifficultyToLocalizedStr(static_cast<EDifficulty>(i + 1));
            SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.text));
            SendMessageW(list, LB_SETITEMDATA, i, i + 1);
        }
        int difficulty = Game::G->board->difficulty;
        if (difficulty == Custom)
            difficulty = Beginner;
        SendMessageW(list, LB_SETCURSEL, difficulty - 1, 0);
        PostMessageW(hDlg, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(GetDlgItem(hDlg, 1018)), true);
        Str username = RequestGetUsername(64);
        wchar_t* title;
        if (!username.Equals(strString))
            title = LocalizeMessage(strA47675UiStatsMi, username.text);
        else
            title = LocalizeMessage(strA57833UiStatsMi, username.text);
        SetWindowTextW(hDlg, title);
        LocalFree(title);
        UpdateStatsDlg(hDlg, list);
        return false;
    }
    case WM_CLOSE:
        DialogHelper::DismissDialog(hDlg, 0);
    case WM_COMMAND:
        OnStatisticsCommand(hDlg, LOWORD(wParam), reinterpret_cast<HWND>(lParam), HIWORD(wParam));
        return true;
    default:
        return false;
    }
}

// FUNCTION: MINESWEEPER 0x010214c1
void __stdcall UIDialogs::StartStatsDialog()
{
    g_pRenderManager->Render(true);
    GameAudio::StopAllSounds();
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x65), g_hWnd, StatsDlgProc, 2, false, 0, 0);
}
