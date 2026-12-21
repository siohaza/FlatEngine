#include "game.h"
#include "tip.h"
#include "button.h"
#include "dialog.h"
#include "prefs.h"
#include "dxut.h"
#include "managers.h"
#include "gamerules.h"
#include <windows.h>
#include <commctrl.h>

extern Game* g_pGame;
extern GamePrefs g_Prefs;
extern GameInfo g_GameInfo;
extern bool __stdcall QueryResetStatistics(HWND parent);
extern INT_PTR CALLBACK GameOverDialogProcPVP(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
extern INT_PTR CALLBACK LoseDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
Str __stdcall RequestGetUsername(unsigned long size);
int __stdcall round(float value);
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
double __stdcall DXUTGetTime();
void __stdcall DXUTSetOverrideNoExitConfirmation(bool value);

double g_gameOverTipTime;

// FUNCTION: CHESS 0x010493e1
void Game::SavePrefs()
{
    Prefs prefs;
    prefs.DumpPrefs(g_Prefs, g_GameInfo);
}

// FUNCTION: CHESS 0x0104943a
void Game::OnFramePreRender(IDirect3DDevice9* device)
{
    m_tip->OnFramePreRender(device);
    if (DXUTGetOverrideMediaCenter())
    {
        if (m_buttons[0])
            m_buttons[0]->OnFramePreRender(device);
        if (m_buttons[1])
            m_buttons[1]->OnFramePreRender(device);
        if (m_buttons[2])
            m_buttons[2]->OnFramePreRender(device);
    }
}

// FUNCTION: CHESS 0x01049529
void Game::ShowTip(ETipBubble bubble, const Str& title, const Str& text, float duration)
{
    if (g_Prefs.m_showTips)
        m_tip->Show(bubble, title, text, duration);
}

// FUNCTION: CHESS 0x01049b46
void Game::AddWin()
{
    if ((!g_GameInfo.m_blackHuman || !g_GameInfo.m_whiteHuman) && g_GameInfo.m_computerResultPending)
    {
        g_GameInfo.m_computerResultPending = false;
        int index = g_GameInfo.m_difficulty;
        g_GameInfo.m_statistics[GameInfo::GamesPlayed][index]++;
        g_GameInfo.m_statistics[GameInfo::GamesWon][index]++;
        g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index]++;
        g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index] = 0;
        g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index] = 0;
        if (g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index] >
            g_GameInfo.m_statistics[GameInfo::LongestWinStreak][index])
            g_GameInfo.m_statistics[GameInfo::LongestWinStreak][index] =
                g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index];
        SavePrefs();
    }
}

// FUNCTION: CHESS 0x01049bc8
void Game::AddLoss()
{
    if ((!g_GameInfo.m_blackHuman || !g_GameInfo.m_whiteHuman) && g_GameInfo.m_computerResultPending)
    {
        g_GameInfo.m_computerResultPending = false;
        int index = g_GameInfo.m_difficulty;
        g_GameInfo.m_statistics[GameInfo::GamesPlayed][index]++;
        g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index] = 0;
        g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index]++;
        g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index] = 0;
        if (g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index] >
            g_GameInfo.m_statistics[GameInfo::LongestLossStreak][index])
            g_GameInfo.m_statistics[GameInfo::LongestLossStreak][index] =
                g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index];
        SavePrefs();
    }
}

// FUNCTION: CHESS 0x01049c3c
void Game::AddDraw()
{
    if ((!g_GameInfo.m_blackHuman || !g_GameInfo.m_whiteHuman) && g_GameInfo.m_computerResultPending)
    {
        g_GameInfo.m_computerResultPending = false;
        int index = g_GameInfo.m_difficulty;
        g_GameInfo.m_statistics[GameInfo::GamesPlayed][index]++;
        g_GameInfo.m_statistics[GameInfo::GamesDrawn][index]++;
        g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index] = 0;
        g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index] = 0;
        g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index]++;
        if (g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index] >
            g_GameInfo.m_statistics[GameInfo::LongestDrawnStreak][index])
            g_GameInfo.m_statistics[GameInfo::LongestDrawnStreak][index] =
                g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index];
        SavePrefs();
    }
}

