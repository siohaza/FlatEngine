#pragma once

#include "str.h"

class XmlNode;

struct GamePrefs
{
    GamePrefs();

    bool m_playAsWhite;
    bool m_animationsActive;
    bool m_soundActive;
    bool m_playAnimations;
    bool m_playSound;
    bool m_showTips;
    bool m_autoContinueSavedGame;
    bool m_autoSaveGame;
    bool m_showLastMove;
    bool m_showValidMoves;
    bool m_autoRotateBoard;
    bool m_returnToNeutral;
    int m_difficulty;
    int m_rendering;
    int m_last3DRendering;
    bool m_randomizeStyles;
    int m_pieceStyle;
    int m_boardStyle;
    int m_windowX;
    int m_windowY;
    int m_width;
    int m_height;
    bool m_windowMaximized;
    bool m_tipHowToPlay;
    bool m_tipRotationFeature;
    bool m_displayRefWarning;
};

struct GameInfo
{
    enum StatisticRow
    {
        GamesPlayed,
        GamesWon,
        GamesDrawn,
        LongestWinStreak,
        LongestDrawnStreak,
        LongestLossStreak,
        CurrentWinStreak,
        CurrentDrawnStreak,
        CurrentLossStreak
    };

    GameInfo();

    int m_statistics[9][10];
    bool m_computerResultPending;
    bool m_whiteHuman;
    bool m_blackHuman;
    int m_gameResult;
    int m_difficulty;
    int m_whiteKeyExtraInfo;
    int m_blackKeyExtraInfo;
};

class Prefs
{
  public:
    Prefs();
    void DumpPrefs(GamePrefs prefs, GameInfo info);
    bool LoadPrefs(GamePrefs* prefs, GameInfo* info);

  private:
    void AddBoolNode(XmlNode* parent, const Str& name, bool value);
    void AddIntNode(XmlNode* parent, const Str& name, int value);
};
