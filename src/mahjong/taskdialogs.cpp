#include "support.h"
#include "gamesolitaire.h"
#include "gamestats.h"
#include "tilegrid.h"
#include "../runtime/oberlib/dialog.h"
#include <windows.h>
#undef PlaySound

// FUNCTION: MAHJONG 0x01022840
void __stdcall MahjongTaskDialogs::StartNewGameDialog()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(0x39d);
    config.pszMainInstruction = MAKEINTRESOURCEW(0x38c);
    config.nDefaultButton = 1;

    int result;
    if (GameSolitaire::G->m_tileGrid->m_modified)
    {
        unsigned int results[4];
        results[0] = 1;
        results[1] = 0x459;
        results[2] = 0x45b;
        results[3] = 2;
        TASKDIALOG_BUTTON buttons[4];
        buttons[0].nButtonID = 1;
        buttons[0].pszButtonText = MAKEINTRESOURCEW(0x393);
        buttons[1].nButtonID = -2;
        buttons[1].pszButtonText = MAKEINTRESOURCEW(0x392);
        buttons[2].nButtonID = -3;
        buttons[2].pszButtonText = MAKEINTRESOURCEW(0x395);
        buttons[3].nButtonID = 2;
        buttons[3].pszButtonText = MAKEINTRESOURCEW(0x394);
        config.cButtons = 4;
        config.pButtons = buttons;
        if (Engine_IsMediaCenter())
            result = DialogHelper::ShowDialog(&config, 0x93, results, 4, 0x45c, 0);
        else
            result = DialogHelper::ShowDialog(&config, 0x8e, results, 4, 0, 0);
    }
    else
    {
        unsigned int results[3];
        results[0] = 1;
        results[1] = 0x45b;
        results[2] = 2;
        TASKDIALOG_BUTTON buttons[3];
        buttons[0].nButtonID = 1;
        buttons[0].pszButtonText = MAKEINTRESOURCEW(0x390);
        buttons[1].nButtonID = -2;
        buttons[1].pszButtonText = MAKEINTRESOURCEW(0x38f);
        buttons[2].nButtonID = 2;
        buttons[2].pszButtonText = MAKEINTRESOURCEW(0x394);
        config.cButtons = 3;
        config.pButtons = buttons;
        if (Engine_IsMediaCenter())
            result = DialogHelper::ShowDialog(&config, 0x95, results, 3, 0x45c, 0);
        else
            result = DialogHelper::ShowDialog(&config, 0x94, results, 3, 0, 0);
    }

    switch (result)
    {
    case 1:
        GameSolitaire::G->ScoreGame();
        GameSolitaire::G->EndGame(false);
        GameSolitaire::G->RestartGame(true, false, true, false);
        break;
    case 0x459:
        GameSolitaire::G->ScoreGame();
        GameSolitaire::G->EndGame(false);
        GameSolitaire::G->RestartGame(false, false, true, false);
        break;
    case 0x45b:
        GameSolitaire::G->ScoreGame();
        GameSolitaire::G->EndGame(false);
        GameSolitaire::G->SetSolitaireState(static_cast<ESolitaireState>(0));
        break;
    }
}

// FUNCTION: MAHJONG 0x010229e9
bool __stdcall MahjongTaskDialogs::StartLoadSavedDialog(HWND hwnd)
{
    bool useAutoload = false;
    bool result = SharedDialogs::LoadGame::Show(hwnd, Engine_IsMediaCenter(), &useAutoload);
    if (useAutoload)
    {
        GameSolitaire::G->m_options.autoloadFromSave = true;
        GameSolitaire::G->SaveOptions();
    }
    if (result == true)
    {
        if (GameSolitaire::G->LoadGame())
        {
            GameSolitaire::G->SaveGame();
        }
        else
        {
            SharedDialogs::CorruptSaveDialog::Show();
            GameSolitaire::G->SetSolitaireState(static_cast<ESolitaireState>(0));
            result = false;
        }
    }
    return result;
}

// FUNCTION: MAHJONG 0x01022a5e
void __stdcall MahjongTaskDialogs::StartNoMoreMatchesDialog()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.hwndParent = 0;
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(0x3a0);
    config.pszMainInstruction = MAKEINTRESOURCEW(0x38d);
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(0x42c);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(0x42b);
    config.pButtons = buttons;
    config.cButtons = 2;
    config.nDefaultButton = 1;
    results[0] = 1;
    results[1] = 2;
    if (DialogHelper::ShowDialog(&config, Engine_IsMediaCenter() ? 0x90 : 0x8f, results, 2, 0x45c, 0) == 1)
    {
        GameSolitaire::G->ScoreGame();
        GameSolitaire::G->EndGame(true);
    }
}

// FUNCTION: MAHJONG 0x01022b07
bool __stdcall MahjongTaskDialogs::StartResetStatsDialog(HWND hwnd)
{
    if (SharedDialogs::ResetStatistics::Show(hwnd) == true)
    {
        for (unsigned int i = 0; i < 6; ++i)
            GameSolitaire::G->m_stats.ResetSolitaireGameStat(static_cast<ELayout>(i));
        return true;
    }
    return false;
}

// FUNCTION: MAHJONG 0x01022b3b
bool __stdcall MahjongTaskDialogs::StartExitGameDialog(HWND hwnd)
{
    if (GameSolitaire::G)
    {
        if (!GameSolitaire::G->CanUndo())
            return true;
        if (GameSolitaire::G)
        {
            if (GameSolitaire::G->m_options.autoSaveGameOnExit)
            {
                if (!g_bSaveOnExit)
                    return true;
                if (GameSolitaire::G->m_tileGrid->m_availableMatches.count > 0)
                    GameSolitaire::G->SaveGame();
                return true;
            }
            if (GameSolitaire::G->m_tileGrid->m_availableMatches.count < 1)
                return true;
        }
    }

    bool remember = false;
    int result = SharedDialogs::ExitGame::Show(hwnd, Engine_IsMediaCenter(), &remember);
    if (remember && result == 1)
    {
        GameSolitaire::G->m_options.autoSaveGameOnExit = true;
        GameSolitaire::G->SaveOptions();
    }
    switch (result)
    {
    case 1:
    {
        wchar_t fileName[260];
        unsigned long csidl = 0;
        if (!GetCommandLineFilename(fileName, 260))
        {
            wcscpy_s(fileName, 260, g_defaultSaveName.text);
            csidl = 0x28;
        }
        else if (!wcschr(fileName, L'\\') && !wcschr(fileName, L'/') && !wcschr(fileName, L':'))
        {
            csidl = 0x28;
        }
        if (GameSolitaire::G)
        {
            if (GameSolitaire::G->SaveFileExists(fileName, csidl))
            {
                if (SharedDialogs::OverwriteSavedGame::Show() != 7)
                    GameSolitaire::G->RemoveSaveFile();
                else
                    return false;
            }
            if (GameSolitaire::G && g_bSaveOnExit)
                GameSolitaire::G->SaveGame();
        }
        return true;
    }
    case 2:
        if (GameSolitaire::G)
        {
            if (GameSolitaire::G->m_resumedDefaultSave)
                GameSolitaire::G->RemoveSaveFile();
            GameSolitaire::G->ScoreGame();
            GameSolitaire::G->EndGame(false);
        }
        return true;
    case 3:
        return false;
    default:
        return false;
    }
}
