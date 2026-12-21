#pragma once
#include <windows.h>
#include <time.h>
#ifdef MAHJONG_TARGET
#include "../../mahjong/gamestat.h"
#else
#include "../../minesweeper/gamestat.h"
#endif

namespace BoardWindow
{
inline INT_PTR CALLBACK RoundDialog(HWND, UINT, WPARAM, LPARAM);

struct Record : GameStat
{
    bool fastest;

    Record() : fastest(false) {}
    __time64_t Timestamp(int rank)
    {
#ifdef MAHJONG_TARGET
        return GetHighScore(rank)->date;
#else
        return GetHighScore(rank)->time;
#endif
    }

    void FormatDate(int rank, wchar_t* text, int capacity)
    {
        __time64_t stamp = Timestamp(rank);
        struct tm local = {};
        text[0] = 0;
        if (_localtime64_s(&local, &stamp))
            return;
        SYSTEMTIME date = {};
        date.wYear = local.tm_year + 1900;
        date.wMonth = local.tm_mon + 1;
        date.wDay = local.tm_mday;
        GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &date, 0, text, capacity);
    }

    int Percent() const
    {
        return gamesPlayed ? static_cast<int>(100.0 * gamesWon / gamesPlayed) : 0;
    }
};

class Statistics
{
#ifdef MAHJONG_TARGET
    enum
    {
        Count = 6,
        Dialog = 108,
        List = 1063,
        ResetButton = 1024
    };
#else
    enum
    {
        Count = 3,
        Dialog = 101,
        List = 1018,
        ResetButton = 1001
    };
#endif
    struct Stored
    {
        int played, won, low, high, average;
        int winning, losing, streak, lastWin;
        int scores[5];
        float seconds[5];
        DWORD dateLow[5], dateHigh[5];
    };
    Record records[Count];
    Record custom;
    HKEY key;
    HMODULE language;
    int active;

    void Save(int index)
    {
        if (!key || index < 0 || index >= Count)
            return;
        Record& record = records[index];
        Stored data = {};
        data.played = record.gamesPlayed;
        data.won = record.gamesWon;
        data.low = record.lowestScore;
        data.high = record.highestScore;
        data.average = record.averageScore;
#ifndef MAHJONG_TARGET
        data.winning = record.longestWinStreak;
        data.losing = record.longestLoseStreak;
        data.streak = record.currentStreak;
        data.lastWin = record.currentStreakTypeIsWin;
#endif
        for (int i = 0; i < 5; ++i)
        {
            HighScore* entry = record.GetHighScore(i);
            data.scores[i] = entry->score;
#ifdef MAHJONG_TARGET
            data.seconds[i] = entry->time;
#endif
            ULARGE_INTEGER date;
            date.QuadPart = record.Timestamp(i);
            data.dateLow[i] = date.LowPart;
            data.dateHigh[i] = date.HighPart;
        }
        wchar_t name[] = L"Board0";
        name[5] += index;
        RegSetValueExW(key, name, 0, REG_BINARY, reinterpret_cast<const BYTE*>(&data), sizeof data);
    }

    void Read(int index)
    {
        wchar_t name[] = L"Board0";
        name[5] += index;
        Stored data = {};
        DWORD type = 0, size = sizeof data;
        if (RegQueryValueExW(key, name, 0, &type, reinterpret_cast<BYTE*>(&data), &size) != ERROR_SUCCESS ||
            type != REG_BINARY || size != sizeof data || data.played < 0 || data.played >= INT_MAX || data.won < 0 ||
            data.won > data.played || data.streak < 0 || data.streak > data.played)
            return;
        for (int i = 0; i < 5; ++i)
            if (data.dateHigh[i] > 70 || !(data.seconds[i] >= 0 && data.seconds[i] < 2147483647.0))
                return;
        Record& record = records[index];
        record.gamesPlayed = data.played;
        record.gamesWon = data.won;
        record.lowestScore = data.low;
        record.highestScore = data.high;
        record.averageScore = data.average;
#ifndef MAHJONG_TARGET
        record.longestWinStreak = data.winning;
        record.longestLoseStreak = data.losing;
        record.currentStreak = data.streak;
        record.currentStreakTypeIsWin = data.lastWin != 0;
#endif
        for (int i = 0; i < 5; ++i)
        {
            HighScore* entry = record.GetHighScore(i);
            entry->score = data.scores[i];
            ULARGE_INTEGER date;
            date.LowPart = data.dateLow[i];
            date.HighPart = data.dateHigh[i];
#ifdef MAHJONG_TARGET
            entry->date = date.QuadPart;
            entry->time = data.seconds[i];
#else
            entry->time = date.QuadPart;
#endif
        }
    }

    static void Number(HWND hwnd, int control, const wchar_t* format, int value)
    {
        wchar_t text[96];
        swprintf_s(text, 96, format, value);
        SetDlgItemTextW(hwnd, control, text);
    }

