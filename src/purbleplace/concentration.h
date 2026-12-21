#pragma once
#include <wchar.h>

#include "state.h"

class Board;
class NodeBase;
class NodeButton;
class NodeSprite;
class NodeLabel;
class PurblePlaceMovie;
class XmlNode;

class ConUILoader
{
  public:
    ConUILoader();
    ~ConUILoader();
    NodeBase* LoadBase(const XmlNode* description, NodeBase* parent);
    NodeButton* LoadButton(const XmlNode* description, NodeBase* parent);
    NodeSprite* LoadSprite(const XmlNode* description, NodeBase* parent);
    NodeBase* LoadJarContainer(NodeBase* parent);
    NodeSprite* LoadJarBase(NodeBase* parent);
    NodeSprite* LoadJarBkg(NodeBase* parent);
    NodeSprite* LoadJarFg(NodeBase* parent);
    NodeBase* LoadJarMovieContainer(NodeBase* parent);
    NodeBase* LoadProfessorContainer(NodeBase* parent);
    unsigned int GetCardWidth();
    NodeSprite* LoadPlayArea(NodeBase* parent);
    unsigned int GetBoardSparkFrames();
    NodeBase* LoadProgressContainer(NodeBase* parent);
    NodeBase* LoadTimeBarContainer(NodeBase* parent);
    unsigned int GetTimeBarFrames(NodeBase* container);
    NodeSprite* LoadTimeBarBkg(NodeBase* parent);
    NodeSprite* LoadTimeBarGreenSlice(NodeBase* parent, unsigned int index);
    NodeSprite* LoadTimeBarRedSlice(NodeBase* parent, unsigned int index);
    PurblePlaceMovie* LoadMovie(const XmlNode* animation, NodeBase* parent, bool pin);
    PurblePlaceMovie* LoadProfessorEnter(NodeBase* parent);
    PurblePlaceMovie* LoadProfessorLose(NodeBase* parent);
    PurblePlaceMovie* LoadProfessorWin(NodeBase* parent);
    PurblePlaceMovie* LoadProfessorExit(NodeBase* parent);
    PurblePlaceMovie* LoadProfessorTalk(NodeBase* parent);
    PurblePlaceMovie* LoadProfessorIdle(NodeBase* parent);
    PurblePlaceMovie* LoadBonusTile(NodeBase* parent);
    NodeBase* LoadSneakPeekContainer(NodeBase* parent);
    NodeSprite* LoadSneakPeekBackground(NodeBase* parent);
    PurblePlaceMovie* LoadSneakMovie(NodeBase* parent);
    NodeButton* LoadSneakPeekToken(NodeBase* parent, int index);
    NodeSprite* LoadSneakSparks(NodeBase* parent);
    NodeSprite* CreateTimeSlice(NodeSprite* sprite, unsigned int index);
    unsigned int GetArcFrames();
    unsigned int GetLidOffset();
    unsigned int GetArcFadeFrame();
    unsigned int GetProgressIndicatorYOffSet();

    XmlNode* root;
};
class NodeBase;
class NodeButton;
class NodeSprite;
class PurblePlaceMovie;
class ConGeneralData;
class ConRoundData;

class IGameManager
{
  public:
    virtual bool InitGame(const XmlNode* node, NodeBase* parent) = 0;
    virtual void CleanupGame() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual bool Show() = 0;
    virtual bool Hide() = 0;
    virtual void OnGameExit(bool save) = 0;
    virtual int GetDifficulty() = 0;
    virtual bool SetDifficulty(int value) = 0;
    virtual void ResetStatistics() = 0;
};

class CONTipManager;

// VTABLE: PURBLEPLACE 0x0102d29c IStateMachine@@
// VTABLE: PURBLEPLACE 0x0102d2b8 IGameManager@@
// VTABLE: PURBLEPLACE 0x0102d2b0 IEventListener@@
class ConcentrationGame : public IGameManager, public IEventListener, public IStateMachine
{
  public:
    ConcentrationGame();
    virtual ~ConcentrationGame();
    bool Init(const XmlNode* node, NodeBase* parent);
    virtual bool InitGame(const XmlNode* node, NodeBase* parent);
    virtual bool Hide();
    void ReturnToMainMenu();
    unsigned int GetGameDifficulty();
    void SetHasGameStarted(bool value);
    bool GetHasGameStarted();
    bool GetHasGameEnded();
    virtual int GetDifficulty();
    virtual bool SetDifficulty(int value);
    virtual void OnEnterState(int next);
    virtual void OnLeaveState(int previous);
    virtual int OnRunState(int current);
    virtual void Update(float deltaTime);
    virtual void HandleEvent(Event* event);
    virtual bool Show();
    bool LoadGameUI();
    virtual void CleanupGame();
    void FreeGameUI();
    void SetLocked(bool locked);
    void OnEnterIntroGameState();
    void OnEnterRunGameState();
    void OnEnterLoseGameState();
    void OnEnterWonGameState();
    void NewLevel();
    bool NewGame(bool unused);
    void OnWinAnimStop();
    void OnLoseAnimStop();
    void RecordLoss();
    bool SavedGameExists();
    bool DeleteSavedGameState();
    void OnUserEndedGame();
    virtual void ResetStatistics();
    void UpdateStatusBar();
    void Cleanup();
    virtual void OnGameExit(bool save);
    bool SaveGameStats();
    bool LoadGameStats();
    bool SaveGameState();
    bool LoadGameState(const XmlNode* node);

    Board* board;
    ConGeneralData* general;
    ConRoundData* round;
    int recordedWinState;
    const XmlNode* gameXml;
    NodeBase* gameRoot;
    bool uiInitialized;
    NodeBase* sideButton;
    NodeBase* topRight;
    NodeBase* topLeft;
    NodeBase* exitGameLabel;
    NodeBase* newGameLabel;
    NodeLabel* matchCountLabel;
    CONTipManager* tipManager;
    ConUILoader* uiLoader;
    unsigned int displayedClicks;
    unsigned int displayedPoints;
    char boardInitialized;
    bool statsMissing;
    bool loadedStats;
    bool started;
    bool inputRegistered;
    NodeBase* background;
    static const wchar_t CON_SAVE_FILENAME[];
    static const wchar_t CON_BACKGROUND_FILENAME[];
    bool resumedDefaultSave;
};

extern ConcentrationGame* g_pConcentrationGame;