// FUNCTION: CHESS 0x0104a03d
void Game::LoadPrefs()
{
    Prefs prefs;
    m_prefsLoaded = prefs.LoadPrefs(&g_Prefs, &g_GameInfo);
    SetPlaySound(g_Prefs.m_playSound);
    SetPlayAnimation(g_Prefs.m_playAnimations);
}

// FUNCTION: CHESS 0x0104a788
void Game::ShowTipByID(unsigned int tipId, float duration)
{
    if (g_Prefs.m_soundActive)
    {
        if (m_sounds[3])
            m_sounds[3]->Play(0, 0, 0, -1, 0);
    }
    Str title(0x71);
    Str text(tipId);
    ShowTip(TIP_BUBBLE_RED, title, text, duration);
}

// FUNCTION: CHESS 0x0104a820
void Game::ShowInvalidMoveTip(Move move)
{
    switch (move.moveType)
    {
    case 1:
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.fromX, move.fromY);
        if (!piece)
            return;
        switch (piece->GetPieceType())
        {
        case PIECE_PAWN:
            ShowTipByID(0x86, 30.0f);
            break;
        case PIECE_KNIGHT:
            ShowTipByID(0x87, 30.0f);
            break;
        case PIECE_BISHOP:
            ShowTipByID(0x88, 30.0f);
            break;
        case PIECE_ROOK:
            ShowTipByID(0x89, 30.0f);
            break;
        case PIECE_QUEEN:
            ShowTipByID(0x8A, 30.0f);
            break;
        case PIECE_KING:
            ShowTipByID(0x8B, 30.0f);
            break;
        default:
            ShowTipByID(0x78, 30.0f);
            break;
        }
        break;
    }
    case 2:
        ShowTipByID(0x79, 30.0f);
        break;
    case 3:
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.fromX, move.fromY);
        if (!piece)
            return;
        ESide side = piece->GetSide();
        if (m_rules.IsKingInCheck(m_state.GetBoard(), side, 0))
        {
            ShowTipByID(0x7A, 30.0f);
            return;
        }
        if (piece->GetPieceType() == PIECE_KING)
            ShowTipByID(0x8C, 30.0f);
        else
            ShowTipByID(0xD4, 30.0f);
        break;
    }
    default:
        if (move.moveType == 4)
            ShowTipByID(0x7B, 30.0f);
        else if (move.moveType == 5)
            ShowTipByID(0x7C, 30.0f);
        else
            ShowTipByID(0x77, 30.0f);
        break;
    }
}

// FUNCTION: CHESS 0x0104a968
void Game::ShowGameOverTip()
{
    if (m_animationEvents.GetSize() == 0)
    {
        CDXUTTimer* timer = DXUTGetGlobalTimer();
        double time = timer->GetAbsoluteTime();
        if (g_gameOverTipTime + 5.0 <= time)
        {
            g_gameOverTipTime = time;
            ShowTipByID(0xA6, 30.0f);
        }
    }
}

