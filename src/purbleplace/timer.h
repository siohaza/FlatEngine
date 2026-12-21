#pragma once

class IEventListener;
class Event;
// VTABLE: MINESWEEPER 0x01008460
class ITimerEventPrototype
{
  public:
    virtual ~ITimerEventPrototype();
    virtual void HandleEvent(unsigned int event, void* userData) = 0;

    int timerId;
    bool timerActive;
    bool handled;
};

class Timer
{
  public:
    unsigned int CreateTimerEvent(IEventListener* listener, float delay, void* userData);
    unsigned int CreateTimedEvent(ITimerEventPrototype* listener, float delay, void* userData);
    void DeleteEvent(unsigned int event);
    void Update(float deltaTime);
};

extern Timer* g_pTimer;
