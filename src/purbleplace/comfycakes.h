#pragma once
#include "serializabledata.h"
#include "containers.h"
#include "concentration.h"
#include <wchar.h>

class XmlNode;
class NodeBase;
class ConveyorBelt;
class CakeScreen;
class PurbleChef;
class Tool;
class Cake;
class TweakVars;
class CCTipManager;

extern class ComfyCakesGame* g_pComfyCakesGame;

class ComfyCakesRoundData;
class ComfyCakesGeneralData;

// VTABLE: PURBLEPLACE 0x01010e68 IStateMachine@@
// VTABLE: PURBLEPLACE 0x01010e7c IEventListener@@
// VTABLE: PURBLEPLACE 0x01010e84 IGameManager@@
class ComfyCakesGame : public IGameManager, public IEventListener, public IStateMachine
{
  public:
    ComfyCakesGame();
    virtual ~ComfyCakesGame();
    struct ComfyCakesDifficultySettings
    {
        ComfyCakesDifficultySettings();

        int rightCakePoints;
        int wrongCakePoints;
        int movesMadeScorePercent[11];
        int cakesNeeded;
        int missedCakesAllowed;
        float beltSlideTime;
        unsigned int numSlidesToAddCake;
        int minLayers;
        int maxLayers;
        int minToppings;
        int maxToppings;
        float numTimeToAdvanceBelt;
        float numTimeToAddCake;
        float numAccelerationToAddCakeTime;
        float numMinTimeToAddCake;
        bool timeAttackAllowed;
    };

    bool Init(const XmlNode* node, NodeBase* parent);
    bool GetHasGameStarted();
    virtual bool Show();
    bool InitGameUI(const XmlNode* node, NodeBase* parent);
    bool GetLocked();
    void SetLocked(bool value);
    void OnEndSlideLeft();
    virtual void OnLeaveState(int previous);
    virtual void OnGameExit(bool save);
    bool SaveGame();
    void OnAnimationFrame(class Event_AnimationFrame* event);
    bool GetSingleCake();
    void SetSingleCake(bool value);
    void ToggleTimeAttackMode();
    virtual int GetDifficulty();
    virtual bool SetDifficulty(int value);
    virtual bool InitGame(const XmlNode* node, NodeBase* parent);
    const XmlNode* GetLayerXML(unsigned int layerType, unsigned int shape);
    const XmlNode* GetGlazeXML(unsigned int layerType, unsigned int shape);
    Cake* GetCake(int position);
    void PlaySlideLeftHighlightAnimation();
    void OnToolUsed(int position, int station, int type);
    void PlaySlideRightHighlightAnimation();
    void ReloadVars();
    void RecordLoss();
    void OnUserEndedGame();
    bool GetHasGameEnded();
    void ResetSoundAndAnimation();
    void OnEndAnimateToTrash(Cake* cake);
    void OnEndSlideRight(Cake* cake);
    void UpdateStats(bool won, unsigned int points);
    bool SaveGeneralData();
    bool LoadGeneralData();
    void DeleteJudgedCake(Cake* cake);
    void OnCakeDone(Cake* cake);
    bool SavedGameExists();
    bool DeleteSavedGameState();
    void SkipChefAnimation();
    void CompareCake(Cake* cake);
    void ShowTimer(bool show);
    void UpdateUI();
    virtual void Update(float deltaTime);
    void RunTimer(float deltaTime);
    virtual void ResetStatistics();
    virtual int OnRunState(int current);
    void Cleanup();
    virtual void CleanupGame();
    virtual bool Hide();
    void OnAnimationInt(class Event_AnimationInt* event);
    void OnAnimationComplete(class Event_AnimationComplete* event);
    int CheckEndCondition(bool showChef);
    void SlideLeft();
    void SlideRight();
    void AddCake();
    int OnWinAnimStop();
    int OnLoseAnimStop();
    void OnButtonClick(class Event_ButtonClick* event);
    void ShowTools(unsigned int mode);
    void InitButtonMap();
    void GenerateCorrectCake();
    void NewGame(bool loadingSavedGame);
    void ComputeScore();
    virtual void OnEnterState(int state);
    virtual void HandleEvent(Event* event);
    void OnFocusGetNodeAtDir(void* event);
    void OnFocusGetNextTabNode(void* event);
    bool LoadGame(const XmlNode* node);
    void ReturnToMainMenu();