// FUNCTION: CHESS 0x0104ac66
INT_PTR CALLBACK GameOverDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hDlg);
        Str text;
        HWND item = GetDlgItem(hDlg, 1057);
        HFONT font = reinterpret_cast<HFONT>(SendMessageW(item, 0x31, 0, 0));
        LOGFONTW logFont;
        memset(&logFont, 0, sizeof(logFont));
        if (GetObjectW(font, 92, &logFont))
        {
            logFont.lfWeight = 700;
            HFONT newFont = CreateFontIndirectW(&logFont);
            SendMessageW(item, 0x30, reinterpret_cast<WPARAM>(newFont), 1);
        }

        int index = g_GameInfo.m_difficulty;
        {
            Str fmt(0xB2);
            text.Format(fmt.text, index + 1);
            SetDlgItemTextW(hDlg, 1057, text.text);
        }
        {
            Str fmt(0xBC);
            text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::GamesPlayed][index]);
            SetDlgItemTextW(hDlg, 1052, text.text);
        }
        {
            Str fmt(0xBD);
            text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::GamesWon][index]);
            SetDlgItemTextW(hDlg, 1053, text.text);
        }
        {
            Str fmt(0xBE);
            text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::GamesDrawn][index]);
            SetDlgItemTextW(hDlg, 1055, text.text);
        }

        int played = g_GameInfo.m_statistics[GameInfo::GamesPlayed][index];
        int winPercent = 0;
        int drawPercent = 0;
        if (played > 0)
        {
            winPercent = round(static_cast<float>(
                static_cast<double>(g_GameInfo.m_statistics[GameInfo::GamesWon][index]) * 100.0 / played));
            drawPercent = round(static_cast<float>(
                static_cast<double>(g_GameInfo.m_statistics[GameInfo::GamesDrawn][index]) * 100.0 / played));
        }
        {
            Str fmt(0xBF);
            text.Format(fmt.text, winPercent);
            SetDlgItemTextW(hDlg, 1054, text.text);
        }
        {
            Str fmt(0xC0);
            text.Format(fmt.text, drawPercent);
            SetDlgItemTextW(hDlg, 1056, text.text);
        }

        unsigned int textId = 62149;
        unsigned int titleId = 62148;
        switch (g_GameInfo.m_gameResult)
        {
        case 0:
            return 0;
        case 1:
            if (g_GameInfo.m_blackHuman == 1)
            {
                textId = 62150;
                titleId = 62147;
            }
            else
            {
                titleId = 62146;
            }
            break;
        case 2:
            if (g_GameInfo.m_blackHuman == 1)
            {
                titleId = 62146;
            }
            else
            {
                textId = 62150;
                titleId = 62147;
            }
            break;
        case 3:
            if (g_GameInfo.m_blackHuman == 1)
            {
                textId = 62150;
                titleId = 62147;
            }
            else
            {
                textId = 104;
                titleId = 62146;
            }
            break;
        case 4:
            if (g_GameInfo.m_blackHuman == 1)
            {
                textId = 105;
                titleId = 62146;
            }
            else
            {
                textId = 62150;
                titleId = 62147;
            }
            break;
        case 7:
            textId = 108;
            break;
        case 8:
            textId = 109;
            break;
        case 9:
            textId = 110;
            break;
        case 10:
            textId = 111;
            break;
        default:
            break;
        }
        {
            Str endText(textId);
            SetDlgItemTextW(hDlg, 1041, endText.text);
        }
        {
            Str title(titleId);
            SetWindowTextW(hDlg, title.text);
        }
        return 1;
    }
    if (message == 0x111)
    {
        if (wParam == 2)
        {
            DialogHelper::DismissDialog(hDlg, 2);
            return 1;
        }
        if (wParam == 3)
        {
            DialogHelper::DismissDialog(hDlg, 3);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x0104b03f
int __stdcall RefreshStatsDisplay(HWND hDlg)
{
    HWND list = GetDlgItem(hDlg, 1076);
    int index = static_cast<int>(SendMessageW(list, LB_GETCURSEL, 0, 0));
    if (index == -1)
        index = 0;
    int played = g_GameInfo.m_statistics[GameInfo::GamesPlayed][index];
    int winPercent = 0;
    int drawPercent = 0;
    if (played > 0)
    {
        winPercent = round(static_cast<float>(static_cast<double>(g_GameInfo.m_statistics[GameInfo::GamesWon][index]) *
                                              100.0 / played));
        drawPercent = round(static_cast<float>(
            static_cast<double>(g_GameInfo.m_statistics[GameInfo::GamesDrawn][index]) * 100.0 / played));
    }
    Str fmt;
    Str text;
    fmt = Str(0xD5);
    text.Format(fmt.text, played);
    SetDlgItemTextW(hDlg, 1042, text.text);
    fmt = Str(0xD6);
    text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::GamesWon][index]);
    SetDlgItemTextW(hDlg, 1043, text.text);
    fmt = Str(0xD7);
    text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::GamesDrawn][index]);
    SetDlgItemTextW(hDlg, 1044, text.text);
    fmt = Str(0xD8);
    text.Format(fmt.text, winPercent);
    SetDlgItemTextW(hDlg, 1045, text.text);
    fmt = Str(0xD9);
    text.Format(fmt.text, drawPercent);
    SetDlgItemTextW(hDlg, 1046, text.text);
    fmt = Str(0x417);
    text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::LongestWinStreak][index]);
    SetDlgItemTextW(hDlg, 1047, text.text);
    fmt = Str(0x418);
    text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::LongestLossStreak][index]);
    SetDlgItemTextW(hDlg, 1048, text.text);
    fmt = Str(0x419);
    text.Format(fmt.text, g_GameInfo.m_statistics[GameInfo::LongestDrawnStreak][index]);
    SetDlgItemTextW(hDlg, 1049, text.text);

    int drawStreak = g_GameInfo.m_statistics[GameInfo::CurrentDrawnStreak][index];
    int lossStreak = g_GameInfo.m_statistics[GameInfo::CurrentLossStreak][index];
    int winStreak = g_GameInfo.m_statistics[GameInfo::CurrentWinStreak][index];
    if (drawStreak > 0)
    {
        fmt = Str(drawStreak == 1 ? 0x41E : 0x41F);
        text.Format(fmt.text, drawStreak);
    }
    else if (lossStreak > 0)
    {
        fmt = Str(lossStreak == 1 ? 0x41C : 0x41D);
        text.Format(fmt.text, lossStreak);
    }
    else
    {
        fmt = Str(winStreak == 1 ? 0x41A : 0x41B);
        text.Format(fmt.text, winStreak);
    }
    SetDlgItemTextW(hDlg, 1050, text.text);

    bool anyPlayed = false;
    for (int i = 0; i < 10; ++i)
    {
        if (g_GameInfo.m_statistics[GameInfo::GamesPlayed][i] > 0)
            anyPlayed = true;
    }
    HWND resetButton = GetDlgItem(hDlg, 1057);
    if (anyPlayed)
    {
        EnableWindow(resetButton, TRUE);
    }
    else
    {
        if (GetFocus() == resetButton)
            PostMessageW(hDlg, 0x28, reinterpret_cast<WPARAM>(resetButton), 1);
        EnableWindow(resetButton, FALSE);
    }
    return 1;
}

