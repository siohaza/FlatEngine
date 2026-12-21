#pragma once
#include <windows.h>

namespace ChangeAppearanceDialog
{
void __stdcall Show();
}

class UIDialogs
{
  public:
    static int __stdcall GetIntFromEditControl(HWND window, unsigned short control);
    static bool __stdcall ValidateOptions(HWND window);
    static void __stdcall UpdateStatsDlg(HWND window, HWND control);
    static void __stdcall StartAboutDialog();
    static void __stdcall StartNewGameDialog();
    static int __stdcall ChangesWillStartNewGameDialog(HWND window);
    static void __stdcall StartExitGameDialog(HWND window, bool inProgress);
    static void __stdcall StartResetStatsDialog(HWND window);
    static void __stdcall StartLoadBoardDialog(HWND window);
    static int ChooseDifficulty(HWND owner, HMODULE language);
    static void __stdcall StartChooseDifficultyDialog();
    static void __stdcall OnLoseCommand(HWND window, int id, HWND control, unsigned int notification);
    static INT_PTR CALLBACK LoseDlgProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static void __stdcall StartLoseDialog();
    static void __stdcall OnWinCommand(HWND window, int id, HWND control, unsigned int notification);
    static INT_PTR CALLBACK WinDlgProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static void __stdcall StartWinDialog();
    static void __stdcall OnOptionCommand(HWND window, int id, HWND control, unsigned int notification);
    static INT_PTR CALLBACK OptionDlgProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static void __stdcall StartOptionDialog();
    static void __stdcall StartChangeAppearanceDialog();
    static void __stdcall OnStatisticsCommand(HWND window, int id, HWND control, unsigned int notification);
    static INT_PTR CALLBACK StatsDlgProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static void __stdcall StartStatsDialog();

    static bool LoadOldBoard;
    static bool ResetGameStats;
    static bool CancelClose;
    static bool SaveOnExit;
};
