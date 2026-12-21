#pragma once
#include <wchar.h>

class Event
{
  public:
    enum GameEventId
    {
        ButtonClick = 1,
        MouseEnter = 2,
        MouseLeave = 3,
        MouseDown = 4,
        MouseDoubleClick = 5,
        MouseRelease = 6,
        MouseReleaseOut = 7,
        MouseStatusBarClick = 8,
        MouseOuterDown = 9,
        MouseOuterRelease = 10,
        MouseGlobalRelease = 11,
        AnimationFrame = 12,
        AnimationComplete = 13,
        AnimationInt = 14,
        Timer = 15,
        FocusCheck = 16,
        FocusGot = 17,
        FocusLost = 18,
        FocusSelect = 19,
        FocusUnSelect = 20,
        FocusGetNodeAtDir = 21,
        FocusGetNextTabNode = 22,
        InitComplete = 23,
        DoDefaultAction = 24,
        DragCheck = 25,
        DragStart = 26,
        DragMove = 27,
        DragEnd = 28,
        KeyDown = 29,
        KeyUp = 30,
        AccessGetParent = 31,
        AccessGetChildCount = 32,
        AccessGetChild = 33,
        TipClose = 34,
        ControllerKey = 35,
        MovieComplete = 36,
        DpiChange = 37
    };
    Event() : sender(0), type(0) {}
    virtual ~Event();
    static bool __stdcall RegisterEventType(GameEventId type, Event*(__stdcall* create)());
    static Event* __stdcall CreateGameEvent(GameEventId type);
    void Delete();
    union
    {
        int rawValue;
        class NodeBase* sender;
    };
    int type;
};

class Event_ButtonClick : public Event
{
  public:
    NodeBase* button;
    bool keyboard;
};

class Event_Mouse : public Event
{
  public:
    bool* mouseButtons;
    int x;
    int y;
    bool control;
    bool shift;
    int button;
    bool handled;
};

class Event_FocusCheck : public Event
{
  public:
    bool accepted;
    bool blocked;
    bool covered;
    unsigned char m_paddingAfterCovered;
};

class Event_FocusSelect : public Event
{
  public:
    int tabIndex;
    bool shift;
};

class Event_FocusUnSelect : public Event
{
  public:
    static Event* __stdcall Create();
    bool stillFocused;
};

class Event_Key : public Event
{
  public:
    unsigned short key;
    bool handled;
};

class Event_Timer : public Event
{
  public:
    unsigned int eventId;
    void* userData;
};

class Event_Animation : public Event
{
  public:
    Event_Animation() : animationTarget(0), animationId(0) {}
    void* animationTarget;
    unsigned int animationId;
};

class Event_AnimationFrame : public Event_Animation
{
  public:
    Event_AnimationFrame() : text(0) {}
    virtual ~Event_AnimationFrame();
    static Event* __stdcall Create();
    void SetEventText(const wchar_t* text);
    wchar_t* text;
};

class Event_AnimationComplete : public Event_Animation
{
  public:
    static Event* __stdcall Create();
};

class Event_AnimationInt : public Event_Animation
{
  public:
    static Event* __stdcall Create();
    unsigned int value;
};

class Event_FocusGetNextTabNode : public Event
{
  public:
    unsigned int tabIndex;
    bool shiftHeld;
};

class Event_FocusGetNodeAtDir : public Event
{
  public:
    enum Direction
    {
        Down,
        Up,
        Left,
        Right
    };
    Direction direction;
    unsigned int tabIndex;
};

class Event_MovieComplete : public Event
{
  public:
    class PurblePlaceMovie* movie;
    static Event* __stdcall Create();
};

// VTABLE: MINESWEEPER 0x0100846c
class IEventListener
{
  public:
    virtual void HandleEvent(Event* event) = 0;
    virtual ~IEventListener();
};

#ifdef MINESWEEPER_TARGET
#include "../minesweeper/ieventlistener_inline.h"
#endif

// VTABLE: PURBLEPLACE 0x010086e0
class IStateMachine
{
  public:
    virtual ~IStateMachine();
    virtual void OnEnterState(int next) = 0;
    virtual void OnLeaveState(int previous) = 0;
    virtual int OnRunState(int current) = 0;
    virtual void SetState(int next);
    void RunStateMachine();

    int state;
};