// FUNCTION: CHESS 0x0104b4ed
INT_PTR CALLBACK StatisticsDialogProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hWnd);
        Str username = RequestGetUsername(255);
        Str title;
        if (username.length != 0)
        {
            Str fmt(0xA1);
            title.Format(fmt.text, username.text);
        }
        else
        {
            title = Str(0xA1);
        }
        SetWindowTextW(hWnd, title.text);
        HWND list = GetDlgItem(hWnd, 1076);
        Str fmt(0xF2D1);
        for (int i = 1; i <= 10; ++i)
        {
            Str item;
            item.Format(fmt.text, i);
            SendMessageW(list, LB_INSERTSTRING, 0xFFFFFFFF, reinterpret_cast<LPARAM>(item.text));
        }
        SendMessageW(list, LB_SETCURSEL, 0, 0);
        PostMessageW(hWnd, 0x28, reinterpret_cast<WPARAM>(list), 1);
        return RefreshStatsDisplay(hWnd);
    }
    if (message != 0x111)
        return 0;
    if (wParam == 1057)
    {
        if (QueryResetStatistics(hWnd))
        {
            for (int i = 0; i < 10; ++i)
            {
                for (int j = 0; j < 9; ++j)
                    g_GameInfo.m_statistics[j][i] = 0;
            }
            g_pGame->SavePrefs();
        }
        return RefreshStatsDisplay(hWnd);
    }
    if (wParam == 2)
    {
        DialogHelper::DismissDialog(hWnd, 0);
        return 1;
    }
    if (wParam == 66612)
        return RefreshStatsDisplay(hWnd) != 0;
    return 0;
}

// FUNCTION: CHESS 0x0104b7c0
void Game::InitSound()
{
    if (m_soundManager.Initialize(DXUTGetHWND(), 1) >= 0)
    {
        const wchar_t* files[11] = {
            L"Media/Sound/Check.wav",       L"Media/Sound/CheckmateLose.wav",   L"Media/Sound/CheckmateWin.wav",
            L"Media/Sound/IllegalMove.wav", L"Media/Sound/MovePiece1.wav",      L"Media/Sound/MovePiece2.wav",
            L"Media/Sound/MovePiece3.wav",  L"Media/Sound/MovePiece4.wav",      L"Media/Sound/MovePiece5.wav",
            L"Media/Sound/MovePiece6.wav",  L"Media/Sound/Chess_PieceTaken.wav"};
        for (int i = 0; i < 11; ++i)
        {
            Str fileName(files[i]);
            LoadSound(&m_sounds[i], fileName);
        }
    }
}

