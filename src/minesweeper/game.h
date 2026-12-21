#pragma once
#ifdef PlaySound
#undef PlaySound
#endif
#include "../purbleplace/containers.h"
#include "../runtime/oberlib/str.h"
#include "difficulty.h"
#include "types.h"
#include "gamestats.h"

class Board;
class UIBoardCanvas;
class NodeBase;
class XmlNode;
class SerialXML;
class CSQMTimeRecorder;
struct IEngineInterface;

enum ESound
{
    SoundNone = 0,
    SoundCount
};

// VTABLE: MINESWEEPER 0x01006e78
class Game
{
  public:
    Game();
    ~Game();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    void PlaySound(ESound sound, int volume);
    bool CanSetAnimationsEnabled();
    void RandomizeSeedOnTime();
    void ToggleChangeSettingsMenus(bool enabled);
    void RequestSkipAnimation();
    bool RequestFlagToggle();
    void CacheSounds();
    void DoNewBoardAnimation();
    int AttemptReveal(int x, int y);
    static void __stdcall OnSecondElapsed();
    bool GetCanvasDimensions(int* width, int* height);
    void CreateScene();
    void SetTipsEnabled(bool enabled);
    void SetAnimationsEnabled(bool enabled);
    void SetUserOptionAnimationsEnabled(bool enabled);
    void SetSoundEnabled(bool enabled);
    void SetUserOptionSoundEnabled(bool enabled);
    void RequestSetState(EGameState state);
    void freeGameRes(bool freeScene);
    bool parseXml(Str& text);
    void UpdateMenu();
    bool InitUi();
    void ResetCanvas();
    bool IsReadyForInput();
    void SetTimerEnabled(bool enabled);
    void Save(bool saveSettings, bool saveGame);
    bool DoesSaveExist();
    void RemoveSavedGame();
    void DisarmBoard();
    void ExplodeBoard();
    static void __stdcall PrintFatalErrorAndQuit(int errorCode);
    void RebuildCanvas();
    bool SetArt(int gameStyle, int boardStyle, bool rebuildCanvas);
    bool RandomizeArt(bool rebuildCanvas);
    bool Load(bool loadSettings, bool loadGame, bool chooseDifficulty);
    bool initLogic(Str gameXml);
    void Reset(bool resetGame, bool restartLastGame, bool unused);
    void Update(float deltaTime);
    void RequestStartNewGame();
    void RestartLast();
    static Game* __stdcall SafeGetSingleton();
    void AddLoss();
    int GetUnflaggedMineCount();

    static Game* G;

    NodeBase* scene;
    UIBoardCanvas* canvas;
    Board* board;
    XmlNode* baseXml;
    bool soundEnabled;
    bool canSetAnimations;
    bool userOptionSoundEnabled;
    bool animationsEnabled;
    bool questionMarksEnabled;
    bool tipsEnabled;
    bool userPrefersKeyboard;
    int winLoseDialogX;
    int winLoseDialogY;
    EGameState gameState;
    float winDialogDelay;
    int boardStyleIndex;
    int gameStyleIndex;
    Array<Str*> boardStyleNames;
    Array<Str*> boardStyleThumbnails;
    Array<const XmlNode*> boardStyles;
    Array<Str*> gameStyleNames;
    Array<Str*> gameStyleThumbnails;
    Array<const XmlNode*> gameStyles;
    GameStats gameStats;
    int soundResetCounter;
    bool soundPlayed;
    bool useRandomArt;
    bool autoContinueSaveGames;
    bool firstPlay;
    bool autoSaveGameOnExit;
    bool boardChanged;
    bool resumedDefaultSave;
    EDifficulty difficulty;
    int customWidth;
    int customHeight;
    int customMines;
    bool readyForInput;
    bool newHighScore;
    bool timerEnabled;
};
