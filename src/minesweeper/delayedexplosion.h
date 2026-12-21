#pragma once
#include "../purbleplace/timer.h"

// VTABLE: MINESWEEPER 0x010084a4
class DelayedExplosionCheck : public ITimerEventPrototype
{
  public:
    DelayedExplosionCheck(int x, int y, int distance) throw();
    virtual ~DelayedExplosionCheck();
    virtual void HandleEvent(unsigned int event, void* userData);

    int x;
    int y;
    int distance;
};

// VTABLE: MINESWEEPER 0x010084b0
class DelayedExplosion : public ITimerEventPrototype
{
  public:
    DelayedExplosion(int x, int y) throw();
    virtual ~DelayedExplosion();
    virtual void HandleEvent(unsigned int event, void* userData);

    int x;
    int y;
};