// FUNCTION: CHESS 0x0104ba30
void Game::ShowGameOverDialog()
{
    bool pvp = g_GameInfo.m_blackHuman && g_GameInfo.m_whiteHuman;
    DXUTPause(true, true);
    bool mediaCenter = DXUTGetOverrideMediaCenter();
    int result;
    if (pvp)
    {
        if (mediaCenter)
        {
            result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0xF3), DXUTGetHWND(), GameOverDialogProcPVP, 2, true,
                                                70, 0);
        }
        else
        {
            result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x135), DXUTGetHWND(), GameOverDialogProcPVP, 2, false,
                                                0, 0);
        }
    }
    else if (mediaCenter)
    {
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0xF7), DXUTGetHWND(), GameOverDialogProc, 2, false, 70, 0);
    }
    else
    {
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(9), DXUTGetHWND(), GameOverDialogProc, 2, false, 0, 0);
    }
    DXUTPause(false, false);
    if (result == 3)
    {
        DXUTSetOverrideNoExitConfirmation(true);
        SendMessageW(DXUTGetHWND(), WM_CLOSE, 0, 0);
    }
    else if (result == 2)
    {
        m_restartPending = true;
    }
}

// FUNCTION: CHESS 0x0104bb0c
void Game::ResignGame()
{
    if (m_state.GetTurn() == SIDE_WHITE && g_GameInfo.m_whiteHuman)
    {
        g_GameInfo.m_gameResult = 4;
    }
    else if (m_state.GetTurn() == SIDE_BLACK && g_GameInfo.m_blackHuman)
    {
        g_GameInfo.m_gameResult = 3;
    }
    else if (!g_GameInfo.m_whiteHuman)
    {
        if (!g_GameInfo.m_blackHuman)
            return;
        g_GameInfo.m_gameResult = 3;
    }
    else
    {
        g_GameInfo.m_gameResult = 4;
    }
    AddLoss();
    EndGame();
    SavePrefs();
    ShowGameOverDialog();
}

// FUNCTION: CHESS 0x0104bb81
void Game::ShowStatistics()
{
    DXUTPause(true, true);
    if (!DXUTGetOverrideMediaCenter())
        ShowCursor(TRUE);
    DialogBoxParamW(LoadLocalizedStringResources() ? LoadLocalizedStringResources() : GetModuleHandleW(NULL),
                    MAKEINTRESOURCEW(0xA7), DXUTGetHWND(), StatisticsDialogProc, 0);
    if (!DXUTGetOverrideMediaCenter())
        ShowCursor(FALSE);
    DXUTPause(false, false);
}

// FUNCTION: CHESS 0x0104bbd8
bool Game::ReturnToGame()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = 24;
    unsigned int titleId;
    unsigned int instructionId;
    unsigned int footerId;
    if (g_GameInfo.m_gameResult == 1)
    {
        if (g_GameInfo.m_blackHuman == 0)
            return false;
        titleId = 62151;
        instructionId = 62153;
        footerId = 173;
    }
    else if (g_GameInfo.m_gameResult == 2)
    {
        if (g_GameInfo.m_whiteHuman == 0)
            return false;
        titleId = 62151;
        instructionId = 62153;
        footerId = 173;
    }
    else if (static_cast<unsigned int>(g_GameInfo.m_gameResult - 7) <= 3)
    {
        titleId = 62152;
        instructionId = 62154;
        footerId = 174;
    }
    else
    {
        return false;
    }
    config.pszWindowTitle = MAKEINTRESOURCEW(titleId);
    config.pszMainInstruction = MAKEINTRESOURCEW(instructionId);
    config.pszFooter = MAKEINTRESOURCEW(footerId);
    config.nDefaultButton = 2;
    buttons[0].nButtonID = 2;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(62156);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(62155);
    config.cButtons = 2;
    config.pButtons = buttons;
    results[0] = 2;
    results[1] = 1081;
    DXUTPause(true, true);
    int result;
    if (DXUTGetOverrideMediaCenter())
    {
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0xED), DXUTGetHWND(), LoseDialogProc, 2, true, 70, 0);
    }
    else
    {
        result = DialogHelper::ShowDialog(&config, 0xBF, results, 2, 0x446, 0);
    }
    bool accepted = result == 1081;
    DXUTPause(false, false);
    return accepted;
}

