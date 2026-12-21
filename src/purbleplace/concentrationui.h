#include <wchar.h>
#include "containers.h"
#include "state.h"
class XmlNode;
#pragma once

class PurblePlaceMovie;
class NodeBase;
class XmlNode;
class Level;

// VTABLE: PURBLEPLACE 0x0102ff44
class Difficulty
{
  public:
    Difficulty();
    virtual ~Difficulty();
    void Init(const XmlNode* node);
    int numCols;
    int numRows;
    int xSpacing;
    int ySpacing;
    int numTricky;
    int numTrickier;
    int numLevels;
    int difficultyIndex;
    Level* levels;
    int numStartTokens;
};

// VTABLE: PURBLEPLACE 0x0102ff48
class Level
{
  public:
    Level();
    virtual ~Level();
    void Init(const XmlNode* node);
    int numCardTypes;
    int totalTime;
    wchar_t cardPairs[128];
    Level* next;
    int levelIndex;
};

class TipManager;

class Professor
{
  public:
    enum State
    {
        Hidden = 1,
        Entering,
        Leaving,
        Idling,
        Talking,
        Celebrating,
        Disappointed
    };
    enum Result
    {
        NoResult,
        Lost,
        Won
    };

    Professor();
    ~Professor();
    void DisplayLose();
    void DisplayWin();
    void DisplayFlipMatched();
    void DisplayIntro();
    void DisplayLevel();
    void Hide();
    void Init();
    bool InitUI(NodeBase* parent);
    void FreeUI();
    void Reset();
    void StartIdle();
    void StartTalk();
    void MoveOut();
    void MoveIn();
    void Update(float deltaTime);
    void DisplayTip();

    NodeBase* container;
    PurblePlaceMovie* active;
    PurblePlaceMovie* enter;
    PurblePlaceMovie* exit;
    PurblePlaceMovie* talk;
    PurblePlaceMovie* idle;
    PurblePlaceMovie* lose;
    PurblePlaceMovie* win;
    int tipY;
    bool exitAfterTip;
    wchar_t* tipName;
    TipManager* tips;
    bool tipShown;
    bool firstIntro;
    Result result;
    bool tipFlag;
    State state;
};

// VTABLE: PURBLEPLACE 0x01021b9c IStateMachine@@
// VTABLE: PURBLEPLACE 0x01021b94 IEventListener@@
class PurbleChef : public IStateMachine, public IEventListener
{
  public:
    PurbleChef();
    virtual ~PurbleChef();
    virtual void HandleEvent(Event* event);
    void OnMovieComplete(void* event);
    void PopPendingShow();
    void Reset();
    void StopEverything();
    void Cleanup();
    void StopAnimations();
    enum ChefState
    {
        Hidden,
        Idle,
        Entering,
        Leaving,
        Talking,
        Won,
        Lost
    };
    PurblePlaceMovie* MovieForState(int current) const;
    void Show(int targetState, bool stopAfterShow, const wchar_t* tip, bool extraEffect, int value);
    virtual void OnEnterState(int next);
    virtual void OnLeaveState(int previous);
    void Update(float deltaTime);
    bool Init(const XmlNode* node, NodeBase* parent);
    virtual int OnRunState(int current);

    struct PendingShow
    {
        int state;
        float duration;
        bool stopAfterShow;
        wchar_t* tip;
        bool extraEffect;
        int value;
    };

    float lastUpdate;
    int pendingState;
    float pendingTime;
    bool pendingStop;
    float idleTimeLimit;
    PurblePlaceMovie* enterMovie;
    PurblePlaceMovie* leaveMovie;
    PurblePlaceMovie* idleMovie;
    PurblePlaceMovie* talkMovie;
    PurblePlaceMovie* winMovie;
    PurblePlaceMovie* loseMovie;
    Array<PendingShow*> pendingShows;
    NodeBase* overlayNode;
};
