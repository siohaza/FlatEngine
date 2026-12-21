#include "victory.h"
#include "handlers.h"
#include "stringconstants.h"
#include "buildapurble.h"
#include "engine.h"
#include "audio.h"
#include "widgets.h"
#include "timer.h"
#include "xmlnode.h"
#include "xmlstash.h"
#include "../runtime/oberlib/logging.h"
#include "containers.h"
#include "../runtime/oberlib/dialog.h"
#include "concentration.h"
#include "conrounddata.h"
#include "comfycakes.h"
#include "tips.h"
#include "board.h"
#include <wchar.h>
#include <stdlib.h>
#include <time.h>
extern unsigned int m_uiCurrEntry;
extern bool g_bDebugEnabled;
int __stdcall ShowBAPStatsPage(HWND window);
void __stdcall AddStatisticsEntry(HWND list, UINT uID);
void __stdcall DialogBAPLose_OnInit(HWND hDlg);
void __stdcall DialogBAPWon_OnInit(int* rankOut);
void __stdcall DialogCCWon_OnInit(int* rankOut);
static HWND g_bapWonDialogHwnd;
static HWND g_ccWonDialogHwnd;
static HFONT g_bapWonFont;
static HFONT g_ccWonFont;
int __stdcall DialogCCLose_OnInit();
void __stdcall DialogStatistics_OnInit(HWND hDlg);
static void __stdcall DialogStatistics_OnCommand(int controlId, HWND window, HWND control, int notification);
void __stdcall Engine_MakeMCEOwnerDrawn(HMENU menu);
unsigned char __stdcall ResetAllStatistics(HWND entry);
int __stdcall ShowCCStatsPage(HWND window);
int __stdcall ShowConStatsPage(HWND window);

// GLOBAL: PURBLEPLACE 0x010b9c70
PurblePlaceManager* g_pPurblePlaceManager;

Str __stdcall RequestGetUsername(unsigned long size)
{
    wchar_t buffer[256];
    DWORD count = (size > 0 && size < 256) ? size : 256;
    if (!GetUserNameW(buffer, &count))
        buffer[0] = 0;
    return Str(buffer);
}

static HWND g_c397Dialog;

// FUNCTION: PURBLEPLACE 0x0103b48a
bool PurblePlaceManager::PurblePlaceManagerSettings::GetPlayAnimations() const
{
    return playAnimations && !g_pRenderManager->IsRGBRast();
}

