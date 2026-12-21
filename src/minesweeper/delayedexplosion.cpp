#include <new>
#include "delayedexplosion.h"
#include "uiboardcanvas.h"
#include "../purbleplace/timer.h"

// FUNCTION: MINESWEEPER 0x01017177
void DelayedExplosionCheck::HandleEvent(unsigned int event, void* userData)
{
    handled = true;
    g_pTimer->DeleteEvent(event);
    timerActive = false;
    UIBoardCanvas* canvas = static_cast<UIBoardCanvas*>(userData);
    if (canvas->explodeMinesWithDist(x, y, distance))
    {
        canvas->addExplosionChecker(x, y, distance + 1);
        canvas->removeDelayedExplosionChecker(this);
    }
    delete this;
}

// FUNCTION: MINESWEEPER 0x010171d3
void DelayedExplosion::HandleEvent(unsigned int event, void* userData)
{
    handled = true;
    g_pTimer->DeleteEvent(event);
    timerActive = false;
    UIBoardCanvas* canvas = static_cast<UIBoardCanvas*>(userData);
    canvas->doMineExplosion(x, y, false);
    canvas->removeDelayedExplosion(this);
    delete this;
}

// FUNCTION: MINESWEEPER 0x0101c819
ITimerEventPrototype::~ITimerEventPrototype() {}

// FUNCTION: MINESWEEPER 0x0101c842
DelayedExplosionCheck::DelayedExplosionCheck(int xPos, int yPos, int dist) throw()
{
    x = xPos;
    y = yPos;
    distance = dist;
    handled = false;
}

// FUNCTION: MINESWEEPER 0x0101c869
DelayedExplosionCheck::~DelayedExplosionCheck()
{
    if (timerActive)
        g_pTimer->DeleteEvent(timerId);
}

// FUNCTION: MINESWEEPER 0x0101c8c5
DelayedExplosion::DelayedExplosion(int xPos, int yPos) throw()
{
    x = xPos;
    y = yPos;
    handled = false;
}

// FUNCTION: MINESWEEPER 0x0101c8e6
DelayedExplosion::~DelayedExplosion()
{
    if (timerActive)
        g_pTimer->DeleteEvent(timerId);
}
