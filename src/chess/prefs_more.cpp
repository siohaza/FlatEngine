#include "prefs.h"
#include "xmlnode.h"
#include "dxut.h"
#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <wchar.h>

extern int g_defaultWidth;
extern int g_defaultHeight;

template <class T> Str __stdcall operator+(T lhs, const Str& rhs);

namespace
{
const wchar_t* const kEmpty = L"";
}

Prefs::Prefs() {}

// FUNCTION: CHESS 0x0105228c
void Prefs::AddBoolNode(XmlNode* parent, const Str& name, bool value)
{
    XmlNode* node = new XmlNode();
    Str text;
    text.Format(L"%s", value ? L"true" : L"false");
    node->SetNodeValue(text.text);
    node->SetNodeName(name.text);
    parent->InsertNode(node, 0xFFFFFFFF);
}

// FUNCTION: CHESS 0x01052323
void Prefs::AddIntNode(XmlNode* parent, const Str& name, int value)
{
    XmlNode* node = new XmlNode();
    Str text;
    text.Format(L"%d", value);
    node->SetNodeValue(text.text);
    node->SetNodeName(name.text);
    parent->InsertNode(node, 0xFFFFFFFF);
}

// FUNCTION: CHESS 0x010523a9
void Prefs::DumpPrefs(GamePrefs prefs, GameInfo info)
{
    Str basePath;
    Str tempPath;
    WCHAR pathBuffer[1030];
    if (SHGetFolderPathW(NULL, 0x801C, NULL, 0, pathBuffer) == S_OK)
    {
        basePath = pathBuffer;
        basePath += Str(0x74);
        if (!basePath.length)
            return;
        if (!CreateDirectoryW(basePath.text, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
            return;
        basePath += Str(0x75);
        if (!CreateDirectoryW(basePath.text, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
            return;
        basePath += L"\\";
    }
    else
    {
        basePath = kEmpty;
    }

    tempPath = basePath;
    tempPath += Str(0xC2);
    basePath += Str(DXUTGetOverrideMediaCenter() ? 0xFA : 0xC1);

    XmlNode root;
    root.SetNodeName(L"Prefs");
    AddBoolNode(&root, Str(L"PlayAsWhite"), prefs.m_playAsWhite);
    AddBoolNode(&root, Str(L"PlayAnimations"), prefs.m_playAnimations);
    AddBoolNode(&root, Str(L"PlaySound"), prefs.m_playSound);
    AddBoolNode(&root, Str(L"ShowTips"), prefs.m_showTips);
    AddBoolNode(&root, Str(L"AutoContinueSavedGame"), prefs.m_autoContinueSavedGame);
    AddBoolNode(&root, Str(L"AutoSaveGame"), prefs.m_autoSaveGame);
    AddBoolNode(&root, Str(L"ShowLastMove"), prefs.m_showLastMove);
    AddBoolNode(&root, Str(L"ShowValidMoves"), prefs.m_showValidMoves);
    AddBoolNode(&root, Str(L"AutoRotateBoard"), prefs.m_autoRotateBoard);
    AddBoolNode(&root, Str(L"ReturnToNeutral"), prefs.m_returnToNeutral);
    AddIntNode(&root, Str(L"Difficulty"), prefs.m_difficulty);
    AddIntNode(&root, Str(L"Rendering"), prefs.m_rendering);
    AddIntNode(&root, Str(L"RenderingLast3D"), prefs.m_last3DRendering);
    AddBoolNode(&root, Str(L"RandomizeStyles"), prefs.m_randomizeStyles);
    AddIntNode(&root, Str(L"PieceStyle"), prefs.m_pieceStyle);
    AddIntNode(&root, Str(L"BoardStyle"), prefs.m_boardStyle);
    AddIntNode(&root, Str(L"WindowX"), prefs.m_windowX);
    AddIntNode(&root, Str(L"WindowY"), prefs.m_windowY);
    AddIntNode(&root, Str(L"WindowWidth"), prefs.m_width);
    AddIntNode(&root, Str(L"WindowHeight"), prefs.m_height);

    WINDOWPLACEMENT placement;
    GetWindowPlacement(DXUTGetHWND(), &placement);
    bool maximized = true;
    if (!prefs.m_windowMaximized)
    {
        if (!IsIconic(DXUTGetHWND()) || (placement.flags & 2) == 0)
            maximized = false;
    }
    AddBoolNode(&root, Str(L"WindowMaximized"), maximized);
    AddBoolNode(&root, Str(L"TipHowToPlay"), prefs.m_tipHowToPlay);
    AddBoolNode(&root, Str(L"TipRotationFeature"), prefs.m_tipRotationFeature);
    AddBoolNode(&root, Str(L"DisplayRefWarning"), prefs.m_displayRefWarning);

    for (int i = 0; i < 10; ++i)
    {
        Str indexText;
        indexText.Format(L"%d", i);
        AddIntNode(&root, operator+ <const wchar_t*>(L"GamesPlayed", indexText),
                   info.m_statistics[GameInfo::GamesPlayed][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"GamesWon", indexText), info.m_statistics[GameInfo::GamesWon][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"GamesDrawn", indexText),
                   info.m_statistics[GameInfo::GamesDrawn][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"LongestWinStreak", indexText),
                   info.m_statistics[GameInfo::LongestWinStreak][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"LongestLossStreak", indexText),
                   info.m_statistics[GameInfo::LongestLossStreak][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"LongestDrawnStreak", indexText),
                   info.m_statistics[GameInfo::LongestDrawnStreak][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"CurrentWinStreak", indexText),
                   info.m_statistics[GameInfo::CurrentWinStreak][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"CurrentDrawnStreak", indexText),
                   info.m_statistics[GameInfo::CurrentDrawnStreak][i]);
        AddIntNode(&root, operator+ <const wchar_t*>(L"CurrentLossStreak", indexText),
                   info.m_statistics[GameInfo::CurrentLossStreak][i]);
    }

    FILE* stream = 0;
    _wfopen_s(&stream, tempPath.text, L"w");
    if (stream)
    {
        wchar_t* text = 0;
        unsigned int length = 0;
        root.PrintToString(&text, &length);
        bool error = false;
        if (text)
        {
            for (unsigned int i = 0; i < length; ++i)
            {
                wchar_t ch = text[i];
                if (!ch)
                    break;
                if (fputwc(ch, stream) == WEOF)
                    error = true;
                if (error)
                    break;
            }
        }
        else
        {
            error = true;
        }
        fclose(stream);
        operator delete(text);
        text = 0;
        if (error)
        {
            DeleteFileW(tempPath.text);
        }
        else
        {
            DeleteFileW(basePath.text);
            MoveFileW(tempPath.text, basePath.text);
        }
    }
}

// FUNCTION: CHESS 0x01052edf
bool Prefs::LoadPrefs(GamePrefs* prefs, GameInfo* info)
{
    GamePrefs loadedPrefs;
    GameInfo loadedInfo;
    Str basePath;
    Str tempPath;
    WCHAR pathBuffer[1030];
    if (SHGetFolderPathW(NULL, 0x801C, NULL, 0, pathBuffer) == S_OK)
    {
        basePath = pathBuffer;
        basePath += Str(0x74);
        basePath += Str(0x75);
        basePath += L"\\";
    }
    else
    {
        basePath = kEmpty;
    }
    tempPath = basePath;
    tempPath += Str(0xC2);
    basePath += Str(DXUTGetOverrideMediaCenter() ? 0xFA : 0xC1);

    FILE* stream = 0;
    _wfopen_s(&stream, basePath.text, L"r");
    if (!stream)
    {
        _wfopen_s(&stream, tempPath.text, L"r");
        if (!stream)
        {
            if (DXUTGetOverrideMediaCenter())
                prefs->m_showTips = false;
            return false;
        }
    }

    Str content(L"");
    wint_t ch = fgetwc(stream);
    while (ch != WEOF)
    {
        Str piece;
        piece.Format(L"%c", static_cast<unsigned int>(ch));
        content += piece;
        ch = fgetwc(stream);
    }
    fclose(stream);

    XmlNode root;
    if (!root.LoadXml(content.text, content.length + 1))
        return false;

    loadedPrefs.m_playAsWhite = root.GetXmlBool(L"/PlayAsWhite", true);
    loadedPrefs.m_playAnimations = root.GetXmlBool(L"/PlayAnimations", true);
    loadedPrefs.m_playSound = root.GetXmlBool(L"/PlaySound", true);
    loadedPrefs.m_showTips = root.GetXmlBool(L"/ShowTips", true);
    loadedPrefs.m_autoContinueSavedGame = root.GetXmlBool(L"/AutoContinueSavedGame", false);
    loadedPrefs.m_autoSaveGame = root.GetXmlBool(L"/AutoSaveGame", false);
    loadedPrefs.m_showLastMove = root.GetXmlBool(L"/ShowLastMove", true);
    loadedPrefs.m_showValidMoves = root.GetXmlBool(L"/ShowValidMoves", true);
    loadedPrefs.m_autoRotateBoard = root.GetXmlBool(L"/AutoRotateBoard", true);
    loadedPrefs.m_returnToNeutral = root.GetXmlBool(L"/ReturnToNeutral", true);
    loadedPrefs.m_difficulty = root.GetXmlInt(L"/Difficulty", -1);
    loadedPrefs.m_rendering = root.GetXmlInt(L"/Rendering", 4);
    loadedPrefs.m_last3DRendering = root.GetXmlInt(L"/RenderingLast3D", 4);
    loadedPrefs.m_randomizeStyles = root.GetXmlBool(L"/RandomizeStyles", false);
    loadedPrefs.m_pieceStyle = root.GetXmlInt(L"/PieceStyle", 1);
    loadedPrefs.m_boardStyle = root.GetXmlInt(L"/BoardStyle", 1);
    loadedPrefs.m_windowX = root.GetXmlInt(L"/WindowX", 0x80000000);
    loadedPrefs.m_windowY = root.GetXmlInt(L"/WindowY", 0x80000000);
    loadedPrefs.m_width = root.GetXmlInt(L"/WindowWidth", g_defaultWidth);
    loadedPrefs.m_height = root.GetXmlInt(L"/WindowHeight", g_defaultHeight);
    loadedPrefs.m_windowMaximized = root.GetXmlBool(L"/WindowMaximized", false);
    loadedPrefs.m_tipHowToPlay = root.GetXmlBool(L"/TipHowToPlay", false);
    loadedPrefs.m_tipRotationFeature = root.GetXmlBool(L"/TipRotationFeature", false);
    loadedPrefs.m_displayRefWarning = root.GetXmlBool(L"/DisplayRefWarning", true);

    for (int i = 0; i < 10; ++i)
    {
        Str indexText;
        indexText.Format(L"%d", i);
        Str path = operator+ <const wchar_t*>(L"/GamesPlayed", indexText);
        loadedInfo.m_statistics[GameInfo::GamesPlayed][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/GamesWon", indexText);
        loadedInfo.m_statistics[GameInfo::GamesWon][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/GamesDrawn", indexText);
        loadedInfo.m_statistics[GameInfo::GamesDrawn][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/LongestWinStreak", indexText);
        loadedInfo.m_statistics[GameInfo::LongestWinStreak][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/LongestLossStreak", indexText);
        loadedInfo.m_statistics[GameInfo::LongestLossStreak][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/LongestDrawnStreak", indexText);
        loadedInfo.m_statistics[GameInfo::LongestDrawnStreak][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/CurrentWinStreak", indexText);
        loadedInfo.m_statistics[GameInfo::CurrentWinStreak][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/CurrentDrawnStreak", indexText);
        loadedInfo.m_statistics[GameInfo::CurrentDrawnStreak][i] = root.GetXmlInt(path.text, 0);
        path = operator+ <const wchar_t*>(L"/CurrentLossStreak", indexText);
        loadedInfo.m_statistics[GameInfo::CurrentLossStreak][i] = root.GetXmlInt(path.text, 0);
    }

    *prefs = loadedPrefs;
    *info = loadedInfo;
    return true;
}