    void Refresh(HWND hwnd)
    {
        int index = static_cast<int>(SendDlgItemMessageW(hwnd, List, LB_GETCURSEL, 0, 0));
        if (index < 0 || index >= Count)
            return;
        Record& record = records[index];
#ifdef MAHJONG_TARGET
        Number(hwnd, 1064, L"Games played: %d", record.gamesPlayed);
        Number(hwnd, 1065, L"Games won: %d", record.gamesWon);
        Number(hwnd, 1066, L"Percentage: %d%%", record.Percent());
#else
        Number(hwnd, 1053, L"Games played: %d", record.gamesPlayed);
        Number(hwnd, 1054, L"Games won: %d", record.gamesWon);
        Number(hwnd, 1056, L"Win percentage: %d%%", record.Percent());
        Number(hwnd, 1048, L"Longest winning streak: %d", record.longestWinStreak);
        Number(hwnd, 1050, L"Longest losing streak: %d", record.longestLoseStreak);
        Number(hwnd, 1052, record.currentStreakTypeIsWin ? L"Current streak: %d wins" : L"Current streak: %d losses",
               record.currentStreak);
#endif
        for (int i = 0; i < 5; ++i)
        {
            const bool ranked = i < record.gamesWon;
            HighScore* entry = record.GetHighScore(i);
            wchar_t date[64] = {};
            if (ranked)
                record.FormatDate(i, date, 64);
            Number(hwnd, i == 4 ? 1045 : 1037 + i, ranked ? L"%d" : L"", entry->score);
            SetDlgItemTextW(hwnd, i == 4 ? 1046 : 1041 + i, date);
#ifdef MAHJONG_TARGET
            Number(hwnd, 1047 + i, ranked ? L"%d" : L"", static_cast<int>(entry->time));
#endif
        }
    }

    static INT_PTR CALLBACK Procedure(HWND hwnd, UINT msg, WPARAM command, LPARAM param)
    {
        if (msg == WM_INITDIALOG)
        {
            Statistics* stats = reinterpret_cast<Statistics*>(param);
            SetWindowLongPtrW(hwnd, DWLP_USER, param);
#ifdef MAHJONG_TARGET
            static const wchar_t* names[] = {L"Turtle", L"Dragon", L"Cat", L"Fortress", L"Crab", L"Spider"};
#else
            static const wchar_t* names[] = {L"Beginner", L"Intermediate", L"Advanced"};
            SetWindowTextW(hwnd, L"Minesweeper Statistics");
#endif
            for (int i = 0; i < Count; ++i)
                SendDlgItemMessageW(hwnd, List, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(names[i]));
            SendDlgItemMessageW(hwnd, List, LB_SETCURSEL, stats->active, 0);
            stats->Refresh(hwnd);
            return TRUE;
        }
        if (msg != WM_COMMAND)
            return FALSE;
        Statistics* stats = reinterpret_cast<Statistics*>(GetWindowLongPtrW(hwnd, DWLP_USER));
        if (LOWORD(command) == IDCANCEL)
            EndDialog(hwnd, IDCANCEL);
        else if (LOWORD(command) == List && HIWORD(command) == LBN_SELCHANGE)
            stats->Refresh(hwnd);
        else if (LOWORD(command) == ResetButton)
        {
            if (DialogBoxParamW(stats->language, MAKEINTRESOURCEW(503), hwnd, RoundDialog, 0) == IDOK)
            {
                for (int i = 0; i < Count; ++i)
                {
                    stats->records[i].Reset(true);
                    stats->Save(i);
                }
                stats->Refresh(hwnd);
            }
        }
        else
            return FALSE;
        return TRUE;
    }

  public:
    Statistics() : key(0), language(0), active(0) {}
    ~Statistics()
    {
        if (key)
            RegCloseKey(key);
    }

    void Open(const wchar_t* path)
    {
        if (RegCreateKeyExW(HKEY_CURRENT_USER, path, 0, 0, 0, KEY_QUERY_VALUE | KEY_SET_VALUE, 0, &key, 0) ==
            ERROR_SUCCESS)
            for (int i = 0; i < Count; ++i)
                Read(i);
    }

    Record& Finish(int index, bool won, int score, float seconds)
    {
        Record& record = index >= 0 && index < Count ? records[index] : custom;
#ifdef MAHJONG_TARGET
        record.AddNewGameScore(score, seconds, won);
#else
        int previous = record.GetHighScore(0)->score;
        record.AddNewGameScore(static_cast<int>(seconds), won);
        record.fastest = won && previous != record.GetHighScore(0)->score;
#endif
        Save(index);
        return record;
    }

    void Show(HWND owner, HMODULE strings, int index)
    {
        language = strings;
        active = index >= 0 && index < Count ? index : 0;
        DialogBoxParamW(language, MAKEINTRESOURCEW(Dialog), owner, Procedure, reinterpret_cast<LPARAM>(this));
    }
};
}