// FUNCTION: CHESS 0x0104bce7
void Game::ProcessGameOver()
{
    if (m_gameOverPending)
    {
        if (m_animationEvents.GetSize() <= 0 && !m_playMoveSound && !m_playCheckmateWinSound)
        {
            double winTime = m_checkmateWinTime;
            if (DXUTGetTime() >= winTime && !m_playCheckmateLoseSound)
            {
                double loseTime = m_checkmateLoseTime;
                if (DXUTGetTime() >= loseTime)
                {
                    double gameOverTime = m_gameOverTime;
                    if (DXUTGetTime() >= gameOverTime && !m_playPieceTakenSound)
                    {
                        m_gameOverPending = false;
                        if (ReturnToGame())
                        {
                            DXUTPause(true, true);
                            HMENU menu = GetMenu(DXUTGetHWND());
                            EnableMenuItem(menu, 0x800B, 1);
                            DXUTPause(false, false);
                        }
                        else
                        {
                            ShowGameOverDialog();
                            ResetCheckmateSquares();
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: CHESS 0x0104bde6
void Game::KeyboardProc(unsigned int key, bool down, bool alt, bool ctrl)
{
    if (m_state.IsActive())
    {
        if (m_animationEvents.GetSize() == 0 && !m_tip->KeyboardProc(key, down, alt, ctrl))
        {
            if (down &&
                (key == VK_UP || key == VK_DOWN || key == VK_LEFT || key == VK_RIGHT || key == VK_RETURN ||
                 key == VK_SPACE || key == VK_ESCAPE) &&
                !m_camera.IsAtNeutral())
            {
                m_camera.StartCameraAnimation(0.1f, 0.7f);
            }
            if (!m_whitePlayer->KeyboardProc(m_state.GetBoard(), key, down, alt, ctrl))
                ShowTipByID(0x9F, 30.0f);
            if (!m_blackPlayer->KeyboardProc(m_state.GetBoard(), key, down, alt, ctrl))
                ShowTipByID(0x96, 30.0f);
        }
    }
    else if (down && (key == VK_RETURN || key == VK_SPACE || key == VK_LEFT || key == VK_RIGHT || key == VK_UP ||
                      key == VK_DOWN))
    {
        ShowGameOverTip();
    }
}

// FUNCTION: CHESS 0x0104bf2f
void Game::MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y,
                     const D3DXMATRIX& world, const D3DXMATRIX& projection)
{
    if (!m_state.IsActive() && left)
        ShowGameOverTip();
    if (m_animationEvents.GetSize() != 0 || m_state.GetBoardCount() - 1 < 0)
    {
        if (left)
            m_forceEventEnd = true;
    }
    else if (!m_tip->MouseProc(left, right, middle, x1, x2, unused, x, y))
    {
        if (!m_whitePlayer->MouseProc(m_state.GetBoard(), left, right, middle, x1, x2, unused, x, y, world, projection))
            ShowTipByID(0x9F, 30.0f);
        if (!m_blackPlayer->MouseProc(m_state.GetBoard(), left, right, middle, x1, x2, unused, x, y, world, projection))
            ShowTipByID(0x96, 30.0f);
    }
}

// FUNCTION: CHESS 0x0104c03b
void Game::DoDefaultAction(int x, int y)
{
    if (m_state.IsActive())
    {
        if (m_animationEvents.GetSize() == 0)
        {
            if (m_state.GetTurn() == SIDE_WHITE)
            {
                if (!m_whitePlayer->DoDefaultAction(m_state.GetBoard(), x, y))
                    ShowTipByID(0x9F, 30.0f);
            }
            if (m_state.GetTurn() == SIDE_BLACK)
            {
                if (!m_blackPlayer->DoDefaultAction(m_state.GetBoard(), x, y))
                    ShowTipByID(0x96, 30.0f);
            }
        }
    }
    else
    {
        ShowGameOverTip();
    }
}