// FUNCTION: PURBLEPLACE 0x0104b54a
bool __stdcall ShowBAPDifficultyDialog()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[3];
    unsigned int results[3];
    buttons[0].nButtonID = -1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(133);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(134);
    buttons[2].nButtonID = -3;
    buttons[2].pszButtonText = MAKEINTRESOURCEW(135);
    config.pButtons = buttons;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(130);
    config.pszMainInstruction = MAKEINTRESOURCEW(131);
    config.pszFooter = MAKEINTRESOURCEW(132);
    config.cButtons = 3;
    config.nDefaultButton = 1042;
    results[0] = 1042;
    results[1] = 1043;
    results[2] = 1044;
    int result = DialogHelper::ShowDialog(&config, Engine_IsMediaCenter() ? 228 : 110, results, 4, 0x4a1, 0) - 1042;
    if (result)
    {
        int choice = result - 1;
        if (choice)
        {
            if (choice == 1)
                g_pBuildAPurbleGame->SetDifficulty(2);
            else
                return false;
        }
        else
        {
            g_pBuildAPurbleGame->SetDifficulty(1);
        }
    }
    else
    {
        g_pBuildAPurbleGame->SetDifficulty(0);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104b634
void __stdcall DialogBAPLose_OnInit(HWND hDlg)
{
    typedef bool(__stdcall * SetStaticTextIFn)(HWND, unsigned int, const wchar_t*, int, bool);
    typedef bool(__stdcall * SetStaticTextDateFn)(HWND, unsigned int, const wchar_t*, __int64, bool);
    SetStaticTextIFn SetTextI = static_cast<SetStaticTextIFn>(DialogHelper::SetStaticTextI);
    SetStaticTextDateFn SetTextDate = static_cast<SetStaticTextDateFn>(DialogHelper::SetStaticTextDate);

    DialogHelper::CenterDialog(hDlg);
    unsigned int gameDifficulty = g_pBuildAPurbleGame->GetGameDifficulty();
    if (gameDifficulty > 2)
        gameDifficulty = 2;
    HWND dlgItem = GetDlgItem(hDlg, 1118);
    if (!SendMessageW(dlgItem, 0x467u, 0, 151))
        Log(0x40001u, L"DialogBAPLose::OnDialogInit() - Unable to open lose animation.");
    BAPGeneralData* general = g_pBuildAPurbleGame->difficultySettings;
    if (general)
    {
        bool mce = Engine_IsMediaCenter();
        if (SetTextI(hDlg, 0x434,
                     mce ? L"|47387|BAPLose_MCE|Games played: %1!d!// The total number of games played"
                         : L"|61176|BAPLose|Games played: %1!d!//The total number of games played",
                     static_cast<int>(general->gamesPlayed[gameDifficulty]), 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the num games played label");

        mce = Engine_IsMediaCenter();
        if (SetTextI(hDlg, 0x462,
                     mce ? L"|45262|BAPLose_MCE|Games won: %1!d!// The total number of games won"
                         : L"|45916|BAPLose|Games won: %1!d!//The total number of games won",
                     static_cast<int>(general->gamesWon[gameDifficulty]), 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the num games won label");

        int highScore = static_cast<int>(general->highScores[gameDifficulty * 5]);
        const wchar_t* highScoreFormat = Engine_IsMediaCenter()
                                             ? L"|59358|BAPLose_MCE|High score: %1!d!// The current high score"
                                             : L"|61632|BAPLose|High score: %1!d!//The current high score";
        if (SetTextI(hDlg, 0x435, highScoreFormat, highScore, 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the highest score label");

        int avgGuesses = static_cast<int>(general->guessAverage[gameDifficulty]);
        const wchar_t* avgFormat =
            Engine_IsMediaCenter()
                ? L"|61639|BAPLose_MCE|Average number of guesses: %1!d!// The average number of guesses in any given game"
                : L"|58387|BAPLose|Average number of guesses: %1!d!//The average number of guesses in any given game";
        if (SetTextI(hDlg, 0x436, avgFormat, avgGuesses, 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the average guesses label");

        unsigned int played = general->gamesPlayed[gameDifficulty];
        unsigned int percent = 0;
        if (played)
            percent = (100 * general->gamesWon[gameDifficulty]) / played;
        const wchar_t* percentFormat = Engine_IsMediaCenter()
                                           ? L"|49040|BAPLose_MCE|Win percentage: %1!d!%%// The percentage of games won"
                                           : L"|41060|BAPLose|Win percentage: %1!d!%%//The percentage of games won";
        if (SetTextI(hDlg, 0x438, percentFormat, static_cast<int>(percent), 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the percent won label");

        __int64 highScoreDate = static_cast<__int64>(general->scoreDates[gameDifficulty * 5]);
        const wchar_t* dateFormat = Engine_IsMediaCenter()
                                        ? L"|51392|BAPLose_MCE|Date: %1// The date the highest score was earned"
                                        : L"|63777|BAPLose|Date: %1//The date the highest score was earned";
        if (SetTextDate(hDlg, 0x437, dateFormat, highScoreDate, 1) != true)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
                L"Error updating the high score date label");

        if (!highScore)
        {
            ShowWindow(GetDlgItem(hDlg, 1077), 0);
            ShowWindow(GetDlgItem(hDlg, 1079), 0);
        }
    }
    else
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPLose::OnDialogInit",
            L"NULL statistics information structure in BuildAPurble");
    }
}

// FUNCTION: PURBLEPLACE 0x0104b8d7
INT_PTR CALLBACK DialogBAPLoseProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM param)
{
    const WORD id = LOWORD(wParam);
    (void)param;
    if (message == 272)
    {
        DialogBAPLose_OnInit(hWnd);
    }
    else
    {
        if (message != 273)
            return 0;
        switch (id)
        {
        case 2:
            DialogHelper::DismissDialog(hWnd, 0x423);
            break;
        case 1060:
            DialogHelper::DismissDialog(hWnd, 0x424);
            break;
        case 1063:
            DialogHelper::DismissDialog(hWnd, 0x427);
            break;
        }
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104ba5a
void __stdcall DialogBAPWon_OnInit(int* rankOut)
{
    typedef bool(__stdcall * SetStaticTextIFn)(HWND, unsigned int, const wchar_t*, int, bool);
    typedef bool(__stdcall * SetStaticTextDateFn)(HWND, unsigned int, const wchar_t*, __int64, bool);
    SetStaticTextIFn SetTextI = static_cast<SetStaticTextIFn>(DialogHelper::SetStaticTextI);
    SetStaticTextDateFn SetTextDate = static_cast<SetStaticTextDateFn>(DialogHelper::SetStaticTextDate);

    HWND hDlg = g_bapWonDialogHwnd;
    DialogHelper::CenterDialog(hDlg);
    unsigned int diff = g_pBuildAPurbleGame->GetGameDifficulty();
    if (diff > 2)
        diff = 2;

    HWND dlgItem = GetDlgItem(hDlg, 1132);
    HFONT h = reinterpret_cast<HFONT>(SendMessageW(dlgItem, 0x31u, 0, 0));
    LOGFONTW pv;
    memset(&pv, 0, sizeof(pv));
    if (GetObjectW(h, 92, &pv))
    {
        pv.lfWeight = 700;
        HDC hdc = GetDC(hDlg);
        if (Engine_IsMediaCenter())
            pv.lfHeight = -MulDiv(DialogHelper::GetMCEFontSize(true) + 4, GetDeviceCaps(hdc, LOGPIXELSY), 72);
        else
            pv.lfHeight = -MulDiv(10, GetDeviceCaps(hdc, LOGPIXELSY), 72);
        ReleaseDC(hDlg, hdc);
        g_bapWonFont = CreateFontIndirectW(&pv);
    }
    SendMessageW(GetDlgItem(hDlg, 1132), 0x30u, reinterpret_cast<WPARAM>(g_bapWonFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1133), 0x30u, reinterpret_cast<WPARAM>(g_bapWonFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1082), 0x30u, reinterpret_cast<WPARAM>(g_bapWonFont), 1);

    BAPRoundData* roundInfo = g_pBuildAPurbleGame->gameSettings;
    if (roundInfo)
    {
        SetDlgItemInt(hDlg, 1134, static_cast<int>(roundInfo->gamePoints), 0);
        if (DialogHelper::SetStaticText(hDlg, 0x435u,
                                        L"|41766|BAPWon|Bonus Calculation://Heading for the bonus calculation section"))
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                L"Error updating the bonus calculation label");
        SetDlgItemInt(hDlg, 1136, static_cast<int>(roundInfo->guesses), 0);
        SetDlgItemInt(hDlg, 1137, static_cast<int>(roundInfo->numHints), 0);
        SetDlgItemInt(hDlg, 1138, static_cast<int>(roundInfo->numHints + roundInfo->guesses), 0);
        SetDlgItemInt(hDlg, 1139, static_cast<int>(roundInfo->hintBonus), 0);
        if (SetTextI(hDlg, 0x43A, L"|62976|BAPWon|Final Score: %1!d!// The net score for this stage",
                     static_cast<int>(roundInfo->finalScore), 1) != 1)
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                L"Error updating the final score label");

        const unsigned int rankIds[5] = {191, 192, 193, 194, 195};
        const int beginner[5] = {0, 551, 951, 1341, 2000};
        const int intermediate[5] = {0, 751, 950, 1200, 1340};
        const int advanced[5] = {0, 400, 650, 950, 2000};
        const int* thresholds = beginner;
        switch (diff)
        {
        case 0:
            thresholds = beginner;
            break;
        case 1:
            thresholds = intermediate;
            break;
        case 2:
            thresholds = advanced;
            break;
        }
        *rankOut = 4;
        do
        {
            if (static_cast<int>(roundInfo->finalScore) >= thresholds[*rankOut])
                break;
            --*rankOut;
        } while (*rankOut >= 0);
        if (*rankOut < 0)
            *rankOut = 0;
        Str rankName(rankIds[*rankOut]);
        if (!DialogHelper::SetStaticText(hDlg, 0x46Du, rankName.text))
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                L"Error updating the final score label");

        BAPGeneralData* general = g_pBuildAPurbleGame->difficultySettings;
        if (general)
        {
            unsigned int statsDifficulty = diff;
            if (SetTextI(hDlg, 0x42F, L"|56220|BAPWon|Games played: %1!d!// The total number of games played",
                         static_cast<int>(general->gamesPlayed[statsDifficulty]), 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the num games played label");
            if (SetTextI(hDlg, 0x43C, L"|41532|BAPWon|Games won: %1!d!// The total number of games won",
                         static_cast<int>(general->gamesWon[statsDifficulty]), 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the num games won label");
            if (SetTextI(hDlg, 0x430, L"|47428|BAPWon|High score: %1!d!// The current high score",
                         static_cast<int>(general->highScores[statsDifficulty * 5]), 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the highest score label");
            int avgGuesses = static_cast<int>(general->guessAverage[statsDifficulty]);
            if (SetTextI(
                    hDlg, 0x431,
                    L"|47979|BAPWon|Average number of guesses: %1!d!// The average number of guesses in any given game",
                    avgGuesses, 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the average guesses label");
            unsigned int played = general->gamesPlayed[statsDifficulty];
            unsigned int percent = 0;
            if (played)
                percent = (100 * general->gamesWon[statsDifficulty]) / played;
            if (SetTextI(hDlg, 0x432, L"|54592|BAPWon|Win percentage: %1!d!%%// The pertange of games won",
                         static_cast<int>(percent), 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the percent won label");
            if (SetTextDate(hDlg, 0x433, L"|49392|BAPWon|Date: %1//The date the highest score was earned",
                            static_cast<__int64>(general->scoreDates[statsDifficulty * 5]), 1) != 1)
                Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                    L"Error updating the high score date label");
        }
        else
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
                L"NULL statistics information structure in BuildAPurble");
        }
    }
    else
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit",
            L"NULL round information structure in BuildAPurble");
    }
}

// FUNCTION: PURBLEPLACE 0x0104bf3b
INT_PTR CALLBACK DialogBAPWonProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM param)
{
    HWND control = reinterpret_cast<HWND>(param);
    static int rank = -1;
    if (message == WM_PAINT)
    {
        PaintVictoryRank(hDlg, PurbleShop, rank);
        return 0;
    }
    if (message == WM_INITDIALOG)
    {
        g_bapWonDialogHwnd = hDlg;
        DialogBAPWon_OnInit(&rank);
        return 1;
    }
    if (message != WM_COMMAND)
    {
        if (message == WM_CTLCOLORSTATIC && (GetDlgItem(hDlg, 1133) == control || GetDlgItem(hDlg, 1082) == control))
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, 0xD54600u);
            SetBkMode(hdc, 1);
            return reinterpret_cast<INT_PTR>(GetStockObject(NULL_BRUSH));
        }
        return 0;
    }
    switch (LOWORD(wParam))
    {
    case 2:
        DialogHelper::DismissDialog(hDlg, 0x43E);
        break;
    case 0x43F:
        DialogHelper::DismissDialog(hDlg, 0x43F);
        break;
    case 0x440:
        DialogHelper::DismissDialog(hDlg, 0x440);
        break;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104c2ad
bool __stdcall ShowCCDifficultyDialog()
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[3];
    unsigned int results[3];
    buttons[0].nButtonID = -1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(127);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(128);
    buttons[2].nButtonID = -3;
    buttons[2].pszButtonText = MAKEINTRESOURCEW(129);
    config.pButtons = buttons;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(124);
    config.pszMainInstruction = MAKEINTRESOURCEW(125);
    config.pszFooter = MAKEINTRESOURCEW(126);
    config.cButtons = 3;
    config.nDefaultButton = 1105;
    results[0] = 1105;
    results[1] = 1106;
    results[2] = 1107;
    int result = DialogHelper::ShowDialog(&config, Engine_IsMediaCenter() ? 232 : 116, results, 4, 0x4a1, 0) - 1105;
    if (result)
    {
        int choice = result - 1;
        if (choice)
        {
            if (choice == 1)
                g_pComfyCakesGame->SetDifficulty(2);
            else
                return false;
        }
        else
        {
            g_pComfyCakesGame->SetDifficulty(1);
        }
    }
    else
    {
        g_pComfyCakesGame->SetDifficulty(0);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104c397
int __stdcall DialogCCLose_OnInit()
{
    HWND hDlg = g_c397Dialog;
    typedef bool(__stdcall * SetStaticTextIFn)(HWND, unsigned int, const wchar_t*, int, bool);
    typedef bool(__stdcall * SetStaticTextDateFn)(HWND, unsigned int, const wchar_t*, __int64, bool);
    SetStaticTextIFn SetTextI = static_cast<SetStaticTextIFn>(DialogHelper::SetStaticTextI);
    SetStaticTextDateFn SetTextDate = static_cast<SetStaticTextDateFn>(DialogHelper::SetStaticTextDate);

    DialogHelper::CenterDialog(hDlg);
    unsigned int diff = static_cast<unsigned int>(g_pComfyCakesGame->GetDifficulty());
    if (diff > 2)
        diff = 2;
    HWND dlgItem = GetDlgItem(hDlg, 1121);
    if (!SendMessageW(dlgItem, 0x467u, 0, 151))
        Log(0x40001u, L"DialogCCLose::OnDialogInit() - Unable to open lose animation.");
    ComfyCakesGeneralData* stats = g_pComfyCakesGame->generalData;
    bool mce = Engine_IsMediaCenter();
    SetTextI(hDlg, 0x439,
             mce ? L"|51428|CCLOST_MCE|Games played: %1!d!// Shows the total number of games played."
                 : L"|41237|CCLOST|Games played: %1!d!// Shows the total number of games played.",
             static_cast<int>(stats->gamesPlayed[diff]), 1);
    mce = Engine_IsMediaCenter();
    SetTextI(hDlg, 0x469,
             mce ? L"|51244|CCLOST_MCE|Games won: %1!d!// Shows the number of games won."
                 : L"|43303|CCLOST|Games won: %1!d!// Shows the number of games won.",
             static_cast<int>(stats->gamesWon[diff]), 1);
    mce = Engine_IsMediaCenter();
    SetTextI(hDlg, 0x43A,
             mce ? L"|47149|CCLOST_MCE|High score: %1!d!// Shows the high score on the game lost dialog."
                 : L"|50838|CCLOST|High score: %1!d!// Shows the high score on the game lost dialog.",
             stats->highScores[diff * 5], 1);
    mce = Engine_IsMediaCenter();
    SetTextI(
        hDlg, 0x43B,
        mce ? L"|61299|CCLOST_MCE|Average number of incorrect cakes: %1!d!// Used to display the average number of incorrect cakes on the lose dialog."
            : L"|64701|CCLOST|Average number of incorrect cakes: %1!d!// Used to display the average number of incorrect cakes on the lose dialog.",
        static_cast<int>(stats->averageBadCakes[diff]), 1);
    mce = Engine_IsMediaCenter();
    SetTextI(hDlg, 0x43C,
             mce ? L"|60765|CCLOST_MCE|Win percentage: %1!d!%%// Shows the percentage lost on the game lost dialog."
                 : L"|58309|CCLOST|Win percentage: %1!d!%%// Shows the percentage lost on the game lost dialog.",
             static_cast<int>(stats->percentWon[diff]), 1);
    mce = Engine_IsMediaCenter();
    __int64 scoreDate = static_cast<__int64>(stats->scoreDates[diff * 5]);
    SetTextDate(hDlg, 0x43D,
                mce ? L"|51641|CCLOST_MCE|Date: %1// Shows the date of the high score on the game lost dialog."
                    : L"|44135|CCLOST|Date: %1// Shows the date of the high score on the game lost dialog.",
                scoreDate, 1);
    if (!stats->highScores[diff * 5])
    {
        ShowWindow(GetDlgItem(hDlg, 1082), 0);
        return ShowWindow(GetDlgItem(hDlg, 1085), 0);
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104c55a
INT_PTR CALLBACK DialogCCLoseProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM param)
{
    const WORD id = LOWORD(wParam);
    (void)param;
    if (message == 272)
    {
        g_c397Dialog = hWnd;
        DialogCCLose_OnInit();
    }
    else
    {
        if (message != 273)
            return 0;
        switch (id)
        {
        case 2:
            DialogHelper::DismissDialog(hWnd, 0x42D);
            break;
        case 1070:
            DialogHelper::DismissDialog(hWnd, 0x42E);
            break;
        case 1130:
            DialogHelper::DismissDialog(hWnd, 0x46A);
            break;
        }
    }
    return 1;
}
// FUNCTION: PURBLEPLACE 0x0104c62b
void __stdcall DialogCCWon_OnInit(int* rankOut)
{
    typedef bool(__stdcall * SetStaticTextIFn)(HWND, unsigned int, const wchar_t*, int, bool);
    typedef bool(__stdcall * SetStaticTextDateFn)(HWND, unsigned int, const wchar_t*, __int64, bool);
    SetStaticTextIFn SetTextI = static_cast<SetStaticTextIFn>(DialogHelper::SetStaticTextI);
    SetStaticTextDateFn SetTextDate = static_cast<SetStaticTextDateFn>(DialogHelper::SetStaticTextDate);

    HWND hDlg = g_ccWonDialogHwnd;
    DialogHelper::CenterDialog(hDlg);
    unsigned int diff = static_cast<unsigned int>(g_pComfyCakesGame->GetDifficulty());
    if (diff > 2)
        diff = 2;

    HWND dlgItem = GetDlgItem(hDlg, 1132);
    HFONT h = reinterpret_cast<HFONT>(SendMessageW(dlgItem, 0x31u, 0, 0));
    LOGFONTW pv;
    memset(&pv, 0, sizeof(pv));
    if (GetObjectW(h, 92, &pv))
    {
        pv.lfWeight = 700;
        HDC hdc = GetDC(hDlg);
        int height;
        if (Engine_IsMediaCenter())
        {
            int caps = GetDeviceCaps(hdc, 90);
            height = MulDiv(DialogHelper::GetMCEFontSize(true) + 4, caps, 72);
        }
        else
        {
            int caps = GetDeviceCaps(hdc, 90);
            height = MulDiv(10, caps, 72);
        }
        pv.lfHeight = -height;
        ReleaseDC(hDlg, hdc);
        g_ccWonFont = CreateFontIndirectW(&pv);
    }
    SendMessageW(GetDlgItem(hDlg, 1132), 0x30u, reinterpret_cast<WPARAM>(g_ccWonFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1133), 0x30u, reinterpret_cast<WPARAM>(g_ccWonFont), 1);
    SendMessageW(GetDlgItem(hDlg, 1098), 0x30u, reinterpret_cast<WPARAM>(g_ccWonFont), 1);

    ComfyCakesRoundData* roundInfo = g_pComfyCakesGame->stats;
    SetDlgItemInt(hDlg, 1140, roundInfo->correctCakes, 0);
    SetDlgItemInt(hDlg, 1141, roundInfo->correctPoints, 0);
    SetDlgItemInt(hDlg, 1142, roundInfo->incorrectCakes, 0);
    SetDlgItemInt(hDlg, 1143, roundInfo->missedPoints, 1);
    SetDlgItemInt(hDlg, 1144, roundInfo->moveBonus, 1);
    SetTextI(hDlg, 0x44A, L"|65487|CCWon|Final Score: %1!d!// Shows the final score on the game won dialog.",
             roundInfo->score, 1);

    static const unsigned int rankIds[5] = {170, 187, 188, 189, 190};
    static const int thresholds0[5] = {0, 130, 400, 1250, 1600};
    static const int thresholds1[5] = {0, 150, 500, 1500, 2000};
    static const int thresholds2[5] = {0, 200, 400, 2000, 3000};
    const int* thresholds = thresholds0;
    if (diff == 1)
        thresholds = thresholds1;
    else if (diff == 2)
        thresholds = thresholds2;
    *rankOut = 4;
    while (*rankOut >= 0 && roundInfo->score < thresholds[*rankOut])
        --*rankOut;
    if (*rankOut < 0)
        *rankOut = 0;
    Str rankName(rankIds[*rankOut]);
    if (!DialogHelper::SetStaticText(hDlg, 0x46Du, rankName.text))
        Log(0x40001u, ConUI::loaderErrorFormat, L"DialogBAPWon::OnDialogInit", L"Error updating the final score label");

    ComfyCakesGeneralData* stats = g_pComfyCakesGame->generalData;
    SetTextI(hDlg, 0x440, L"|47541|CCWon|Games played: %1!d!// Shows the total number of games played.",
             static_cast<int>(stats->gamesPlayed[diff]), 1);
    SetTextI(hDlg, 0x466, L"|53496|CCWon|Games won: %1!d!// Shows the total number of games won.",
             static_cast<int>(stats->gamesWon[diff]), 1);
    SetTextI(hDlg, 0x441, L"|47927|CCWon|High score: %1!d!// Shows the high score on the game won dialog.",
             stats->highScores[diff * 5], 1);
    SetTextI(
        hDlg, 0x442,
        L"|61888|CCStats|Average Number of Incorrect Cakes: %1!d!// Used to display the average number of incorrect cakes on the won dialog.",
        static_cast<int>(stats->averageBadCakes[diff]), 1);
    SetTextI(hDlg, 0x443, L"|55808|CCWon|Win percentage: %1!d!%%// Shows the percentage won on the game won dialog.",
             static_cast<int>(stats->percentWon[diff]), 1);
    SetTextDate(hDlg, 0x444, L"|54245|CCWon|Date: %1// Shows the date of the high score on the game won dialog.",
                static_cast<__int64>(stats->scoreDates[diff * 5]), 1);
}

// FUNCTION: PURBLEPLACE 0x0104ca08
INT_PTR CALLBACK DialogCCWonProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM param)
{
    HWND control = reinterpret_cast<HWND>(param);
    static int rank = -1;
    if (message == WM_PAINT)
    {
        PaintVictoryRank(hDlg, ComfyCakes, rank);
        return 0;
    }
    if (message == WM_INITDIALOG)
    {
        g_ccWonDialogHwnd = hDlg;
        DialogCCWon_OnInit(&rank);
        return 1;
    }
    if (message != WM_COMMAND)
    {
        if (message == WM_CTLCOLORSTATIC && (GetDlgItem(hDlg, 1133) == control || GetDlgItem(hDlg, 1098) == control))
        {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, 0xD54600u);
            SetBkMode(hdc, 1);
            return reinterpret_cast<INT_PTR>(GetStockObject(NULL_BRUSH));
        }
        return 0;
    }
    switch (LOWORD(wParam))
    {
    case 2:
        DialogHelper::DismissDialog(hDlg, 0x44B);
        break;
    case 0x44C:
        DialogHelper::DismissDialog(hDlg, 0x44C);
        break;
    case 0x467:
        DialogHelper::DismissDialog(hDlg, 0x467);
        break;
    }
    return 1;
}
// FUNCTION: PURBLEPLACE 0x0104cdc2
void PurblePlaceManager::PurblePlaceManagerSettings::SetPlaySound(bool value)
{
    soundEnabled = g_pAudio->GetDS() ? value : false;
    if (!soundEnabled)
        g_pAudio->SetMasterVolume(0);
}
// FUNCTION: PURBLEPLACE 0x0104cdf5
void PurblePlaceManager::PurblePlaceManagerSettings::SetUserOptionPlaySound(bool value)
{
    playSound = value;
    SetPlaySound(value);
}

// FUNCTION: PURBLEPLACE 0x0104ce0a
int __stdcall BAPOptionsDialog::OnNewBAPDifficulty(int difficulty)
{
    int result = 0;
    g_pBuildAPurbleGame->SetDifficulty(difficulty);
    if (g_pPurblePlaceManager->state == 1)
    {
        if (g_pBuildAPurbleGame->GetHasGameStarted() != true || g_pBuildAPurbleGame->GetHasGameEnded())
        {
            g_pBuildAPurbleGame->OnUserEndedGame();
            g_pBuildAPurbleGame->NewGame(false);
            g_pBuildAPurbleGame->SetState(0);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104ce79
int __stdcall BAPOptionsDialog::GetBAPDifficulty()
{
    if (SendMessageW(g_bapOptionsWnd, BM_GETCHECK, 0, 0))
        return 0;
    if (SendMessageW(g_bapIntermediateRadio, BM_GETCHECK, 0, 0))
        return 1;
    return SendMessageW(g_bapExpertRadio, BM_GETCHECK, 0, 0) != 0 ? 2 : 0;
}

// FUNCTION: PURBLEPLACE 0x0104cec8
void __stdcall BAPOptionsDialog::SetBAPDifficulty(int difficulty)
{
    SendMessageW(g_bapOptionsWnd, BM_SETCHECK, 0, 0);
    SendMessageW(g_bapIntermediateRadio, BM_SETCHECK, 0, 0);
    SendMessageW(g_bapExpertRadio, BM_SETCHECK, 0, 0);
    switch (difficulty)
    {
    case 0:
        SendMessageW(g_bapOptionsWnd, BM_SETCHECK, 1, 0);
        break;
    case 1:
        SendMessageW(g_bapIntermediateRadio, BM_SETCHECK, 1, 0);
        break;
    case 2:
        SendMessageW(g_bapExpertRadio, BM_SETCHECK, 1, 0);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x0104cf36
void __stdcall BAPOptionsDialog::OnDialogInit(HWND window)
{
    DialogHelper::CenterDialog(window);
    g_bapDialog = window;
    g_bapTipsCheck = GetDlgItem(window, 1015);
    g_bapSoundCheck = GetDlgItem(window, 1016);
    g_bapAutoLoadCheck = GetDlgItem(window, 1020);
    g_bapOptionsWnd = GetDlgItem(window, 1001);
    g_bapIntermediateRadio = GetDlgItem(window, 1002);
    g_bapExpertRadio = GetDlgItem(window, 1003);
    SetBAPDifficulty(g_bapDifficulty);
    SendMessageW(g_bapTipsCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->showTips, 0);
    if (!g_pAudio->GetDS())
        EnableWindow(g_bapSoundCheck, 0);
    SendMessageW(g_bapSoundCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->playSound, 0);
    SendMessageW(g_bapAutoLoadCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->autoLoad, 0);
}

// GLOBAL: PURBLEPLACE 0x010b9830
HWND g_ccDialog;
// GLOBAL: PURBLEPLACE 0x010b9838
HWND g_ccTipsCheck;
// GLOBAL: PURBLEPLACE 0x010b983c
HWND g_ccSoundCheck;
// GLOBAL: PURBLEPLACE 0x010b9840
HWND g_ccAutoLoadCheck;
// GLOBAL: PURBLEPLACE 0x010b9850
int g_ccDifficulty;
// GLOBAL: PURBLEPLACE 0x010b9854
bool g_ccSingleCake;

// FUNCTION: PURBLEPLACE 0x0104d020
int __stdcall BAPOptionsDialog::OnOkButton()
{
    int result = 0;
    g_pPurblePlaceManager->settings->showTips = SendMessageW(g_bapTipsCheck, BM_GETCHECK, 0, 0) != 0;
    if (!g_pPurblePlaceManager->settings->showTips)
        g_pBuildAPurbleGame->tipManager->HideTip();
    g_pPurblePlaceManager->settings->SetUserOptionPlaySound(SendMessageW(g_bapSoundCheck, BM_GETCHECK, 0, 0) != 0);
    if (g_pPurblePlaceManager->settings->soundEnabled == true)
        g_pAudio->SetMasterVolume(100);
    else
        g_pAudio->SetMasterVolume(0);
    TipManager* tips = g_pBuildAPurbleGame->tipManager->tipManager;
    tips->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    g_pPurblePlaceManager->settings->autoLoad = SendMessageW(g_bapAutoLoadCheck, BM_GETCHECK, 0, 0) != 0;
    int difficulty = BAPOptionsDialog::GetBAPDifficulty();
    if (difficulty != g_bapDifficulty)
        result = BAPOptionsDialog::OnNewBAPDifficulty(difficulty);
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104d108
void __stdcall BAPOptionsDialog::OnCommand(HWND window, int id, HWND control, unsigned int notification)
{
    (void)control;
    (void)notification;
    switch (id)
    {
    case IDOK:
        DialogHelper::DismissDialog(window, OnOkButton());
        break;
    case IDCANCEL:
        DialogHelper::DismissDialog(window, 0);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x0104d12b
INT_PTR CALLBACK BAPOptionsDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM param)
{
    HWND lParam = reinterpret_cast<HWND>(param);
    switch (message)
    {
    case WM_INITDIALOG:
        BAPOptionsDialog::OnDialogInit(window);
        break;
    case WM_COMMAND:
        BAPOptionsDialog::OnCommand(window, static_cast<int>(static_cast<unsigned short>(wParam)), lParam,
                                    HIWORD(wParam));
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104d169
void __stdcall BAPOptionsDialog::Show()
{
    GameAudio::StopAllSounds();
    int difficulty = g_pBuildAPurbleGame->GetDifficulty();
    g_bapDifficulty = difficulty;
    int dialogId = Engine_IsMediaCenter() ? 0xE2 : 0xA8;
    if (DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(dialogId), g_hWnd, BAPOptionsDialogProc, 1001, true, 0x4A0, 0))
    {
        if (CONOptionsDialog::ShowOverwriteDialog(g_hWnd) == 0x455)
        {
            g_pBuildAPurbleGame->OnUserEndedGame();
            g_pBuildAPurbleGame->NewGame(false);
            g_pBuildAPurbleGame->SetState(0);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0104d1ed
int __stdcall CCOptionsDialog::OnNewCCDifficulty(int difficulty, bool singleCake)
{
    int result = 0;
    g_pComfyCakesGame->SetDifficulty(difficulty);
    g_pComfyCakesGame->SetSingleCake(singleCake);
    if (g_pPurblePlaceManager->state == 2)
    {
        if (g_pComfyCakesGame->GetHasGameStarted() == true)
        {
            result = 1;
        }
        else
        {
            g_pComfyCakesGame->OnUserEndedGame();
            g_pComfyCakesGame->SetState(1);
        }
    }
    return result;
}
// FUNCTION: PURBLEPLACE 0x0104d250
int __stdcall CCOptionsDialog::GetCCDifficulty()
{
    if (SendMessageW(g_ccBeginnerRadio, BM_GETCHECK, 0, 0))
        return 0;
    if (SendMessageW(g_ccIntermediateRadio, BM_GETCHECK, 0, 0))
        return 1;
    return SendMessageW(g_ccExpertRadio, BM_GETCHECK, 0, 0) != 0 ? 2 : 0;
}

// FUNCTION: PURBLEPLACE 0x0104d29f
void __stdcall CCOptionsDialog::SetCCDifficulty(int difficulty)
{
    SendMessageW(g_ccBeginnerRadio, BM_SETCHECK, 0, 0);
    SendMessageW(g_ccIntermediateRadio, BM_SETCHECK, 0, 0);
    SendMessageW(g_ccExpertRadio, BM_SETCHECK, 0, 0);
    if (difficulty == 0)
        EnableWindow(g_ccSingleCakeCheck, 0);
    else
        EnableWindow(g_ccSingleCakeCheck, 1);
    switch (difficulty)
    {
    case 0:
        SendMessageW(g_ccBeginnerRadio, BM_SETCHECK, 1, 0);
        break;
    case 1:
        SendMessageW(g_ccIntermediateRadio, BM_SETCHECK, 1, 0);
        break;
    case 2:
        SendMessageW(g_ccExpertRadio, BM_SETCHECK, 1, 0);
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x0104d323
bool __stdcall CCOptionsDialog::GetCCSingleCake()
{
    return SendMessageW(g_ccSingleCakeCheck, BM_GETCHECK, 0, 0) != 0;
}

// FUNCTION: PURBLEPLACE 0x0104d33f
void __stdcall CCOptionsDialog::OnDialogInit(HWND window)
{
    DialogHelper::CenterDialog(window);
    g_ccDialog = window;
    g_ccSingleCakeCheck = GetDlgItem(window, 1010);
    g_ccTipsCheck = GetDlgItem(window, 1015);
    g_ccSoundCheck = GetDlgItem(window, 1016);
    g_ccAutoLoadCheck = GetDlgItem(window, 1020);
    g_ccBeginnerRadio = GetDlgItem(window, 1006);
    g_ccIntermediateRadio = GetDlgItem(window, 1007);
    g_ccExpertRadio = GetDlgItem(window, 1008);
    SetCCDifficulty(g_ccDifficulty);
    SendMessageW(g_ccSingleCakeCheck, BM_SETCHECK, g_ccSingleCake, 0);
    SendMessageW(g_ccTipsCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->showTips, 0);
    if (!g_pAudio->GetDS())
        EnableWindow(g_ccSoundCheck, 0);
    SendMessageW(g_ccSoundCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->playSound, 0);
    SendMessageW(g_ccAutoLoadCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->autoLoad, 0);
}
// FUNCTION: PURBLEPLACE 0x0104d449
int __stdcall CCOptionsDialog::OnOkButton()
{
    int result = 0;
    g_pPurblePlaceManager->settings->showTips = SendMessageW(g_ccTipsCheck, BM_GETCHECK, 0, 0) != 0;
    if (!g_pPurblePlaceManager->settings->showTips)
        g_pComfyCakesGame->tipManager->HideTip();
    g_pPurblePlaceManager->settings->SetUserOptionPlaySound(SendMessageW(g_ccSoundCheck, BM_GETCHECK, 0, 0) != 0);
    if (g_pPurblePlaceManager->settings->soundEnabled == true)
        g_pAudio->SetMasterVolume(100);
    else
        g_pAudio->SetMasterVolume(0);
    g_pPurblePlaceManager->settings->autoLoad = SendMessageW(g_ccAutoLoadCheck, BM_GETCHECK, 0, 0) != 0;
    int difficulty = CCOptionsDialog::GetCCDifficulty();
    bool singleCake = CCOptionsDialog::GetCCSingleCake();
    if (difficulty != g_ccDifficulty || singleCake != g_ccSingleCake)
        result = CCOptionsDialog::OnNewCCDifficulty(difficulty, singleCake);
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104d527
void __stdcall CCOptionsDialog::OnCommand(HWND window, int id, HWND control, unsigned int notification)
{
    switch (id)
    {
    case IDOK:
        DialogHelper::DismissDialog(window, OnOkButton());
        break;
    case IDCANCEL:
        DialogHelper::DismissDialog(window, id - IDCANCEL);
        break;
    case 1006:
    case 1007:
    case 1008:
    {
        bool mediaCenter = Engine_IsMediaCenter();
        if ((mediaCenter && (notification == BN_HILITE || notification == BN_CLICKED)) ||
            (!mediaCenter && notification == BN_SETFOCUS))
        {
            if (!mediaCenter || SendMessageW(control, BM_GETCHECK, 0, 0))
                EnableWindow(g_ccSingleCakeCheck, id != 1006);
        }
        break;
    }
    }
}

// FUNCTION: PURBLEPLACE 0x0104d5b1
INT_PTR CALLBACK CCOptionsDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM param)
{
    HWND lParam = reinterpret_cast<HWND>(param);
    switch (message)
    {
    case WM_INITDIALOG:
        CCOptionsDialog::OnDialogInit(window);
        break;
    case WM_COMMAND:
        CCOptionsDialog::OnCommand(window, static_cast<int>(static_cast<unsigned short>(wParam)), lParam,
                                   HIWORD(wParam));
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104d5ef
void __stdcall CCOptionsDialog::Show()
{
    GameAudio::StopAllSounds();
    int difficulty = g_pComfyCakesGame->GetDifficulty();
    g_ccDifficulty = difficulty;
    bool singleCake = g_pComfyCakesGame->GetSingleCake();
    g_ccSingleCake = singleCake;
    int dialogId = Engine_IsMediaCenter() ? 0xE6 : 0xA9;
    if (DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(dialogId), g_hWnd, CCOptionsDialogProc, 1006, true, 0x4A1, 0))
    {
        if (CONOptionsDialog::ShowOverwriteDialog(g_hWnd) == 0x455)
        {
            g_pComfyCakesGame->OnUserEndedGame();
            g_pComfyCakesGame->SetState(1);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0104d676
int __stdcall ShowBAPStatsPage(HWND hDlg)
{
    unsigned int difficulty = m_uiCurrEntry % 3;
    BAPGeneralData* stats = g_pBuildAPurbleGame->difficultySettings;
    bool hasPlayed = stats->gamesPlayed[difficulty] != 0;
    HWND hWnd = GetDlgItem(hDlg, 1025);
    if (!hasPlayed && GetFocus() == hWnd)
    {
        HWND dlgItem = GetDlgItem(hDlg, 1114);
        PostMessageW(hDlg, 0x28u, reinterpret_cast<WPARAM>(dlgItem), 1);
    }
    EnableWindow(hWnd, hasPlayed);
    int nIDDlgItem[5] = {1027, 1028, 1029, 1030, 1031};
    int bapDateItemIds[5] = {1032, 1033, 1034, 1035, 1036};
    for (unsigned int i = 0; i < 5; ++i)
    {
        unsigned int index = difficulty * 5 + i;
        if (stats->highScores[index])
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 5);
            ShowWindow(GetDlgItem(hDlg, bapDateItemIds[i]), 5);
            DialogHelper::SetStaticTextI(hDlg, nIDDlgItem[i], 0, stats->highScores[index], 0);
            DialogHelper::SetStaticTextDate(hDlg, bapDateItemIds[i], 0, static_cast<__int64>(stats->scoreDates[index]),
                                            0);
        }
        else
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 0);
            ShowWindow(GetDlgItem(hDlg, bapDateItemIds[i]), 0);
        }
    }
    DialogHelper::SetStaticTextI(
        hDlg, 0x40D, L"|53625|BAPStats|Games played: %1!d!// Shows the number of games played on the stats dialog.",
        static_cast<int>(stats->gamesPlayed[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40E, L"|48069|BAPStats|Games won: %1!d!// Used to display the number of games won on the stats dialog.",
        static_cast<int>(stats->gamesWon[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40F,
        L"|46633|BAPStats|Average number of guesses: %1!d!// Used to display the average number of guesses on the stats dialog.",
        static_cast<int>(stats->guessAverage[difficulty]), 1);
    unsigned int percent = 0;
    if (stats->gamesPlayed[difficulty])
        percent = (100 * stats->gamesWon[difficulty]) / stats->gamesPlayed[difficulty];
    return DialogHelper::SetStaticTextI(
        hDlg, 0x410, L"|42330|BAPStats|Win percentage: %1!d!%%//The percentage of games won on the stats dialog",
        static_cast<int>(percent), 1);
}
// FUNCTION: PURBLEPLACE 0x0104d89f
int __stdcall ShowCCStatsPage(HWND hDlg)
{
    unsigned int difficulty = m_uiCurrEntry % 3;
    ComfyCakesGeneralData* stats = g_pComfyCakesGame->generalData;
    EnableWindow(GetDlgItem(hDlg, 1025), stats->gamesPlayed[difficulty] != 0);
    int nIDDlgItem[5] = {1027, 1028, 1029, 1030, 1031};
    unsigned int ccDateItemIds[5] = {1032, 1033, 1034, 1035, 1036};
    for (unsigned int i = 0; i < 5; ++i)
    {
        unsigned int index = difficulty * 5 + i;
        if (stats->highScores[index])
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 5);
            ShowWindow(GetDlgItem(hDlg, ccDateItemIds[i]), 5);
            DialogHelper::SetStaticTextI(hDlg, nIDDlgItem[i], 0, stats->highScores[index], 0);
            DialogHelper::SetStaticTextDate(hDlg, ccDateItemIds[i], 0, static_cast<__int64>(stats->scoreDates[index]),
                                            0);
        }
        else
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 0);
            ShowWindow(GetDlgItem(hDlg, ccDateItemIds[i]), 0);
        }
    }
    DialogHelper::SetStaticTextI(
        hDlg, 0x40D, L"|61322|CCStats|Games played: %1!d!// Shows the number of games played on the stats dialog.",
        static_cast<int>(stats->gamesPlayed[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40E, L"|57618|CCStats|Games won: %1!d!// Used to display the number of games won on the stats dialog.",
        static_cast<int>(stats->gamesWon[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40F,
        L"|50040|CCStats|Average number of incorrect cakes: %1!d!// Used to display the average number of incorrect cakes on the stats dialog.",
        static_cast<int>(stats->averageBadCakes[difficulty]), 1);
    return DialogHelper::SetStaticTextI(
        hDlg, 0x410, L"|61137|CCStats|Win percentage: %1!d!%%// Shows the percentage won on the stats dialog.",
        static_cast<int>(stats->percentWon[difficulty]), 1);
}
// FUNCTION: PURBLEPLACE 0x0104da83
int __stdcall ShowConStatsPage(HWND hDlg)
{
    unsigned int difficulty = m_uiCurrEntry % 3;
    ConGeneralData* stats = g_pConcentrationGame->general;
    EnableWindow(GetDlgItem(hDlg, 1025), stats->gamesPlayed[difficulty] != 0);
    int nIDDlgItem[5] = {1027, 1028, 1029, 1030, 1031};
    unsigned int conDateItemIds[5] = {1032, 1033, 1034, 1035, 1036};
    for (unsigned int i = 0; i < 5; ++i)
    {
        if (stats->highScores[difficulty][i])
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 5);
            ShowWindow(GetDlgItem(hDlg, conDateItemIds[i]), 5);
            DialogHelper::SetStaticTextI(hDlg, nIDDlgItem[i], 0, stats->highScores[difficulty][i], 0);
            DialogHelper::SetStaticTextDate(hDlg, conDateItemIds[i], 0, stats->scoreDates[difficulty][i], 0);
        }
        else
        {
            ShowWindow(GetDlgItem(hDlg, nIDDlgItem[i]), 0);
            ShowWindow(GetDlgItem(hDlg, conDateItemIds[i]), 0);
        }
    }
    DialogHelper::SetStaticTextI(
        hDlg, 0x40D, L"|56401|CONStats|Games played: %1!d!// Shows the number of games played on the stats dialog.",
        static_cast<int>(stats->gamesPlayed[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40E, L"|63395|CONStats|Games won: %1!d!// Used to display the number of games won on the stats dialog.",
        static_cast<int>(stats->gamesWon[difficulty]), 1);
    DialogHelper::SetStaticTextI(
        hDlg, 0x40F,
        L"|58091|CONStats|Average tiles turned per game: %1!d!// Used to display the average number of tile turns on the stats dialog.",
        static_cast<int>(stats->turnAverage[difficulty]), 1);
    return DialogHelper::SetStaticTextI(
        hDlg, 0x410, L"|63710|CONStats|Win percentage: %1!d!%%// Shows the percentage won on the stats dialog.",
        static_cast<int>(stats->percentWon[difficulty]), 1);
}

void __stdcall DialogStatistics_OnInit(HWND hDlg);

// FUNCTION: PURBLEPLACE 0x0104dc5b
void __stdcall AddStatisticsEntry(HWND list, UINT uID)
{
    wchar_t buffer[128] = L"<Empty>";
    if (LoadStringW(g_hInstance, uID, buffer, 128))
    {
        if (SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(buffer)) < 0)
            Log(0x10001u, L"DialogStatistics::CreateListEntry() - Failed to create list entry for string id(%d)", uID);
    }
    else
    {
        Log(0x10001u, L"DialogStatistics::CreateListEntry() - Error loading string id(%d) from the string table", uID);
    }
}

// GLOBAL: PURBLEPLACE 0x010bb604
IEngineInterface* g_pInterface;

// GLOBAL: PURBLEPLACE 0x010ba86c
HMENU g_hContextMenu;

// GLOBAL: PURBLEPLACE 0x0101bd04
extern const wchar_t defaultResources[] = L"files.dll";

// GLOBAL: PURBLEPLACE 0x01030ab8
extern const GUID noGameId = {0};

// GLOBAL: PURBLEPLACE 0x01009e00
extern const wchar_t emptyPath[] = L"";

// GLOBAL: PURBLEPLACE 0x0101bd18
wchar_t defaultFont[] = L"Arial";

// FUNCTION: PURBLEPLACE 0x0104dcfe
static int __stdcall ShowStatisticsPage(int entry, HWND window)
{
    m_uiCurrEntry = entry;
    if (entry >= 0)
    {
        if (entry <= 2)
            return ShowBAPStatsPage(window);
        if (entry <= 5)
            return ShowCCStatsPage(window);
        if (entry <= 8)
            return ShowConStatsPage(window);
    }
    return entry;
}
// FUNCTION: PURBLEPLACE 0x0104dd31
void __stdcall DialogStatistics_OnInit(HWND hDlg)
{
    DialogHelper::CenterDialog(hDlg);
    Str username = RequestGetUsername(128);
    Str emptyName(emptyPath);
    bool hasUsername = !username.Equals(emptyName);
    wchar_t* title;
    if (hasUsername)
        title = LocalizeMessage(
            L"|54708|UI_STATS|Purble Place Statistics - %1//statistics dialog title (with username)", username.text);
    else
        title = LocalizeMessage(L"|51847|UI_STATS|Purble Place Statistics//statistics dialog title (no username)");
    SetWindowTextW(hDlg, title);
    LocalFree(title);

    HWND list = GetDlgItem(hDlg, 1114);
    AddStatisticsEntry(list, 148);
    AddStatisticsEntry(list, 149);
    AddStatisticsEntry(list, 150);
    AddStatisticsEntry(list, 151);
    AddStatisticsEntry(list, 152);
    AddStatisticsEntry(list, 153);
    AddStatisticsEntry(list, 220);
    AddStatisticsEntry(list, 218);
    AddStatisticsEntry(list, 221);

    int currentState = g_pPurblePlaceManager->state;
    int previousState = g_pPurblePlaceManager->previousState;
    if (currentState == 1 || (previousState == 1 && !currentState))
    {
        int difficulty = g_pBuildAPurbleGame->GetDifficulty();
        switch (difficulty)
        {
        case 0:
            m_uiCurrEntry = 0;
            break;
        case 1:
            m_uiCurrEntry = 1;
            break;
        case 2:
            m_uiCurrEntry = 2;
            break;
        }
    }
    else if (currentState != 2 && (previousState != 2 || currentState))
    {
        if (currentState == 3 || (previousState == 3 && !currentState))
        {
            int difficulty = g_pConcentrationGame->GetDifficulty();
            if (difficulty == 0)
                m_uiCurrEntry = 6;
            else if (difficulty == 1)
                m_uiCurrEntry = 7;
            else if (difficulty == 2)
                m_uiCurrEntry = 8;
        }
        else
        {
            m_uiCurrEntry = 0;
        }
    }
    else
    {
        int difficulty = g_pComfyCakesGame->GetDifficulty();
        if (difficulty == 0)
            m_uiCurrEntry = 3;
        else if (difficulty == 1)
            m_uiCurrEntry = 4;
        else if (difficulty == 2)
            m_uiCurrEntry = 5;
    }
    SendMessageW(list, 0x186u, m_uiCurrEntry, 0);
    PostMessageW(hDlg, 0x28u, reinterpret_cast<WPARAM>(list), 1);
    ShowStatisticsPage(static_cast<int>(m_uiCurrEntry), hDlg);
}

// FUNCTION: PURBLEPLACE 0x0104df47
unsigned char __stdcall ResetAllStatistics(HWND entry)
{
    unsigned char result = static_cast<unsigned char>(SharedDialogs::ResetStatistics::Show(entry));
    if (result == 1)
    {
        g_pBuildAPurbleGame->ResetStatistics();
        g_pComfyCakesGame->ResetStatistics();
        g_pConcentrationGame->ResetStatistics();
        ShowStatisticsPage(static_cast<int>(m_uiCurrEntry), entry);
        return static_cast<unsigned char>(reinterpret_cast<uintptr_t>(SetFocus(entry)));
    }
    return result;
}
// FUNCTION: PURBLEPLACE 0x0104df91
static void __stdcall DialogStatistics_OnCommand(int controlId, HWND window, HWND control, int notification)
{
    if (controlId == 2)
    {
        DialogHelper::DismissDialog(window, 0);
    }
    else if (controlId == 1025)
    {
        ResetAllStatistics(window);
    }
    else if (controlId == 1114 && notification == LBN_SELCHANGE)
    {
        int result = static_cast<int>(SendMessageW(control, LB_GETCURSEL, 0, 0));
        ShowStatisticsPage(result, window);
    }
}
// FUNCTION: PURBLEPLACE 0x0104dfde
INT_PTR CALLBACK StatisticsDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        DialogStatistics_OnInit(window);
        break;
    case WM_COMMAND:
        DialogStatistics_OnCommand(LOWORD(wParam), window, reinterpret_cast<HWND>(lParam), HIWORD(wParam));
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0104e01d
void __stdcall ShowStatisticsDialog()
{
    GameAudio::StopAllSounds();
    if (g_pPurblePlaceManager->state == 3)
        g_pConcentrationGame->board->ForceSneakHide();
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(0x6b), g_hWnd, StatisticsDialogProc, 2, false, 0, 0);
}

// FUNCTION: PURBLEPLACE 0x0104e054
const wchar_t* IEngineInterface::GetResourceDllFileName() const
{
    return defaultResources;
}

// FUNCTION: PURBLEPLACE 0x0104e05a
const wchar_t* IEngineInterface::GetContextMenu()
{
    return 0;
}

// FUNCTION: PURBLEPLACE 0x0104e05d
const GUID IEngineInterface::GetRichGameMediaGameID() const
{
    return noGameId;
}

// FUNCTION: PURBLEPLACE 0x0104e078
void IEngineInterface::GetInitialLayout(unsigned int* width, unsigned int* height)
{
    *width = 800;
    *height = 496;
}

// FUNCTION: PURBLEPLACE 0x0104e093
const wchar_t* IEngineInterface::GetGdfPath()
{
    return emptyPath;
}

// FUNCTION: PURBLEPLACE 0x0104e099
wchar_t* IEngineInterface::GetSplashTextFont()
{
    return defaultFont;
}

// FUNCTION: PURBLEPLACE 0x0104e09f
int IEngineInterface::GetSplashTextFontSize()
{
    return 60;
}

struct _SQM_STREAM_ENTRY
{
    DWORD type;
    const wchar_t* text;
};

extern "C" void WINAPI WinSqmAddToStream(HANDLE, DWORD, DWORD, _SQM_STREAM_ENTRY*);

// GLOBAL: PURBLEPLACE 0x0101bc14
extern const wchar_t nullEntry[] = L"(null)";

// FUNCTION: PURBLEPLACE 0x0104e159
bool __stdcall ChooseDifficulty(int game)
{
    if (game == 40011)
    {
        if (g_pBuildAPurbleGame->curtainActive)
            return ShowBAPDifficultyDialog();
        return true;
    }
    if (game != 40002)
        return true;
    if (g_pComfyCakesGame->generalDataLoaded != true)
        return ShowCCDifficultyDialog();
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104e19f
void __stdcall WinSqmCreateStringStreamEntry(_SQM_STREAM_ENTRY* entry, const wchar_t* text)
{
    entry->text = text && *text ? text : nullEntry;
    entry->type = 2;
}

// FUNCTION: PURBLEPLACE 0x0104e1c8
void __stdcall FireHelpEntryDataPoint(const wchar_t* name)
{
    _SQM_STREAM_ENTRY entry = {0};
    WinSqmCreateStringStreamEntry(&entry, name);
    WinSqmAddToStream(0, 911, 1, &entry);
}

// GLOBAL: PURBLEPLACE 0x0101bd98
extern const wchar_t helpEntry[] = L"HELP_ENTRY_ID_GAMES_PURBLE_PLACE_HELP";

// GLOBAL: PURBLEPLACE 0x0101bc28
extern const wchar_t helpUri[] = L"mshelp://windows/?id=134bdabf-fc1a-4b81-9cc9-43bcf9bad6fb";

// FUNCTION: PURBLEPLACE 0x0104e1fd
const wchar_t* EngineHandler::GetHelpGUID() const
{
    FireHelpEntryDataPoint(helpEntry);
    return helpUri;
}

// GLOBAL: PURBLEPLACE 0x0101bde4
extern const GUID gameId = {0xfc45890c, 0xd65a, 0x48d5, {0xbf, 0xd0, 0x5c, 0xb7, 0xe1, 0xe2, 0xa5, 0xc3}};

// FUNCTION: PURBLEPLACE 0x0104e20d
const GUID EngineHandler::GetRichGameMediaGameID() const
{
    return gameId;
}

// GLOBAL: PURBLEPLACE 0x0101bdf4
extern const wchar_t resourceFile[] = L"PurblePlace.dll";

// FUNCTION: PURBLEPLACE 0x0104e228
const wchar_t* EngineHandler::GetResourceDllFileName() const
{
    return resourceFile;
}

// GLOBAL: PURBLEPLACE 0x0101be14
extern const wchar_t projectName[] = L"Purble Place";

// FUNCTION: PURBLEPLACE 0x0104e22e
const wchar_t* EngineHandler::GetProjectName()
{
    return projectName;
}

// GLOBAL: PURBLEPLACE 0x010b9868
static wchar_t windowTitle[512];

// FUNCTION: PURBLEPLACE 0x0104e234
const wchar_t* EngineHandler::GetWindowTitle()
{
    if (!windowTitle[0] && !LoadStringW(GetModuleHandleW(0), 112, windowTitle, 512))
        wcsncpy_s(windowTitle, 512, GetProjectName(), _TRUNCATE);
    return windowTitle;
}

// FUNCTION: PURBLEPLACE 0x0104e27e
const wchar_t* EngineHandler::GetWindowIcon()
{
    return MAKEINTRESOURCEW(102);
}

// FUNCTION: PURBLEPLACE 0x0104e282
const wchar_t* EngineHandler::GetWindowMenu()
{
    return MAKEINTRESOURCEW(174);
}

// FUNCTION: PURBLEPLACE 0x0104e288
const wchar_t* EngineHandler::GetKeyAcceleratorResId()
{
    return MAKEINTRESOURCEW(155);
}

// GLOBAL: PURBLEPLACE 0x0101be30
wchar_t splashText[] = L"|52586|SplashScreen|LOADING// Splash screen text";

// FUNCTION: PURBLEPLACE 0x0104e28e
wchar_t* EngineHandler::GetSplashText()
{
    return splashText;
}

// GLOBAL: PURBLEPLACE 0x0101be98
wchar_t splashFont[] = L"|54378|SplashScreen|Segoe UI// Splash screen font";

// FUNCTION: PURBLEPLACE 0x0104e294
wchar_t* EngineHandler::GetSplashTextFont()
{
    return splashFont;
}

// GLOBAL: PURBLEPLACE 0x0101bf00
extern const wchar_t splashSize[] = L"|63782|SplashScreen|60// Splash screen font size";

// FUNCTION: PURBLEPLACE 0x0104e29a
int EngineHandler::GetSplashTextFontSize()
{
    wchar_t* text = LocalizeMessage(splashSize);
    int size = _wtoi(text);
    LocalFree(text);
    return size;
}

// FUNCTION: PURBLEPLACE 0x0104e2c1
bool EngineHandler::OnClose()
{
    if (g_pPurblePlaceManager)
        return g_pPurblePlaceManager->OnGameClose();
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104e2d3
void EngineHandler::ReportOutOfMemory()
{
    DialogHelper::ShowMessageBox(112, 136, 1, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
}

// FUNCTION: PURBLEPLACE 0x0104e2ed
void EngineHandler::ShutdownGameCode()
{
    if (g_pPurblePlaceManager)
        delete g_pPurblePlaceManager;
    g_pPurblePlaceManager = 0;
    GameAudio::CleanupGameAudio();
    DialogHelper::Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0104e30f
void EngineHandler::UpdateGameCode()
{
    if (g_pPurblePlaceManager)
        g_bRun = g_pPurblePlaceManager->Update(g_oneThirtieth);
}
// FUNCTION: PURBLEPLACE 0x0104e32e
void EngineHandler::GetStatusBarParts(unsigned int width, unsigned int, unsigned int* parts)
{
    parts[0] = width - 600;
    parts[1] = width - 300;
    parts[2] = width;
}

// FUNCTION: PURBLEPLACE 0x0104e351
unsigned int EngineHandler::ShouldCreateStatusBar() const
{
    return 3;
}

// GLOBAL: PURBLEPLACE 0x0101bf68
extern const wchar_t gdfPath[] = L"\\Microsoft Games\\Purble Place\\PurblePlace.exe";

// FUNCTION: PURBLEPLACE 0x0104e355
const wchar_t* EngineHandler::GetGdfPath()
{
    return gdfPath;
}

// GLOBAL: PURBLEPLACE 0x010b9c6c
static bool g_lastNewGameHintShown;
// GLOBAL: PURBLEPLACE 0x010b9c68
static unsigned long g_lastNewGameHintTick;

static void SetActiveGameState(int state)
{
    g_pPurblePlaceManager->SetState(state);
}

// FUNCTION: PURBLEPLACE 0x0104e35b
void __stdcall HandlePurblePlaceCommand(unsigned int command)
{
    unsigned int effectiveCommand = command;
    switch (command)
    {
    case 0x9C42u:
    case 0x9C4Bu:
    case 0x9CDBu:
    case 0x9CEDu:
        if (command == 0x9CEDu)
        {
            if (g_lastNewGameHintShown)
            {
                if (GetTickCount() - g_lastNewGameHintTick < 0x4E2u)
                    return;
                g_lastNewGameHintTick = GetTickCount();
            }
            else
            {
                g_lastNewGameHintShown = true;
                g_lastNewGameHintTick = GetTickCount();
            }
        }
        if (!g_pPurblePlaceManager)
            return;
        {
            int activeGame = g_pPurblePlaceManager->state;
            if (activeGame)
            {
                if (command == 0x9CEDu)
                {
                    if (activeGame == 2)
                        effectiveCommand = 0x9C42u;
                    else if (activeGame == 1)
                        effectiveCommand = 0x9C4Bu;
                    else if (activeGame == 3)
                        effectiveCommand = 0x9CDBu;
                }
                if (effectiveCommand == 0x9C42u || effectiveCommand == 0x9C4Bu || effectiveCommand == 0x9CDBu)
                {
                    bool hasStarted;
                    bool hasEnded;
                    int dialogId;
                    if (effectiveCommand == 0x9C42u)
                    {
                        hasStarted = g_pComfyCakesGame->GetHasGameStarted();
                        hasEnded = g_pComfyCakesGame->GetHasGameEnded();
                        dialogId = Engine_IsMediaCenter() ? 241 : 173;
                    }
                    else if (effectiveCommand == 0x9C4Bu)
                    {
                        hasStarted = g_pBuildAPurbleGame->GetHasGameStarted();
                        hasEnded = g_pBuildAPurbleGame->GetHasGameEnded();
                        dialogId = Engine_IsMediaCenter() ? 240 : 159;
                    }
                    else
                    {
                        hasStarted = g_pConcentrationGame->GetHasGameStarted();
                        hasEnded = g_pConcentrationGame->GetHasGameEnded();
                        dialogId = Engine_IsMediaCenter() ? 242 : 186;
                    }
                    if (hasStarted && !hasEnded)
                    {
                        if (effectiveCommand == 0x9CDBu)
                            g_pConcentrationGame->board->ForceSneakHide();
                        TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
                        TASKDIALOG_BUTTON buttons[2];
                        unsigned int results[2];
                        buttons[0].nButtonID = 1;
                        buttons[0].pszButtonText = MAKEINTRESOURCEW(static_cast<unsigned short>(
                            (effectiveCommand == 0x9C42u ? 168 : (effectiveCommand == 0x9C4Bu ? 167 : 196))));
                        buttons[1].nButtonID = 2;
                        buttons[1].pszButtonText = MAKEINTRESOURCEW(169);
                        config.pButtons = buttons;
                        config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
                        config.pszWindowTitle = MAKEINTRESOURCEW(165);
                        config.pszMainInstruction = MAKEINTRESOURCEW(166);
                        config.cButtons = 2;
                        config.nDefaultButton = 1;
                        results[0] = 1;
                        results[1] = 2;
                        if (DialogHelper::ShowDialog(&config, static_cast<unsigned int>(dialogId), results, 2, 0x4A1u,
                                                     0) == 2)
                            return;
                    }
                }
                if (ChooseDifficulty(static_cast<int>(effectiveCommand)))
                {
                    switch (effectiveCommand)
                    {
                    case 0x9C42u:
                        g_pComfyCakesGame->OnUserEndedGame();
                        SetActiveGameState(2);
                        break;
                    case 0x9C4Bu:
                        g_pBuildAPurbleGame->OnUserEndedGame();
                        SetActiveGameState(1);
                        break;
                    case 0x9CDBu:
                        g_pConcentrationGame->OnUserEndedGame();
                        SetActiveGameState(3);
                        break;
                    }
                }
                return;
            }
            if (ChooseDifficulty(static_cast<int>(effectiveCommand)) != 1)
                return;
            if (effectiveCommand == 0x9CEDu)
            {
                int active = g_pPurblePlaceManager->state;
                if (active == 2)
                {
                    SetActiveGameState(2);
                    return;
                }
                if (active == 1)
                {
                    SetActiveGameState(1);
                    return;
                }
                if (active != 3)
                    return;
                effectiveCommand = 0x9CDBu;
            }
            switch (effectiveCommand)
            {
            case 0x9C4Bu:
                SetActiveGameState(1);
                return;
            case 0x9C42u:
                SetActiveGameState(2);
                return;
            case 0x9CDBu:
                SetActiveGameState(3);
                break;
            }
        }
        return;
    case 0x9C44u:
        if (g_pPurblePlaceManager)
            g_pPurblePlaceManager->OnGameHint();
        return;
    case 0x9C45u:
        Engine_ShowHelp();
        return;
    case 0x9C46u:
    {
        HICON icon = LoadIconW(g_hInstance, MAKEINTRESOURCEW(0x66));
        Str other(0x9A);
        Str app(0x70);
        ShellAboutW(g_hWnd, app.text, other.text, icon);
        Engine_ResetTimer();
        return;
    }
    case 0x9C48u:
        if (g_pPurblePlaceManager)
        {
            int active = g_pPurblePlaceManager->state;
            if (active == 1)
                BAPOptionsDialog::Show();
            else if (active == 2)
                CCOptionsDialog::Show();
            else if (active == 3)
                CONOptionsDialog::Show();
        }
        return;
    case 0x9C49u:
        if (!Engine_IsMediaCenter())
            ShowStatisticsDialog();
        return;
    case 0x9C4Au:
        PostMessageW(g_hWnd, 0x10u, 0, 0);
        return;
    case 0x9C4Cu:
        g_pBuildAPurbleGame->ToggleCurtain();
        return;
    case 0x9C51u:
        g_pComfyCakesGame->ReloadVars();
        return;
    case 0x9C76u:
    case 0x9C77u:
    case 0x9C78u:
    case 0x9C79u:
    case 0x9C7Au:
    case 0x9C7Bu:
    case 0x9C7Cu:
    case 0x9C7Du:
    case 0x9C7Eu:
    case 0x9C7Fu:
    case 0x9C80u:
    case 0x9C81u:
    case 0x9C82u:
    case 0x9C83u:
    case 0x9C84u:
        SetDebugFeature(0, 0x9C76u, command);
        return;
    case 0x9C85u:
    case 0x9C86u:
    case 0x9C87u:
    case 0x9C88u:
    case 0x9C89u:
    case 0x9C8Au:
    case 0x9C8Bu:
    case 0x9C8Cu:
    case 0x9C8Du:
    case 0x9C8Eu:
    case 0x9C8Fu:
    case 0x9C90u:
    case 0x9C91u:
    case 0x9C92u:
    case 0x9C93u:
        SetDebugFeature(4u, 0x9C85u, command);
        return;
    case 0x9C94u:
    case 0x9C95u:
    case 0x9C96u:
    case 0x9C97u:
    case 0x9C98u:
    case 0x9C99u:
    case 0x9C9Au:
    case 0x9C9Bu:
    case 0x9C9Cu:
    case 0x9C9Du:
    case 0x9C9Eu:
    case 0x9C9Fu:
    case 0x9CA0u:
    case 0x9CA1u:
    case 0x9CA2u:
        SetDebugFeature(1u, 0x9C94u, command);
        return;
    case 0x9CA3u:
    case 0x9CA4u:
    case 0x9CA5u:
    case 0x9CA6u:
    case 0x9CA7u:
    case 0x9CA8u:
    case 0x9CA9u:
    case 0x9CAAu:
    case 0x9CABu:
    case 0x9CACu:
    case 0x9CADu:
    case 0x9CAEu:
    case 0x9CAFu:
    case 0x9CB0u:
    case 0x9CB1u:
        SetDebugFeature(2u, 0x9CA3u, command);
        return;
    case 0x9CB2u:
    case 0x9CB3u:
    case 0x9CB4u:
    case 0x9CB5u:
    case 0x9CB6u:
    case 0x9CB7u:
    case 0x9CB8u:
    case 0x9CB9u:
    case 0x9CBAu:
    case 0x9CBBu:
    case 0x9CBCu:
    case 0x9CBDu:
    case 0x9CBEu:
    case 0x9CBFu:
    case 0x9CC0u:
        SetDebugFeature(3u, 0x9CB2u, command);
        return;
    case 0x9CCDu:
    case 0x9CCEu:
    case 0x9CCFu:
    case 0x9CD0u:
    case 0x9CD1u:
    case 0x9CD2u:
    case 0x9CD3u:
        g_pBuildAPurbleGame->forcedTemplateId = static_cast<int>(command) - 40141;
        return;
    case 0x9CD5u:
        g_pComfyCakesGame->ToggleTimeAttackMode();
        return;
    case 0x9CD6u:
        g_pComfyCakesGame->SetState(2);
        return;
    case 0x9CD7u:
        g_pComfyCakesGame->SlideLeft();
        return;
    case 0x9CD8u:
        g_pComfyCakesGame->SlideRight();
        return;
    case 0x9CDFu:
        if (g_pConcentrationGame->board->SneakPeakCheck())
            g_pConcentrationGame->board->SneakPeaker();
        return;
    case 0x9CE2u:
        g_pConcentrationGame->board->ForceWin();
        return;
    case 0x9CE4u:
        g_pConcentrationGame->board->DoMixer();
        return;
    case 0x9CE5u:
        g_pConcentrationGame->board->ForceLose();
        return;
    case 0x9CE7u:
        if (g_pPurblePlaceManager)
        {
            int active = g_pPurblePlaceManager->state;
            if (active == 1)
                g_pBuildAPurbleGame->ReturnToMainMenu();
            else if (active == 2)
                g_pComfyCakesGame->ReturnToMainMenu();
            else if (active == 3)
                g_pConcentrationGame->ReturnToMainMenu();
        }
        return;
    default:
        return;
    }
}

// FUNCTION: PURBLEPLACE 0x0104e9ca
LRESULT EngineHandler::HandleWindowsMessage(HWND, UINT message, WPARAM wParam, LPARAM, bool& handled)
{
    handled = false;
    if (message == 1)
        return 0;
    if (message == 0x102)
    {
        if (g_pRenderManager && g_pRenderManager->engineState)
        {
            if (g_pPurblePlaceManager && g_pPurblePlaceManager->state == 2)
            {
                if (wParam == 0x0d || wParam == 0x1b || wParam == 0x20)
                    g_pComfyCakesGame->SkipChefAnimation();
            }
        }
        return 1;
    }
    if (message == 0x111)
    {
        if (g_pRenderManager && g_pRenderManager->engineState)
            HandlePurblePlaceCommand(static_cast<unsigned short>(wParam));
        return 1;
    }
    if (message == 0x211)
        GameAudio::StopAllSounds();
    return 0;
}

// FUNCTION: PURBLEPLACE 0x0104ea58
bool EngineHandler::InitializeGameCode()
{
    DialogHelper::Init(g_hInstance, g_hWnd, Engine_IsMediaCenter());
    if (!LoadAcceleratorsW(g_hInstance, MAKEINTRESOURCEW(0x9b)))
        Log(0x40001u, L"EngineHandler::InitializeGameCode() - Failed to load accelerators from resources.");
    GameAudio::LoadGameAudio(true);
    Event::RegisterEventType(Event::MovieComplete, Event_MovieComplete::Create);
    g_pPurblePlaceManager = new PurblePlaceManager();
    if (g_pPurblePlaceManager->Init())
    {
        Engine_ResetTimer();
        return true;
    }
    DialogHelper::ShowMessageBox(0x70, 0x72, 1, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
    if (g_pPurblePlaceManager)
        delete g_pPurblePlaceManager;
    g_pPurblePlaceManager = 0;
    return false;
}

// FUNCTION: PURBLEPLACE 0x0104eb25
void EngineHandler::OnLostFocus()
{
    if (g_pPurblePlaceManager && g_pPurblePlaceManager->state == 3 && g_pConcentrationGame &&
        g_pConcentrationGame->board)
    {
        Board* board = g_pConcentrationGame->board;
        if (board->cards.count)
            board->ForceSneakHide();
    }
}

// FUNCTION: PURBLEPLACE 0x0104eb54
bool ControllerHandler::HandleEvent(int*, ControllerInput* input, wchar_t* key, bool*, bool*, bool*)
{
    if (g_pPurblePlaceManager && g_pPurblePlaceManager->state == 2)
    {
        switch (*input)
        {
        case PageUpInput:
            *key = VK_PRIOR;
            break;
        case PageDownInput:
            *key = VK_NEXT;
            break;
        }
    }
    return false;
}

// FUNCTION: PURBLEPLACE 0x010548bf
const wchar_t* __stdcall PurblePlaceLogger::PurblePlaceLogResolver(unsigned int id)
{
    const wchar_t* result = 0;
    switch (id)
    {
    case 0x10000u:
        result = L"PPLogGeneral: ";
        break;
    case 0x10001u:
        result = L"ERROR_PP: ";
        break;
    case 0x20000u:
        result = L"PPLogStash: ";
        break;
    case 0x40000u:
        result = L"BAPLogGeneral: ";
        break;
    case 0x40001u:
        result = L"ERROR_BAP: ";
        break;
    case 0x80000u:
        result = L"BAPLogFace: ";
        break;
    case 0x100000u:
        result = L"BAPLogFeature: ";
        break;
    case 0x200000u:
        result = L"BAPLogHistory: ";
        break;
    case 0x400000u:
        result = L"CCLogGeneral: ";
        break;
    case 0x400001u:
        result = L"ERROR_CC: ";
        break;
    case 0x800000u:
        result = L"CCLogBelt: ";
        break;
    case 0x1000000u:
        result = L"CCLogCake: ";
        break;
    case 0x2000000u:
        result = L"CCLogTool: ";
        break;
    case 0x4000000u:
        result = L"CCLogChef: ";
        break;
    case 0x8000000u:
        result = L"ConLogGeneral: ";
        break;
    case 0x8000001u:
        result = L"ERROR_CON: ";
        break;
    }
    return result;
}

namespace ConUI
{
extern const wchar_t loaderErrorFormat[];
}

namespace SettingsXml
{
// GLOBAL: PURBLEPLACE 0x01015e68
extern const wchar_t versionPath[] = L"/Version";
// GLOBAL: PURBLEPLACE 0x01022328
extern const wchar_t invalidVersion[] = L"Invalid settings version";
// GLOBAL: PURBLEPLACE 0x010222f0
extern const wchar_t readContext[] = L"PurblePlaceManager::FromXml";
// GLOBAL: PURBLEPLACE 0x010222dc
extern const wchar_t tipsPath[] = L"/UseTips";
// GLOBAL: PURBLEPLACE 0x010222c8
extern const wchar_t soundPath[] = L"/UseSound";
// GLOBAL: PURBLEPLACE 0x010222a8
extern const wchar_t animationsPath[] = L"/UseAnimations";
// GLOBAL: PURBLEPLACE 0x0102228c
extern const wchar_t autoLoadPath[] = L"/UseAutoload";
// GLOBAL: PURBLEPLACE 0x01022264
extern const wchar_t autoSavePath[] = L"/AutoSaveGameOnExit";
// GLOBAL: PURBLEPLACE 0x01022228
extern const wchar_t introTipPath[] = L"/PurblePlaceHowToPlayTipShown";

// GLOBAL: PURBLEPLACE 0x0101511c
extern const wchar_t versionKey[] = L"Version";
// GLOBAL: PURBLEPLACE 0x01022620
extern const wchar_t versionError[] = L"Error writing version node";
// GLOBAL: PURBLEPLACE 0x010225ec
extern const wchar_t writeContext[] = L"PurblePlaceManager::ToXml";
// GLOBAL: PURBLEPLACE 0x010225dc
extern const wchar_t tipsKey[] = L"UseTips";
// GLOBAL: PURBLEPLACE 0x010225a4
extern const wchar_t tipsError[] = L"Error writing tip flag node";
// GLOBAL: PURBLEPLACE 0x01022590
extern const wchar_t soundKey[] = L"UseSound";
// GLOBAL: PURBLEPLACE 0x01022554
extern const wchar_t soundError[] = L"Error writing sound flag node";
// GLOBAL: PURBLEPLACE 0x01022538
extern const wchar_t animationsKey[] = L"UseAnimations";
// GLOBAL: PURBLEPLACE 0x010224f0
extern const wchar_t animationsError[] = L"Error writing animations flag node";
// GLOBAL: PURBLEPLACE 0x010224d4
extern const wchar_t autoLoadKey[] = L"UseAutoload";
// GLOBAL: PURBLEPLACE 0x01022490
extern const wchar_t autoLoadError[] = L"Error writing autoload flag node";
// GLOBAL: PURBLEPLACE 0x01022468
extern const wchar_t autoSaveKey[] = L"AutoSaveGameOnExit";
// GLOBAL: PURBLEPLACE 0x01022408
extern const wchar_t autoSaveError[] = L"Error writing auto save game on exit flag node";
// GLOBAL: PURBLEPLACE 0x010223cc
extern const wchar_t introTipKey[] = L"PurblePlaceHowToPlayTipShown";
// GLOBAL: PURBLEPLACE 0x01022360
extern const wchar_t introTipError[] = L"Error writing purble place how to tip shown flag node";

// GLOBAL: PURBLEPLACE 0x01022770
extern const wchar_t rootName[] = L"PurblePlaceSettings";
// GLOBAL: PURBLEPLACE 0x010226e8
extern const wchar_t appendError[] = L"PurblePlaceManager::SaveSettings() - Failed to append setting data.";
// GLOBAL: PURBLEPLACE 0x01022658
extern const wchar_t saveError[] = L"PurblePlaceManager::SaveSettings() - Failed to save out the Settings.";
}

// FUNCTION: PURBLEPLACE 0x010549d2
bool PurblePlaceManager::PurblePlaceManagerSettings::FromXml(const XmlNode* node)
{
    if (!node)
        return false;
    unsigned int xmlVersion = node->GetXmlUInt(SettingsXml::versionPath, 3u);
    version = static_cast<int>(xmlVersion);
    if (xmlVersion != 3)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::readContext, SettingsXml::invalidVersion);
        return false;
    }
    showTips = node->GetXmlBool(SettingsXml::tipsPath, true);
    playSound = node->GetXmlBool(SettingsXml::soundPath, true);
    animationPreference = node->GetXmlBool(SettingsXml::animationsPath, true);
    autoLoad = node->GetXmlBool(SettingsXml::autoLoadPath, false);
    autoSaveGameOnExit = node->GetXmlBool(SettingsXml::autoSavePath, false);
    introTipShown = node->GetXmlBool(SettingsXml::introTipPath, false);
    return true;
}
// FUNCTION: PURBLEPLACE 0x01054a8b
bool PurblePlaceManager::PurblePlaceManagerSettings::ToXml(XmlNode* node)
{
    if (!SerializableData::AppendUInt(node, SettingsXml::versionKey, static_cast<unsigned int>(version)))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::versionError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::tipsKey, showTips))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::tipsError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::soundKey, playSound))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::soundError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::animationsKey, animationPreference))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::animationsError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::autoLoadKey, autoLoad))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::autoLoadError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::autoSaveKey, autoSaveGameOnExit))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::autoSaveError);
        return false;
    }
    if (!SerializableData::AppendBool(node, SettingsXml::introTipKey, introTipShown))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, SettingsXml::writeContext, SettingsXml::introTipError);
        return false;
    }
    return true;
}

// GLOBAL: PURBLEPLACE 0x010221c8
const wchar_t PurblePlaceManager::PP_SETTINGS_FILENAME[] = L"PurblePlaceSettings.xml";

// FUNCTION: PURBLEPLACE 0x01054b7f
bool PurblePlaceManager::SaveSettings()
{
    XmlNode* file = new XmlNode;
    file->SetNodeName(SettingsXml::rootName);
    if (!settings->ToXml(file))
    {
        Log(0x10001u, SettingsXml::appendError);
        delete file;
        return false;
    }
    if (!XmlStash::SaveXMLFile(PP_SETTINGS_FILENAME, file, 0x1c, true))
    {
        Log(0x10001u, SettingsXml::saveError);
        delete file;
        return false;
    }
    delete file;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01054c1b
bool PurblePlaceManager::Update(float deltaTime)
{
    updateTime = deltaTime;
    RunStateMachine();
    return running;
}

// GLOBAL: PURBLEPLACE 0x01022798
extern const wchar_t closeSettingsError[] = L"PurblePlaceManager::OnGameClose() - Failed to save out the settings.";

// FUNCTION: PURBLEPLACE 0x01054c39
bool PurblePlaceManager::OnGameClose()
{
    enum CloseAction
    {
        SaveGame = 1023,
        DiscardGame = 1025
    };
    bool showPrompt = true;
    int result = DiscardGame;
    if (!SaveSettings())
        Log(0x10001u, closeSettingsError);
    if (settings->autoSaveGameOnExit == true)
    {
        result = SaveGame;
        showPrompt = false;
    }
    if (!state || (state == 1 && g_pBuildAPurbleGame->state != 2) ||
        (state == 2 && (g_pComfyCakesGame->state != 1 || !g_pComfyCakesGame->GetHasGameStarted())) ||
        (state == 3 && g_pConcentrationGame->state != 1))
    {
        result = DiscardGame;
        showPrompt = false;
    }
    if (showPrompt == true)
    {
        TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
        TASKDIALOG_BUTTON buttons[3];
        unsigned int results[3];
        buttons[0].nButtonID = -1;
        config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
        config.pszWindowTitle = MAKEINTRESOURCEW(155);
        config.pszMainInstruction = MAKEINTRESOURCEW(156);
        buttons[0].pszButtonText = MAKEINTRESOURCEW(157);
        buttons[1].nButtonID = -2;
        buttons[1].pszButtonText = MAKEINTRESOURCEW(158);
        buttons[2].nButtonID = IDCANCEL;
        buttons[2].pszButtonText = MAKEINTRESOURCEW(159);
        config.cButtons = 3;
        config.pButtons = buttons;
        config.nDefaultButton = SaveGame;
        results[0] = SaveGame;
        results[1] = DiscardGame;
        results[2] = IDCANCEL;
        if (Engine_IsMediaCenter())
            result = DialogHelper::ShowDialog(&config, 0xee, results, 3, 0x4a1, 0);
        else
            result = DialogHelper::ShowDialog(&config, 0x9d, results, 3, 0, 0);
    }
    switch (result)
    {
    case SaveGame:
        switch (state)
        {
        case 1:
            g_pBuildAPurbleGame->OnGameExit(true);
            break;
        case 2:
            g_pComfyCakesGame->OnGameExit(true);
            break;
        case 3:
            g_pConcentrationGame->OnGameExit(true);
            break;
        }
        return true;
    case DiscardGame:
        switch (state)
        {
        case 1:
            if (showPrompt && g_pBuildAPurbleGame->resumedDefaultSave)
                g_pBuildAPurbleGame->DeleteSavedGameState();
            g_pBuildAPurbleGame->OnGameExit(false);
            break;
        case 2:
            if (showPrompt && g_pComfyCakesGame->resumedDefaultSave)
                g_pComfyCakesGame->DeleteSavedGameState();
            g_pComfyCakesGame->OnGameExit(false);
            break;
        case 3:
            if (showPrompt && g_pConcentrationGame->resumedDefaultSave)
                g_pConcentrationGame->DeleteSavedGameState();
            g_pConcentrationGame->OnGameExit(false);
            break;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: PURBLEPLACE 0x01054dc7
void PurblePlaceManager::OnGameHint()
{
    int value = state - 1;
    if (value == 0)
        g_pBuildAPurbleGame->ShowHint(true);
}
// FUNCTION: PURBLEPLACE 0x01054ddb
void PurblePlaceManager::ShowGameIntroTip()
{
    if (settings->showTips)
    {
        NodeBase* node = cakesButton;
        int x = node->x + 2 * node->width / 3;
        int y = node->y + 4 * node->height / 5;
        tips->ShowTipIfEnabledAtLoc(L"IntroTip", true, x, y, 0, true);
        settings->introTipShown = true;
    }
}
// FUNCTION: PURBLEPLACE 0x01054e2c
void PurblePlaceManager::OnButtonClick(const Event_ButtonClick* event)
{
    if (!event)
        return;
    if (settings->showTips)
    {
        tips->DestroyTip();
        tips->DestroyLastTip();
    }
    g_pRenderManager->Render(true);
    NodeBase* button = event->button;
    if (button == shopButton)
    {
        if (!g_pBuildAPurbleGame->curtainActive || g_pBuildAPurbleGame->SavedGameExists() == true ||
            ShowBAPDifficultyDialog() == true)
            SetState(1);
    }
    else if (button == cakesButton)
    {
        if (g_pComfyCakesGame->generalDataLoaded == true || g_pComfyCakesGame->SavedGameExists() == true ||
            ShowCCDifficultyDialog() == true)
            SetState(2);
    }
    else if (button == pairsButton)
    {
        if (!g_pConcentrationGame->statsMissing || g_pConcentrationGame->SavedGameExists() == true ||
            ShowCONDifficultyDialog() == true)
            SetState(3);
    }
    else if (button == exitButton)
    {
        OnGameClose();
        PostMessageW(g_hWnd, WM_CLOSE, 0, 0);
    }
}
// FUNCTION: PURBLEPLACE 0x01054f0f
void PurblePlaceManager::HandleEvent(Event* event)
{
    if (!event)
        return;
    if (event->type == Event::ButtonClick)
    {
        OnButtonClick(static_cast<Event_ButtonClick*>(event));
    }
    else if (event->type == Event::FocusGetNextTabNode)
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        unsigned int index = -1;
        if (tab->sender == pairsButton)
            index = tab->shiftHeld == true ? exitButton->GetTabIndex() : cakesButton->GetTabIndex();
        else if (tab->sender == exitButton)
            index = tab->shiftHeld == true ? shopButton->GetTabIndex() : pairsButton->GetTabIndex();
        else if (tab->sender == cakesButton)
            index = tab->shiftHeld == true ? pairsButton->GetTabIndex() : shopButton->GetTabIndex();
        else if (tab->sender == shopButton)
            index = tab->shiftHeld == true ? cakesButton->GetTabIndex() : exitButton->GetTabIndex();
        tab->tabIndex = index;
    }
    else if (event->type == Event::FocusGetNodeAtDir)
    {
        Event_FocusGetNodeAtDir* focus = static_cast<Event_FocusGetNodeAtDir*>(event);
        switch (focus->direction)
        {
        case Event_FocusGetNodeAtDir::Down:
            if (g_pUserInterface->GetCurrentFocus() == pairsButton ||
                g_pUserInterface->GetCurrentFocus() == cakesButton || g_pUserInterface->GetCurrentFocus() == shopButton)
                focus->tabIndex = exitButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == exitButton)
                focus->tabIndex = pairsButton->GetTabIndex();
            break;
        case Event_FocusGetNodeAtDir::Up:
            if (g_pUserInterface->GetCurrentFocus() == exitButton)
                focus->tabIndex = pairsButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == pairsButton ||
                     g_pUserInterface->GetCurrentFocus() == cakesButton ||
                     g_pUserInterface->GetCurrentFocus() == shopButton)
                focus->tabIndex = exitButton->GetTabIndex();
            break;
        case Event_FocusGetNodeAtDir::Left:
            if (g_pUserInterface->GetCurrentFocus() == shopButton)
                focus->tabIndex = cakesButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == cakesButton)
                focus->tabIndex = pairsButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == pairsButton)
                focus->tabIndex = exitButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == exitButton)
                focus->tabIndex = shopButton->GetTabIndex();
            break;
        case Event_FocusGetNodeAtDir::Right:
            if (g_pUserInterface->GetCurrentFocus() == shopButton)
                focus->tabIndex = exitButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == pairsButton)
                focus->tabIndex = cakesButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == cakesButton)
                focus->tabIndex = shopButton->GetTabIndex();
            else if (g_pUserInterface->GetCurrentFocus() == exitButton)
                focus->tabIndex = pairsButton->GetTabIndex();
            break;
        }
        if (focus->tabIndex == -1)
            focus->tabIndex = focus->sender->GetTabIndex();
    }
}

// FUNCTION: PURBLEPLACE 0x01055105
void PurblePlaceManager::SetState(int newStateValue)
{
    previousState = state;
    nextState = newStateValue;
    IStateMachine::SetState(newStateValue);
}

// FUNCTION: PURBLEPLACE 0x01055120
void PurblePlaceManager::SetContextMenu()
{
    unsigned short menuId = 0;
    switch (state)
    {
    case 0:
        menuId = 171;
        break;
    case 1:
        menuId = 179;
        break;
    case 2:
        menuId = 178;
        break;
    case 3:
        menuId = 177;
        break;
    }
    if (menuId)
    {
        HMENU menu = LoadMenuW(GetModuleHandleW(0), MAKEINTRESOURCEW(menuId));
        g_hContextMenu = GetSubMenu(menu, 0);
        if (Engine_IsMediaCenter())
            Engine_MakeMCEOwnerDrawn(g_hContextMenu);
    }
}

// FUNCTION: PURBLEPLACE 0x01055186
int PurblePlaceManager::OnRunState(int current)
{
    switch (current)
    {
    case 0:
        cloudsMovie->playing = true;
        cloudsMovie->Show();
        break;
    case 1:
        g_pBuildAPurbleGame->Update(updateTime);
        break;
    case 2:
        g_pComfyCakesGame->Update(updateTime);
        break;
    case 3:
        g_pConcentrationGame->Update(updateTime);
        break;
    }
    return state;
}

// FUNCTION: PURBLEPLACE 0x010551da
PurblePlaceManager::PurblePlaceManagerSettings::PurblePlaceManagerSettings()
{
    version = 3;
    showTips = !Engine_IsMediaCenter();
    autoLoad = false;
    introTipShown = false;
    autoSaveGameOnExit = false;
    soundEnabled = true;
    playAnimations = true;
    playSound = true;
    animationPreference = true;
}

// FUNCTION: PURBLEPLACE 0x01055219
PurblePlaceManager::PurblePlaceManager()
{
    settings = 0;
    background = 0;
    foreground = 0;
    shopButton = 0;
    cakesButton = 0;
    pairsButton = 0;
    exitButton = 0;
    tipsContainer = 0;
    cloudsMovie = 0;
    cloudsContainer = 0;
    loadingContainer = 0;
    menuContainer = 0;
    cakesContainer = 0;
    shopContainer = 0;
    pairsContainer = 0;
    tips = 0;
    mainMenuTitle = 0;
    previousState = 0;
    state = 0;
    nextState = 0;
    running = true;
}
// FUNCTION: PURBLEPLACE 0x01055284
void PurblePlaceManager::Cleanup()
{
    g_pUserInterface->SetInitialTabOverride(0);
    delete tips;
    tips = 0;
    if (tipsContainer)
    {
        tipsContainer->DeleteSelf();
        tipsContainer = 0;
    }
    delete g_pComfyCakesGame;
    g_pComfyCakesGame = 0;
    delete g_pBuildAPurbleGame;
    g_pBuildAPurbleGame = 0;
    delete g_pConcentrationGame;
    g_pConcentrationGame = 0;

    NodeBase** nodes[] = {&exitButton,     &cakesButton,    &shopButton,       &pairsButton,
                          &background,     &foreground,     &loadingContainer, &shopContainer,
                          &cakesContainer, &pairsContainer, &menuContainer};
    for (unsigned int i = 0; i < sizeof(nodes) / sizeof(nodes[0]); ++i)
    {
        NodeBase*& node = *nodes[i];
        if (node)
        {
            node->DeleteSelf();
            node = 0;
        }
    }
    delete cloudsMovie;
    cloudsMovie = 0;
    cloudsContainer = 0;
    mainMenuTitle = 0;
    delete settings;
    settings = 0;
}
// FUNCTION: PURBLEPLACE 0x010553c8
bool PurblePlaceManager::LoadSettings()
{
    XmlNode* file = XmlStash::LoadXMLFile(PP_SETTINGS_FILENAME, 0x1c);
    if (!file)
        return false;
    bool result = settings->FromXml(file);
    delete file;
    settings->SetPlaySound(settings->playSound);
    settings->playAnimations = settings->animationPreference;
    return result;
}

// FUNCTION: PURBLEPLACE 0x01055414
unsigned int PurblePlaceManager::CreateTimerEvent(IEventListener* listener, float delay)
{
    unsigned int event = g_pTimer->CreateTimerEvent(listener, delay, 0);
    events.Add(event);
    return event;
}

// FUNCTION: PURBLEPLACE 0x01055447
void PurblePlaceManager::DeleteTimedEvent(unsigned int event)
{
    for (unsigned int i = 0; i < events.count; ++i)
    {
        if (events.data[i] == event)
        {
            events.data[i] = events.data[events.count - 1];
            if (events.count)
                --events.count;
        }
    }
    g_pTimer->DeleteEvent(event);
}

// GLOBAL: PURBLEPLACE 0x010b9860
HINSTANCE g_hInstance;
// GLOBAL: PURBLEPLACE 0x010bb5f4
HWND g_hWnd;

// GLOBAL: PURBLEPLACE 0x010b7020
bool g_bRun = true;

// GLOBAL: PURBLEPLACE 0x0101bf64
const float g_oneThirtieth = 0.033333335f;

// GLOBAL: PURBLEPLACE 0x010b97fc
HWND g_bapOptionsWnd;
// GLOBAL: PURBLEPLACE 0x010b9800
HWND g_bapIntermediateRadio;
// GLOBAL: PURBLEPLACE 0x010b9804
HWND g_bapExpertRadio;

// GLOBAL: PURBLEPLACE 0x010b9834
HWND g_ccSingleCakeCheck;
// GLOBAL: PURBLEPLACE 0x010b9844
HWND g_ccBeginnerRadio;
// GLOBAL: PURBLEPLACE 0x010b9848
HWND g_ccIntermediateRadio;
// GLOBAL: PURBLEPLACE 0x010b984c
HWND g_ccExpertRadio;

// GLOBAL: PURBLEPLACE 0x010ba42c
HWND g_conBeginnerRadio;
// GLOBAL: PURBLEPLACE 0x010ba430
HWND g_conIntermediateRadio;
// GLOBAL: PURBLEPLACE 0x010ba434
HWND g_conExpertRadio;

// GLOBAL: PURBLEPLACE 0x01022868
extern const wchar_t showMenuError[] = L"BuildAPurble::Show(): Unable to get a handle to the menu";

// GLOBAL: PURBLEPLACE 0x010237c8
extern const wchar_t hideMenuError[] = L"PurblePlaceManager::Hide(): Unable to get a handle to the menu";

// GLOBAL: PURBLEPLACE 0x0100bb9c
extern const wchar_t loadingScreenPath[] = L"UI\\PurblePlace\\Loading.xml";

// FUNCTION: PURBLEPLACE 0x01055493
void PurblePlaceManager::OnEnterState(int next)
{
    HMENU menu = GetMenu(g_hWnd);
    if (!menu)
        Log(0x40001u, showMenuError);
    switch (next)
    {
    case 0:
    {
        tips->AttachGlobalListeners();
        if (!Engine_IsMediaCenter())
        {
            HMENU newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xAE));
            HMENU oldMenu = GetMenu(g_hWnd);
            DestroyMenu(oldMenu);
            SetMenu(g_hWnd, newMenu);
            DrawMenuBar(g_hWnd);
        }
        SetContextMenu();
        menuContainer->SetAccessible(true, menuContainer->GetAccessRole());
        cakesButton->SetAccessible(true, cakesButton->GetAccessRole());
        shopButton->SetAccessible(true, shopButton->GetAccessRole());
        pairsButton->SetAccessible(true, pairsButton->GetAccessRole());
        exitButton->SetAccessible(true, exitButton->GetAccessRole());
        mainMenuTitle->SetAccessible(true, mainMenuTitle->GetAccessRole());
        menuContainer->SetVisible(true);
        if (menu)
        {
            EnableMenuItem(menu, 0x9C44u, MF_GRAYED);
            EnableMenuItem(menu, 0x9C48u, MF_GRAYED);
        }
        break;
    }
    case 1:
    {
        g_pUserInterface->ClearFocusAndLastFocus();
        shopContainer->SetAccessible(true, shopContainer->GetAccessRole());
        shopContainer->SetVisible(true);
        HMENU newMenu = 0;
        if (g_bDebugEnabled)
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xAF));
        else if (!Engine_IsMediaCenter())
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0x68));
        HMENU oldMenu = GetMenu(g_hWnd);
        DestroyMenu(oldMenu);
        SetMenu(g_hWnd, newMenu);
        DrawMenuBar(g_hWnd);
        SetContextMenu();
        if (menu)
        {
            EnableMenuItem(menu, 0x9C44u, MF_ENABLED);
            EnableMenuItem(menu, 0x9C48u, MF_ENABLED);
        }
        if (g_hContextMenu)
        {
            EnableMenuItem(g_hContextMenu, 0x9C44u, MF_ENABLED);
            EnableMenuItem(g_hContextMenu, 0x9C48u, MF_ENABLED);
        }
        if (!g_pBuildAPurbleGame->Show())
        {
            DialogHelper::ShowMessageBox(0x70u, 0x8Fu, 1u, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
            SetState(0);
            return;
        }
        break;
    }
    case 2:
    {
        g_pUserInterface->ClearFocusAndLastFocus();
        cakesContainer->SetAccessible(true, cakesContainer->GetAccessRole());
        cakesContainer->SetVisible(true);
        HMENU newMenu = 0;
        if (g_bDebugEnabled)
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0x69));
        else if (!Engine_IsMediaCenter())
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xAD));
        HMENU oldMenu = GetMenu(g_hWnd);
        DestroyMenu(oldMenu);
        SetMenu(g_hWnd, newMenu);
        DrawMenuBar(g_hWnd);
        SetContextMenu();
        if (menu)
            EnableMenuItem(menu, 0x9C48u, MF_ENABLED);
        if (g_hContextMenu)
            EnableMenuItem(g_hContextMenu, 0x9C48u, MF_ENABLED);
        g_pComfyCakesGame->Show();
        break;
    }
    case 3:
    {
        g_pUserInterface->ClearFocusAndLastFocus();
        pairsContainer->SetAccessible(true, pairsContainer->GetAccessRole());
        pairsContainer->SetVisible(true);
        HMENU newMenu = 0;
        if (g_bDebugEnabled)
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xB0));
        else if (!Engine_IsMediaCenter())
            newMenu = LoadMenuW(g_hInstance, MAKEINTRESOURCEW(0xAC));
        HMENU oldMenu = GetMenu(g_hWnd);
        DestroyMenu(oldMenu);
        SetMenu(g_hWnd, newMenu);
        DrawMenuBar(g_hWnd);
        SetContextMenu();
        if (menu)
            EnableMenuItem(menu, 0x9C48u, MF_ENABLED);
        if (g_hContextMenu)
            EnableMenuItem(g_hContextMenu, 0x9C48u, MF_ENABLED);
        g_pConcentrationGame->Show();
        break;
    }
    }
    loadingContainer->SetVisible(false);
}
// FUNCTION: PURBLEPLACE 0x01055855
PurblePlaceManager::~PurblePlaceManager()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0105589a
bool PurblePlaceManager::Init()
{
    srand(static_cast<unsigned int>(clock()));
    RegisterLogNameResolver(PurblePlaceLogger::PurblePlaceLogResolver);
    settings = new PurblePlaceManagerSettings();
    if (!settings)
    {
        Cleanup();
        return false;
    }
    LoadSettings();
    Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
    loadingContainer = NodeBase::CreateFromType(ConUI::baseNodeType, 0, true);
    if (!loadingContainer)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't create the loading labels container.");
        Cleanup();
        return false;
    }
    menuContainer = NodeBase::CreateFromType(ConUI::baseNodeType, 0, true);
    if (!menuContainer)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't create the Purble Place container.");
        Cleanup();
        return false;
    }
    menuContainer->SetName(L"m_pPurblePlaceContainer");
    cakesContainer = NodeBase::CreateFromType(ConUI::baseNodeType, 0, true);
    if (!cakesContainer)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't create the Comfy Cakes container.");
        Cleanup();
        return false;
    }
    shopContainer = NodeBase::CreateFromType(ConUI::baseNodeType, 0, true);
    if (!shopContainer)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't create the Build-a-Purble container.");
        Cleanup();
        return false;
    }
    pairsContainer = NodeBase::CreateFromType(ConUI::baseNodeType, 0, true);
    if (!pairsContainer)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't create the Concentration container.");
        Cleanup();
        return false;
    }
    NodeBase* root = g_pRenderManager->root;
    root->SetAccessName(L"|64102|Accessibility|Purple Place");
    root->SetAccessDescription(L"|64102|Accessibility|Purple Place");
    unsigned int width = 0;
    unsigned int height = 0;
    g_pUserInterface->GetLayoutResolution(&width, &height);
    menuContainer->interactive = false;
    menuContainer->SetSize(width, menuContainer->height);
    menuContainer->SetSize(menuContainer->width, height);
    menuContainer->SetAccessible(true, 0x10u);
    menuContainer->SetAccessName(L"|56503|Accessibility|Main Menu");
    menuContainer->SetAccessDescription(L"|56503|Accessibility|Main Menu");
    cakesContainer->interactive = false;
    cakesContainer->SetSize(width, cakesContainer->height);
    cakesContainer->SetSize(cakesContainer->width, height);
    cakesContainer->SetAccessible(true, 0x10u);
    cakesContainer->SetAccessName(L"|52402|Accessibility|Comfy Cakes");
    cakesContainer->SetAccessDescription(L"|52402|Accessibility|Comfy Cakes");
    shopContainer->interactive = false;
    shopContainer->SetSize(width, shopContainer->height);
    shopContainer->SetSize(shopContainer->width, height);
    shopContainer->SetAccessible(true, 0x10u);
    shopContainer->SetAccessName(L"|55479|Accessibility|Purble Shop");
    shopContainer->SetAccessDescription(L"|55479|Accessibility|Purble Shop");
    pairsContainer->interactive = false;
    pairsContainer->SetSize(width, pairsContainer->height);
    pairsContainer->SetSize(pairsContainer->width, height);
    pairsContainer->SetAccessible(true, 0x10u);
    pairsContainer->SetAccessName(L"|48479|Accessibility|Purble Pairs");
    pairsContainer->SetAccessDescription(L"|48479|Accessibility|Purble Pairs");

    XmlNode* xml = g_pXmlManager->GetXml(L"UI\\PurblePlace\\PurblePlaceManager.xml");
    if (!xml)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the main UI xml.");
        Cleanup();
        return false;
    }
    unsigned int childCount = xml->GetChildCount();
    for (unsigned int i = 0; i < childCount; ++i)
    {
        const XmlNode* child = xml->GetChild(i);
        if (child->MatchName(L"Background"))
        {
            if (background)
            {
                background->DeleteSelf();
                background = 0;
            }
            background = PurblePlaceUILoader::LoadBackground(child, menuContainer);
            if (!background)
            {
                Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the background.");
                Cleanup();
                return false;
            }
        }
        else if (child->MatchName(L"NodeLabel"))
        {
            wchar_t* name = child->XPathAttributeSearchSingle(L"/@Name");
            if (!wcscmp(name, L"MainMenuTitle"))
            {
                delete[] name;
                name = 0;
                mainMenuTitle = PurblePlaceUILoader::LoadLabel(child, menuContainer);
                mainMenuTitle->SetAccessName(L"|43456|Accessibility|Game Title");
            }
            else if (!wcscmp(name, L"MainMenuTitleShadow"))
            {
                delete[] name;
                name = 0;
                NodeBase* label = PurblePlaceUILoader::LoadLabel(child, menuContainer);
                unsigned int role = label->GetAccessRole();
                label->SetAccessible(false, role);
            }
            else if (!wcscmp(name, L"Loading"))
            {
                delete[] name;
                name = 0;
                NodeBase* label = PurblePlaceUILoader::LoadLabel(child, loadingContainer);
                unsigned int role = label->GetAccessRole();
                label->SetAccessible(false, role);
            }
            delete[] name;
        }
        else if (child->MatchName(L"NodeSprite"))
        {
            wchar_t* name = child->XPathAttributeSearchSingle(L"/@Name");
            if (!wcscmp(name, L"Foreground"))
            {
                delete[] name;
                name = 0;
                foreground = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(child, menuContainer, 0));
            }
            delete[] name;
        }
        else if (child->MatchName(L"NodeButton"))
        {
            wchar_t* name = child->XPathAttributeSearchSingle(L"/@Name");
            if (!wcscmp(name, L"BuildAPurbleButton"))
            {
                delete[] name;
                name = 0;
                if (shopButton)
                {
                    shopButton->DeleteSelf();
                    shopButton = 0;
                }
                shopButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(child, menuContainer));
                if (!shopButton)
                {
                    Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the build a purble button.");
                    Cleanup();
                    return false;
                }
                shopButton->handlesDirectionalFocus = true;
                shopButton->tabStop = true;
                shopButton->AddListener(static_cast<IEventListener*>(this));
            }
            else if (!wcscmp(name, L"ComfyCakesButton"))
            {
                delete[] name;
                name = 0;
                if (cakesButton)
                {
                    cakesButton->DeleteSelf();
                    cakesButton = 0;
                }
                cakesButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(child, menuContainer));
                if (!cakesButton)
                {
                    Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the comfy cakes button.");
                    Cleanup();
                    return false;
                }
                cakesButton->handlesDirectionalFocus = true;
                cakesButton->tabStop = true;
                cakesButton->AddListener(static_cast<IEventListener*>(this));
            }
            else if (!wcscmp(name, L"ConcentrationButton"))
            {
                delete[] name;
                name = 0;
                if (pairsButton)
                {
                    pairsButton->DeleteSelf();
                    pairsButton = 0;
                }
                pairsButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(child, menuContainer));
                if (!pairsButton)
                {
                    Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the concentration button.");
                    Cleanup();
                    return false;
                }
                pairsButton->handlesDirectionalFocus = true;
                pairsButton->tabStop = true;
                pairsButton->AddListener(static_cast<IEventListener*>(this));
            }
            else if (!wcscmp(name, L"ExitButton"))
            {
                delete[] name;
                name = 0;
                if (exitButton)
                {
                    exitButton->DeleteSelf();
                    exitButton = 0;
                }
                exitButton = static_cast<NodeBase*>(PurblePlaceUILoader::LoadButton(child, menuContainer));
                if (!exitButton)
                {
                    Log(0x10001u, L"PurblePlaceManager::Init() - Failed to load the exit button.");
                    Cleanup();
                    return false;
                }
                exitButton->tabStop = true;
                exitButton->handlesDirectionalFocus = true;
                exitButton->AddListener(static_cast<IEventListener*>(this));
            }
            delete[] name;
        }
    }

    cloudsContainer = NodeBase::CreateFromType(ConUI::baseNodeType, background, true);
    const XmlNode* cloudsXml = g_pXmlManager->GetXml(L"UI\\PurblePlace\\CloudsMovie.xml");
    if (!cloudsXml)
        return false;
    cloudsMovie = new PurblePlaceMovie();
    cloudsMovie->InitFromXml(cloudsXml, cloudsContainer, false);
    if (!cloudsMovie)
        return false;
    cloudsMovie->ResetAndHide();
    cloudsMovie->playing = false;
    cloudsMovie->Show();
    cloudsMovie->SetLooping(false);
    cloudsContainer->SetPosition(-390, -300);
    for (unsigned int i = 0; i < cloudsMovie->instances.count; ++i)
        (cloudsMovie->instances.data[i]->node)->SetClipping(true);

    g_pBuildAPurbleGame = new BuildAPurbleGame();
    if (!g_pBuildAPurbleGame)
    {
        Cleanup();
        return false;
    }
    const XmlNode* bapXml = g_pXmlManager->GetXml(L"UI\\BuildAPurble\\BuildAPurbleGame.xml");
    if (!bapXml)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't load the Build-A-Purble game XML.");
        Cleanup();
        return false;
    }
    if (!g_pBuildAPurbleGame->Init(bapXml, shopContainer))
    {
        delete g_pBuildAPurbleGame;
        g_pBuildAPurbleGame = 0;
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't initialze the Build-a-Purble game.");
        Cleanup();
        return false;
    }
    g_pComfyCakesGame = new ComfyCakesGame();
    if (!g_pComfyCakesGame)
    {
        Cleanup();
        return false;
    }
    const XmlNode* ccXml = g_pXmlManager->GetXml(L"UI\\ComfyCakes\\ComfyCakesGame.xml");
    if (!ccXml)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't load the ComfyCakes XML.");
        Cleanup();
        return false;
    }
    if (!g_pComfyCakesGame->Init(ccXml, cakesContainer))
    {
        delete g_pComfyCakesGame;
        g_pComfyCakesGame = 0;
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't initialize the Comfy Cakes game.");
        Cleanup();
        return false;
    }
    g_pConcentrationGame = new ConcentrationGame();
    if (!g_pConcentrationGame)
    {
        Cleanup();
        return false;
    }
    const XmlNode* conXml = g_pXmlManager->GetXml(ConUI::concentrationFile);
    if (!conXml)
    {
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't load the Concentration game XML.");
        Cleanup();
        return false;
    }
    if (!g_pConcentrationGame->Init(conXml, pairsContainer))
    {
        delete g_pConcentrationGame;
        g_pConcentrationGame = 0;
        Log(0x10001u, L"PurblePlaceManager::Init() - Couldn't initialze the Concentration game.");
        Cleanup();
        return false;
    }
    const XmlNode* tipsXml = g_pXmlManager->GetXml(L"UI\\PurblePlace\\Tips.xml");
    if (!tipsXml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"PurblePlaceManager::Init", L"Unable to load the tip xml.");
        Cleanup();
        return false;
    }
    tipsContainer = NodeBase::CreateFromType(ConUI::baseNodeType, menuContainer, true);
    if (!tipsContainer)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"PurblePlaceManager::Init", L"Failed to create tip container");
        Cleanup();
        return false;
    }
    tipsContainer->SetSize(0, tipsContainer->height);
    tipsContainer->SetSize(tipsContainer->width, 0);
    tipsContainer->interactive = false;
    tips = new TipManager(tipsXml, tipsContainer, false);
    if (!tips)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"PurblePlaceManager::Init", L"Failed to create tip manager instance");
        Cleanup();
        return false;
    }
    tips->AttachGlobalListeners();
    tips->playAnimations = settings->GetPlayAnimations();
    if (!settings->introTipShown)
        ShowGameIntroTip();

    cakesContainer->SetVisible(false);
    unsigned int role = cakesContainer->GetAccessRole();
    cakesContainer->SetAccessible(false, role);
    shopContainer->SetVisible(false);
    role = shopContainer->GetAccessRole();
    shopContainer->SetAccessible(false, role);
    pairsContainer->SetVisible(false);
    role = pairsContainer->GetAccessRole();
    pairsContainer->SetAccessible(false, role);

    this->state = 0;
    OnEnterState(0);
    g_pUserInterface->SetInitialTabOverride(static_cast<IEventListener*>(this));

    wchar_t path[260];
    path[0] = 0;
    memset(&path[1], 0, sizeof(path) - sizeof(path[0]));
    if (GetCommandLineFilename(path, 0x104))
    {
        if (wcsstr(path, L".PurblePairsSave-ms") || wcsstr(path, L"Concentration_"))
            SetState(3);
        else if (wcsstr(path, L".ComfyCakesSave-ms") || wcsstr(path, L"ComfyCakes_"))
            SetState(2);
        else if (wcsstr(path, L".PurbleShopSave-ms") || wcsstr(path, L"PurbleShop_"))
            SetState(1);
        else
            DialogHelper::ShowMessageBox(0x70, 0xDE, 1, MAKEINTRESOURCEW(0xffff), 0, 0, true);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01056475
void PurblePlaceManager::DestroyAllTimedEvents()
{
    for (unsigned int i = 0; i < events.count; ++i)
        g_pTimer->DeleteEvent(events.data[i]);
    events.count = 0;
}
static __forceinline void DisableGameCommands()
{
    HMENU menu = GetMenu(g_hWnd);
    if (menu)
    {
        EnableMenuItem(menu, 0x9C44, MF_GRAYED);
        EnableMenuItem(menu, 0x9C48, MF_GRAYED);
    }
    else
    {
        Log(0x40001u, hideMenuError);
    }
    if (g_hContextMenu)
    {
        EnableMenuItem(g_hContextMenu, 0x9C44, MF_GRAYED);
        EnableMenuItem(g_hContextMenu, 0x9C48, MF_GRAYED);
    }
}

// FUNCTION: PURBLEPLACE 0x010564a0
void PurblePlaceManager::OnLeaveState(int previous)
{
    loadingContainer->SetVisible(true);
    switch (previous)
    {
    case 0:
        tips->DestroyTip();
        tips->RemoveGlobalListeners();
        menuContainer->SetAccessible(false, menuContainer->GetAccessRole());
        menuContainer->SetVisible(false);
        break;
    case 1:
        if (nextState != state)
        {
            g_pBuildAPurbleGame->Hide();
            shopContainer->SetVisible(false);
            shopContainer->SetAccessible(false, shopContainer->GetAccessRole());
            Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
            DisableGameCommands();
        }
        break;
    case 2:
        if (nextState != state)
        {
            g_pComfyCakesGame->Hide();
            cakesContainer->SetVisible(false);
            cakesContainer->SetAccessible(false, cakesContainer->GetAccessRole());
            DisableGameCommands();
            Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
        }
        break;
    case 3:
        if (nextState != state)
        {
            g_pConcentrationGame->Cleanup();
            g_pConcentrationGame->Hide();
            DisableGameCommands();
            Engine_SetBackMode(LoadingBackStyle, loadingScreenPath, false);
        }
        break;
    }
    DestroyAllTimedEvents();
    Engine_SetStatusBarText(1u, emptyPath);
    Engine_SetStatusBarText(2u, emptyPath);
}
// FUNCTION: PURBLEPLACE 0x01063892
void IEngineInterface::OnGainFocus() {}

bool IEngineInterface::UseDoubleClick()
{
    return false;
}

void IEngineInterface::GetStatusBarParts(unsigned int, unsigned int, unsigned int*) {}

// FUNCTION: PURBLEPLACE 0x010644ae
bool __stdcall ShowCONDifficultyDialog()
{
    Log(0x400000u, L"ShowCONDifficultyDialog()");
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[3];
    unsigned int results[3];
    buttons[0].nButtonID = -1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(215);
    buttons[1].nButtonID = -2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(216);
    buttons[2].nButtonID = -3;
    buttons[2].pszButtonText = MAKEINTRESOURCEW(217);
    config.pButtons = buttons;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(213);
    config.pszMainInstruction = MAKEINTRESOURCEW(214);
    config.pszFooter = MAKEINTRESOURCEW(219);
    config.cButtons = 3;
    config.nDefaultButton = 1145;
    results[0] = 1145;
    results[1] = 1146;
    results[2] = 1147;
    int result = DialogHelper::ShowDialog(&config, Engine_IsMediaCenter() ? 233 : 224, results, 4, 0x4a1, 0) - 1145;
    if (result)
    {
        int choice = result - 1;
        if (choice)
        {
            if (choice == 1)
                g_pConcentrationGame->SetDifficulty(2);
            else
                return false;
        }
        else
        {
            g_pConcentrationGame->SetDifficulty(1);
        }
    }
    else
    {
        g_pConcentrationGame->SetDifficulty(0);
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01064872
int __stdcall CONOptionsDialog::OnNewCONDifficulty(int difficulty)
{
    int result = 0;
    g_pConcentrationGame->SetDifficulty(difficulty);
    if (g_pPurblePlaceManager->state == 3)
    {
        if (g_pConcentrationGame->GetHasGameStarted() == true)
        {
            result = 1;
        }
        else
        {
            g_pConcentrationGame->OnUserEndedGame();
            g_pConcentrationGame->board->InitGame(true);
            g_pConcentrationGame->board->InitUI(true, g_pConcentrationGame->gameRoot);
            g_pConcentrationGame->SetState(1);
        }
    }
    return result;
}

// GLOBAL: PURBLEPLACE 0x010ba41c
HWND g_conDialog;
// GLOBAL: PURBLEPLACE 0x010ba420
HWND g_conTipsCheck;
// GLOBAL: PURBLEPLACE 0x010ba424
HWND g_conSoundCheck;
// GLOBAL: PURBLEPLACE 0x010ba428
HWND g_conAutoLoadCheck;
// GLOBAL: PURBLEPLACE 0x010ba43c
HWND g_conTimedCheck;
// GLOBAL: PURBLEPLACE 0x010ba438
int g_conDifficulty;

// FUNCTION: PURBLEPLACE 0x010648e8
int __stdcall CONOptionsDialog::ShowOverwriteDialog(HWND window)
{
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    TASKDIALOG_BUTTON buttons[2];
    unsigned int results[2];
    config.hwndParent = window;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(0xae);
    config.pszMainInstruction = MAKEINTRESOURCEW(0x8e);
    buttons[0].nButtonID = 1;
    buttons[0].pszButtonText = MAKEINTRESOURCEW(0x8b);
    buttons[1].nButtonID = 2;
    buttons[1].pszButtonText = MAKEINTRESOURCEW(0x8c);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = 1;
    results[0] = 1;
    results[1] = 2;
    int result;
    if (Engine_IsMediaCenter())
        result = DialogHelper::ShowDialog(&config, 0xef, results, 2, 0x4a1, 0);
    else
        result = DialogHelper::ShowDialog(&config, 0x88, results, 2, 0, 0);
    if (result == 1)
        return 1109;
    if (result == 2)
        return 1110;
    return result;
}

// FUNCTION: PURBLEPLACE 0x01064998
int __stdcall CONOptionsDialog::GetCONDifficulty()
{
    if (SendMessageW(g_conBeginnerRadio, BM_GETCHECK, 0, 0))
        return 0;
    if (SendMessageW(g_conIntermediateRadio, BM_GETCHECK, 0, 0))
        return 1;
    return SendMessageW(g_conExpertRadio, BM_GETCHECK, 0, 0) != 0 ? 2 : 0;
}

// FUNCTION: PURBLEPLACE 0x010649e7
void __stdcall CONOptionsDialog::SetCONDifficulty(int difficulty)
{
    SendMessageW(g_conBeginnerRadio, BM_SETCHECK, 0, 0);
    SendMessageW(g_conIntermediateRadio, BM_SETCHECK, 0, 0);
    SendMessageW(g_conExpertRadio, BM_SETCHECK, 0, 0);
    switch (difficulty)
    {
    case 0:
        SendMessageW(g_conBeginnerRadio, BM_SETCHECK, 1, 0);
        break;
    case 1:
        SendMessageW(g_conIntermediateRadio, BM_SETCHECK, 1, 0);
        break;
    case 2:
        SendMessageW(g_conExpertRadio, BM_SETCHECK, 1, 0);
        break;
    }
}

// GLOBAL: PURBLEPLACE 0x010b9858
unsigned int m_uiCurrEntry;

// FUNCTION: PURBLEPLACE 0x01064a55
void __stdcall CONOptionsDialog::OnDialogInit(HWND window)
{
    DialogHelper::CenterDialog(window);
    g_conDialog = window;
    g_conTipsCheck = GetDlgItem(window, 1015);
    g_conSoundCheck = GetDlgItem(window, 1016);
    g_conAutoLoadCheck = GetDlgItem(window, 1020);
    g_conTimedCheck = GetDlgItem(window, 1022);
    g_conBeginnerRadio = GetDlgItem(window, 1153);
    g_conIntermediateRadio = GetDlgItem(window, 1154);
    g_conExpertRadio = GetDlgItem(window, 1155);
    SetCONDifficulty(g_conDifficulty);
    SendMessageW(g_conTipsCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->showTips, 0);
    if (!g_pAudio->GetDS())
        EnableWindow(g_conSoundCheck, 0);
    SendMessageW(g_conSoundCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->playSound, 0);
    SendMessageW(g_conAutoLoadCheck, BM_SETCHECK, g_pPurblePlaceManager->settings->autoLoad, 0);
    if (g_pConcentrationGame->general->timed)
        SendMessageW(g_conTimedCheck, BM_SETCHECK, 0, 0);
    else
        SendMessageW(g_conTimedCheck, BM_SETCHECK, 1, 0);
    if (g_conDifficulty == 0)
        EnableWindow(g_conTimedCheck, FALSE);
    else
        EnableWindow(g_conTimedCheck, TRUE);
}

// GLOBAL: PURBLEPLACE 0x010b97ec
HWND g_bapDialog;
// GLOBAL: PURBLEPLACE 0x010b97f0
HWND g_bapTipsCheck;
// GLOBAL: PURBLEPLACE 0x010b97f4
HWND g_bapSoundCheck;
// GLOBAL: PURBLEPLACE 0x010b97f8
HWND g_bapAutoLoadCheck;
// GLOBAL: PURBLEPLACE 0x010b9808
int g_bapDifficulty;

// FUNCTION: PURBLEPLACE 0x01064b85
int __stdcall CONOptionsDialog::OnOkButton()
{
    int result = 0;
    g_pPurblePlaceManager->settings->showTips = SendMessageW(g_conTipsCheck, BM_GETCHECK, 0, 0) != 0;
    g_pPurblePlaceManager->settings->SetUserOptionPlaySound(SendMessageW(g_conSoundCheck, BM_GETCHECK, 0, 0) != 0);
    if (g_pPurblePlaceManager->settings->soundEnabled == true)
        g_pAudio->SetMasterVolume(100);
    else
        g_pAudio->SetMasterVolume(0);
    g_pPurblePlaceManager->settings->autoLoad = SendMessageW(g_conAutoLoadCheck, BM_GETCHECK, 0, 0) != 0;
    int difficulty = CONOptionsDialog::GetCONDifficulty();
    bool timed = false;
    if (!SendMessageW(g_conTimedCheck, BM_GETCHECK, 0, 0))
        timed = true;
    if (difficulty != g_conDifficulty || timed != g_pConcentrationGame->general->timed)
    {
        g_pConcentrationGame->general->timed = timed;
        result = CONOptionsDialog::OnNewCONDifficulty(difficulty);
    }
    return result;
}

// FUNCTION: PURBLEPLACE 0x01064c61
void __stdcall CONOptionsDialog::OnCommand(HWND window, int id, HWND control, unsigned int notification)
{
    switch (id)
    {
    case IDOK:
        DialogHelper::DismissDialog(window, OnOkButton());
        break;
    case IDCANCEL:
        DialogHelper::DismissDialog(window, id - IDCANCEL);
        break;
    case 1153:
    case 1154:
    case 1155:
    {
        bool mediaCenter = Engine_IsMediaCenter();
        if ((mediaCenter && (notification == BN_HILITE || notification == BN_CLICKED)) ||
            (!mediaCenter && notification == BN_SETFOCUS))
        {
            if (!mediaCenter || SendMessageW(control, BM_GETCHECK, 0, 0))
                EnableWindow(g_conTimedCheck, id != 1153);
        }
        break;
    }
    }
}

// FUNCTION: PURBLEPLACE 0x01064ceb
INT_PTR CALLBACK CONOptionsDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM param)
{
    HWND lParam = reinterpret_cast<HWND>(param);
    switch (message)
    {
    case WM_INITDIALOG:
        CONOptionsDialog::OnDialogInit(window);
        break;
    case WM_COMMAND:
        CONOptionsDialog::OnCommand(window, static_cast<int>(static_cast<unsigned short>(wParam)), lParam,
                                    HIWORD(wParam));
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: PURBLEPLACE 0x01064d29
void __stdcall CONOptionsDialog::Show()
{
    GameAudio::StopAllSounds();
    g_pConcentrationGame->board->ForceSneakHide();
    int difficulty = g_pConcentrationGame->GetDifficulty();
    g_conDifficulty = difficulty;
    int dialogId = Engine_IsMediaCenter() ? 0xEB : 0x8E;
    if (DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(dialogId), g_hWnd, CONOptionsDialogProc, 1153, true, 0x49F, 0))
    {
        if (CONOptionsDialog::ShowOverwriteDialog(g_hWnd) == 0x455)
        {
            g_pConcentrationGame->OnUserEndedGame();
            g_pConcentrationGame->board->InitGame(true);
            g_pConcentrationGame->board->InitUI(true, g_pConcentrationGame->gameRoot);
            g_pConcentrationGame->SetState(1);
        }
    }
}

__declspec(noinline) int __stdcall SharedDialogs::CorruptSaveDialog::Show()
{
    return DialogHelper::ShowMessageBox(0x1784u, 0x1785u, 1u, MAKEINTRESOURCEW(0xffff), 0, 0, true);
}