    bool startTipPending;
    ComfyCakesGeneralData* generalData;
    ComfyCakesRoundData* stats;
    ComfyCakesDifficultySettings* difficultySettings[3];
    TweakVars* tweakVars;
    bool toolsLayoutActive;
    bool finishedCountDirty;
    bool missedCountDirty;
    bool roundTimerDirty;
    bool gameStartTipPending;
    bool firstWinMessagePending;
    int cakeBoxX;
    int cakeBoxY;
    bool settingsLoaded;
    bool inputRegistered;
    bool timeAttackMode;
    Array<NodeBase*> focusGroups[7];
    float slideTime;
    bool generalDataLoaded;
    bool locked;
    bool focusWrapUsed;
    bool firstFillingShown;
    bool matchedOrderShown;
    bool uiInitialized;
    bool deliveryInProgress;
    int timerAnimation;
    int rightBeltAnimation;
    int shippingSignDeliveryAnimation;
    int shippingSignNoDeliveryAnimation;
    int conveyorPlatformAnimation;
    int cakeBoxAnimation;
    int trashCanAnimation;
    int droppingBoxAnimation;
    XmlNode* gameXml;
    XmlNode* layerXml;
    XmlNode* glazeXml;
    XmlNode* decorationXml;
    unsigned int backgroundColor;
    NodeBase* background;
    CakeScreen* cakeScreen;
    PurbleChef* chef;
    Array<Cake*> judgedCakes;
    NodeBase* trashCan;
    NodeBase* cakeBox;
    NodeBase* shippingSignBackground;
    NodeBase* shippingSign;
    NodeBase* redLight;
    NodeBase* rightBelt;
    NodeBase* conveyorPlatform;
    NodeBase* droppingBox;
    ConveyorBelt* conveyor;
    NodeBase* leftButton;
    NodeBase* rightButton;
    NodeBase* focusDefault;
    Array<NodeBase*> historySlots;
    unsigned int nextHistorySlot;
    Array<unsigned int> slotAnimations;
    Array<Tool*> tools;
    NodeBase* gameRoot;
    CCTipManager* tipManager;
    NodeBase* slideLeftNode;
    NodeBase* slideRightNode;
    int slideLeftAnimation;
    int slideRightAnimation;
    NodeBase* timerNode1;
    NodeBase* timerNode2;
    NodeBase* focusNode1;
    NodeBase* focusNode2;
    NodeBase* extraNode1;
    NodeBase* extraNode2;
    static const wchar_t CC_SAVE_FILENAME[];
    bool resumedDefaultSave;
};

#pragma pack(push, 4)
class ComfyCakesGeneralData : public SerializableData
{
  public:
    ComfyCakesGeneralData();
    void ResetToDefault();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

    int version;
    int difficulty;
    bool singleCake;
    int highScores[15];
    unsigned __int64 scoreDates[15];
    unsigned int gamesPlayed[3];
    unsigned int gamesWon[3];
    unsigned int percentWon[3];
    unsigned int averageBadCakes[3];
    unsigned int totalMissedCakes[3];
};
#pragma pack(pop)

class ComfyCakesRoundData
{
  public:
    ComfyCakesRoundData();
    void ResetToDefault();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);

    int version;
    int difficulty;
    bool singleCake;
    int correctCakes;
    int correctPoints;
    int incorrectCakes;
    int missedPoints;
    int movesMade;
    int moveBonus;
    int score;
    unsigned int slidesSinceLastCake;
    float slideTimer;
    float elapsedSeconds;
    float timeAttackBeltTimer;
    float timeAttackNewCakeTimer;
    bool timeAttackNewCakeTimerLocked;
    bool lastCakeCorrect;
    bool lastCakeEnteredFirstStation;
    bool startPending;
};
