#include "prefs.h"

int g_defaultWidth = 800;
GamePrefs g_Prefs;
GameInfo g_GameInfo;
int g_defaultHeight = 496;

// FUNCTION: CHESS 0x0104925a
GamePrefs::GamePrefs()
{
    m_difficulty = -1;
    m_rendering = 4;
    m_last3DRendering = 4;
    m_playAsWhite = true;
    m_animationsActive = true;
    m_soundActive = true;
    m_playAnimations = true;
    m_playSound = true;
    m_showTips = true;
    m_showLastMove = true;
    m_showValidMoves = true;
    m_autoRotateBoard = true;
    m_returnToNeutral = true;
    m_pieceStyle = 1;
    m_boardStyle = 1;
    m_autoContinueSavedGame = false;
    m_autoSaveGame = false;
    m_randomizeStyles = false;
    m_windowX = 0x80000000;
    m_windowY = 0x80000000;
    m_width = g_defaultWidth;
    m_displayRefWarning = true;
    m_height = g_defaultHeight;
    m_windowMaximized = false;
    m_tipHowToPlay = false;
    m_tipRotationFeature = false;
}

// FUNCTION: CHESS 0x010492ca
GameInfo::GameInfo()
{
    m_computerResultPending = true;
    m_whiteHuman = true;
    m_blackHuman = true;
    m_gameResult = 0;
    m_difficulty = 2;
    m_whiteKeyExtraInfo = 0;
    m_blackKeyExtraInfo = 0;
    for (int i = 0; i < 10; ++i)
    {
        m_statistics[GameInfo::GamesPlayed][i] = 0;
        m_statistics[GameInfo::GamesWon][i] = 0;
        m_statistics[GameInfo::GamesDrawn][i] = 0;
        m_statistics[GameInfo::LongestWinStreak][i] = 0;
        m_statistics[GameInfo::LongestLossStreak][i] = 0;
        m_statistics[GameInfo::LongestDrawnStreak][i] = 0;
        m_statistics[GameInfo::CurrentWinStreak][i] = 0;
        m_statistics[GameInfo::CurrentDrawnStreak][i] = 0;
        m_statistics[GameInfo::CurrentLossStreak][i] = 0;
    }
}
