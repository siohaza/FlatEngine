#pragma once
#include <windows.h>

#include "statistics.h"

namespace BoardWindow
{
struct Result
{
    Record& record;
    int seconds, score;
    bool won;
    const wchar_t* layout;
    bool custom;

    static void Number(HWND hwnd, int id, const wchar_t* format, int value)
    {
        wchar_t text[96];
        swprintf_s(text, 96, format, value);
        SetDlgItemTextW(hwnd, id, text);
    }

    void Populate(HWND hwnd)
    {
        if (custom)
        {
            int first = won ? 1020 : 1028;
            for (int id = first; id < first + 6; ++id)
            {
                ShowWindow(GetDlgItem(hwnd, id), SW_HIDE);
                SetDlgItemTextW(hwnd, id, L"");
            }
            HWND message = won ? GetDlgItem(hwnd, 1047) : GetWindow(GetDlgItem(hwnd, 1031), GW_HWNDPREV);
            RECT area;
            GetClientRect(hwnd, &area);
            RECT buttons;
            GetWindowRect(GetDlgItem(hwnd, won ? 1027 : 1004), &buttons);
            POINT top = {buttons.left, buttons.top};
            ScreenToClient(hwnd, &top);
            SetWindowLongW(message, GWL_STYLE, GetWindowLongW(message, GWL_STYLE) | SS_CENTER | SS_CENTERIMAGE);
            MoveWindow(message, 0, 0, area.right, top.y, TRUE);
            return;
        }

        bool mahjong = layout != 0;
        if (mahjong)
        {
            SetDlgItemTextW(hwnd, 1070, layout);
            if (!won)
            {
                SetWindowTextW(hwnd, L"Game Lost");
                SetDlgItemTextW(hwnd, 1069, L"Sorry, you lost this game. Better luck next time!");
            }
            Number(hwnd, 1044, L"Points: %d", score);
            Number(hwnd, 1045, L"Time: %d", seconds);
        }
        else
        {
            Number(hwnd, won ? 1020 : 1031, !won && seconds == 1 ? L"Time: %d second" : L"Time: %d seconds", seconds);
            if (won && record.fastest)
                ShowWindow(GetDlgItem(hwnd, 1046), SW_SHOW);
        }
        int best = mahjong ? 1048 : won ? 1021 : 1032;
        int date = mahjong ? 1049 : won ? 1025 : 1033;
        int high = record.GetHighScore(0)->score;
        if (high != (mahjong ? -1000000000 : 0))
        {
            const wchar_t* format = !won && high == 1 ? L"Best time: %d second" : L"Best time: %d seconds";
            Number(hwnd, best, mahjong ? L"High score: %d" : format, high);
            wchar_t formatted[64] = {}, text[96];
            if (mahjong)
                record.FormatDate(0, formatted, 64);
            else
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, 0, 0, formatted, 64);
            swprintf_s(text, 96, L"Date: %s", formatted);
            SetDlgItemTextW(hwnd, date, text);
        }
        else
        {
            ShowWindow(GetDlgItem(hwnd, best), SW_HIDE);
            ShowWindow(GetDlgItem(hwnd, date), SW_HIDE);
        }
        int games = mahjong ? 1050 : won ? 1022 : 1028;
        Number(hwnd, games, L"Games played: %d", record.gamesPlayed);
        Number(hwnd, games + 1, L"Games won: %d", record.gamesWon);
        Number(hwnd, games + 2, mahjong ? L"Win percentage: %d%%" : L"Percentage: %d%%", record.Percent());
    }
};

inline INT_PTR CALLBACK RoundDialog(HWND hwnd, UINT msg, WPARAM key, LPARAM param)
{
    if (msg == WM_INITDIALOG)
    {
        if (param)
            reinterpret_cast<Result*>(param)->Populate(hwnd);
        return TRUE;
    }
    if (msg != WM_COMMAND || HIWORD(key) != BN_CLICKED)
        return FALSE;
    EndDialog(hwnd, LOWORD(key));
    return TRUE;
}
}
