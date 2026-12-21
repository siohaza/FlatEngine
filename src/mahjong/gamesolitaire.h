#pragma once
#include "../purbleplace/state.h"
#include "solitaireoptions.h"
#include "gamestats.h"
#include "../purbleplace/widgets.h"
#include "../purbleplace/audio.h"
#include "../runtime/oberlib/str.h"
#include <wchar.h>

#ifdef PlaySound
#undef PlaySound
#endif

class NodeBase;
class SerialXML;
class XmlNode;
class TileGrid;
class TileSolver;
class UISolitaireCanvas;
class Event;

enum ESoundId
{
    SoundUnknown = 0
};
enum ETileAppearance
{
    TileAppearanceDefault = 0
};
enum EBackgroundAppearance
{
    BackgroundAppearanceDefault = 0
};
enum ESolitaireState
{
    SolitaireStateDefault = 0
};

class GameSolitaire : public IEventListener
{
  public:
    GameSolitaire();
    virtual ~GameSolitaire();
    virtual void HandleEvent(Event* event);

    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    bool CanUndo();
    void CreateScene();
    void PlaySound(ESoundId sound);
    void SetSoundEnabled(bool enabled);
    void SetTileAppearance(ETileAppearance appearance);
    void SetBackgroundAppearance(EBackgroundAppearance appearance);
    void ShowTip(Str tip);
    void SetShowTips(bool show);
    void HideCurrentTip();
    void StopAllAnimations(bool stop);
    void SetAnimationsEnabled(bool enabled);
    void SetUserOptionSoundEnabled(bool enabled);
    void SetUserOptionAnimationsEnabled(bool enabled);
    bool RemoveSaveFile();
    bool SaveFileExists(const wchar_t* fileName, unsigned long csidl);
    bool StatsFileExists();
    bool OptionsFileExists();
    void ScoreGame();
    void EndGame(bool showDialog);
    void SetSolitaireState(ESolitaireState state);
    bool Init(const XmlNode* node);
    void Update(float elapsed);
    bool LoadGame();
    void SaveGame();
    void SaveStats();
    void SaveOptions();
    bool RestartGame(bool newLayout, bool recreateGrid, bool findMatches, bool resumeSavedGame);
    void ShowLoadGame();
    bool LoadStats();
    bool LoadOptions();
    void SetSolitaireStateFromOptions();

    static GameSolitaire* G;

    bool m_initialGame;
    unsigned int m_state;
    NodeBase* m_scene;
    TileGrid* m_tileGrid;
    TileSolver* m_solver;
    SerialXML* m_xml;
    UISolitaireCanvas* m_canvas;
    Audio m_audio;
    SolitaireOptions m_options;
    GameStats m_stats;
    unsigned int m_layoutIndex;
    bool m_restartRequested;
    Array<int>* m_seedBins[6];
    bool m_uiReady;
    bool m_resumedDefaultSave;

  private:
    void freeGameRes(bool freeScene);
    void LoadSeedBins();
};
