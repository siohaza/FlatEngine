#pragma once
#include "serializabledata.h"
#include <wchar.h>
#include "containers.h"
#include "concentration.h"

class BAPGeneralData;
class BAPRoundData;
class BAPConstants;
class BAPTipManager;
class XmlNode;
class NodeBase;
class GuessButton;
class Stage;
class Face;
class ColorCountWidget;
class PurblePlaceMovie;
class Curtain;
class FaceFeature;
class FeatureSet;
class HistoryWindow;
class NodeLabel;

// VTABLE: PURBLEPLACE 0x0100a9b8 IStateMachine@@
// VTABLE: PURBLEPLACE 0x0100a9cc IEventListener@@
// VTABLE: PURBLEPLACE 0x0100a9d4 IGameManager@@
class BuildAPurbleGame : public IGameManager, public IEventListener, public IStateMachine
{
  public:
    BuildAPurbleGame();
    virtual ~BuildAPurbleGame();
    unsigned int GetGameDifficulty();
    unsigned int GetMaxGuesses();
    void SetHasGameStarted(bool value);
    bool GetHasGameStarted();
    bool GetHasGameEnded();
    virtual bool Show();
    bool LoadGameUI();
    virtual int GetDifficulty();
    virtual bool SetDifficulty(int value);
    void ShowHint(bool show);
    virtual void Update(float deltaTime);
    virtual void HandleEvent(Event* event);
    void UpdateStatusBar(unsigned int flags);
    bool SavedGameExists();
    int OnRunGameState();
    virtual int OnRunState(int current);
    void SetLocked(bool locked);
    virtual void OnLeaveState(int previous);
    void OnLeaveStageIntroGameState();
    void OnLeaveRunGameState();
    void StartWinAnimation();
    void StopWinAnimation();
    void StartLoseAnimation();
    void StopLoseAnimation();
    void OnEnterLoseGameState();
    void OnEnterWonGameState();
    virtual void OnEnterState(int next);
    void OnEnterStageIntroGameState();
    void OnEnterRunGameState();
    void OnEnterCurtainIntroGameState();
    void CalculateScore();
    void ToggleCurtain();
    bool Init(const XmlNode* node, NodeBase* parent);
    void RecordLoss();
    void OnUserEndedGame();
    bool NewGame(bool reset);
    void MakeGuess();
    virtual bool InitGame(const XmlNode* node, NodeBase* parent);
    void OnSetFeature(FaceFeature* feature);
    bool LoadGameStats();
    bool LoadGameState(const XmlNode* node);
    bool SaveGameStats();
    bool SaveGameState();
    bool ApplyTemplateToAllFaces(unsigned int difficulty, int id);
    virtual void ResetStatistics();
    virtual void OnGameExit(bool save);
    void FreeGameUI();
    virtual void CleanupGame();
    virtual bool Hide();
    bool DeleteSavedGameState();
    void ReturnToMainMenu();
    int OnWinAnimStop();
    int OnLoseAnimStop();

    BAPGeneralData* difficultySettings;
    BAPRoundData* gameSettings;
    BAPConstants* constants;
    const XmlNode* initXml;
    bool controlHeld;
    bool statsLoaded;
    bool uiInitialized;
    bool curtainActive;
    bool started;
    bool inputRegistered;
    bool showStartTip;
    NodeBase* uiParent;
    NodeBase* background;
    int forcedTemplateId;
    NodeBase* winContainer;
    PurblePlaceMovie* winMovie;
    GuessButton* guessButton;
    NodeBase* curtainRod;
    Curtain* curtain;
    NodeBase* spotlight;
    NodeBase* spotlight2;
    FeatureSet* featureSet;
    NodeBase* curtainNode;
    ColorCountWidget* colorCount;
    HistoryWindow* guessHistory;
    Stage* stage;
    Face* winFace;
    Face* face;
    NodeLabel* guessCountLabel;
    NodeBase* lockNode;
    NodeBase* newGameButton;
    NodeBase* exitGameButton;
    NodeBase* newGameLabel;
    NodeBase* exitGameLabel;
    float frameDelta;
    bool featureResults[5];
    unsigned int timerEvent;
    BAPTipManager* tipManager;
    Array<XmlNode*> history[3];
    static const wchar_t BAP_SAVE_FILENAME[];
    bool resumedDefaultSave;
};

extern BuildAPurbleGame* g_pBuildAPurbleGame;
int __stdcall ShowBuildAPurbleGameLoseDialog();
int __stdcall ShowBuildAPurbleGameWonDialog();

class XmlNode;
class BAPConstants
{
  public:
    BAPConstants();
    ~BAPConstants();
    bool Init(const XmlNode* node);

    int maxGuessesINT;
    int maxGuessesADV;
    int rcrfPoints;
    int rcwfPoints;
    int initialPoints;
    Array<unsigned int> arrays[3];
    int negHintGuessLimit;
};

class BAPRoundData
{
  public:
    BAPRoundData();
    void ResetToDefault();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

    int version;
    unsigned int guesses;
    int gameDifficulty;
    int faceTemplateId;
    float timePlaying;
    unsigned int rcrf;
    unsigned int rcwf;
    unsigned int gamePoints;
    unsigned int numHints;
    unsigned int hintBonus;
    unsigned int finalScore;
};

#pragma pack(push, 4)
class BAPGeneralData : public SerializableData
{
  public:
    BAPGeneralData();
    void ResetToDefault();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

    int version;
    unsigned int highScores[15];
    unsigned __int64 scoreDates[15];
    unsigned int gamesPlayed[3];
    unsigned int gamesWon[3];
    float guessAverage[3];
    int difficulty;
};
#pragma pack(pop)
