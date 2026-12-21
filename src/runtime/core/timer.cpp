#include "timer.h"
#include "state.h"
#include <stddef.h>

// GLOBAL: PURBLEPLACE 0x010bb684
Timer* g_pTimer;

namespace
{
struct RuntimeTimerEvent
{
    unsigned int id;
    IEventListener* listener;
    ITimerEventPrototype* timedListener;
    float delay;
    float remaining;
    void* userData;
    RuntimeTimerEvent* next;
};

RuntimeTimerEvent* g_runtimeTimerEvents;
unsigned int g_nextRuntimeTimerId = 1;

RuntimeTimerEvent* FindTimerEvent(unsigned int id, RuntimeTimerEvent*** linkOut = 0)
{
    for (RuntimeTimerEvent** link = &g_runtimeTimerEvents; *link; link = &(*link)->next)
    {
        if ((*link)->id == id)
        {
            if (linkOut)
                *linkOut = link;
            return *link;
        }
    }
    return 0;
}
}

__declspec(noinline) unsigned int Timer::CreateTimerEvent(IEventListener* listener, float delay, void* userData)
{
    if (!listener)
        return 0;
    RuntimeTimerEvent* entry = static_cast<RuntimeTimerEvent*>(operator new(sizeof(RuntimeTimerEvent)));
    if (!entry)
        return 0;
    entry->id = g_nextRuntimeTimerId++;
    entry->listener = listener;
    entry->timedListener = 0;
    entry->delay = delay;
    entry->remaining = delay;
    entry->userData = userData;
    entry->next = g_runtimeTimerEvents;
    g_runtimeTimerEvents = entry;
    return entry->id;
}

unsigned int Timer::CreateTimedEvent(ITimerEventPrototype* listener, float delay, void* userData)
{
    if (!listener)
        return 0;
    RuntimeTimerEvent* entry = static_cast<RuntimeTimerEvent*>(operator new(sizeof(RuntimeTimerEvent)));
    if (!entry)
        return 0;
    entry->id = g_nextRuntimeTimerId++;
    entry->listener = 0;
    entry->timedListener = listener;
    entry->delay = delay;
    entry->remaining = delay;
    entry->userData = userData;
    entry->next = g_runtimeTimerEvents;
    g_runtimeTimerEvents = entry;
    listener->timerId = static_cast<int>(entry->id);
    listener->timerActive = true;
    return entry->id;
}

__declspec(noinline) void Timer::DeleteEvent(unsigned int event)
{
    RuntimeTimerEvent** link = 0;
    RuntimeTimerEvent* entry = FindTimerEvent(event, &link);
    if (!entry)
        return;
    *link = entry->next;
    operator delete(entry);
}

void Timer::Update(float deltaTime)
{
    unsigned int count = 0;
    for (RuntimeTimerEvent* entry = g_runtimeTimerEvents; entry; entry = entry->next)
        ++count;
    if (!count)
        return;

    unsigned int* ids = new unsigned int[count];
    unsigned int index = 0;
    for (RuntimeTimerEvent* entry = g_runtimeTimerEvents; entry; entry = entry->next)
        ids[index++] = entry->id;

    for (unsigned int i = 0; i < count; ++i)
    {
        RuntimeTimerEvent* entry = FindTimerEvent(ids[i]);
        if (!entry)
            continue;
        entry->remaining -= deltaTime;
        if (entry->remaining <= 0.0f)
        {
            entry->remaining += entry->delay;
            if (entry->remaining <= 0.0f)
                entry->remaining = entry->delay;
            if (entry->timedListener)
            {
                unsigned int id = entry->id;
                void* userData = entry->userData;
                ITimerEventPrototype* listener = entry->timedListener;
                listener->HandleEvent(id, userData);
            }
            else if (entry->listener)
            {
                unsigned int id = entry->id;
                void* userData = entry->userData;
                IEventListener* listener = entry->listener;
                Event_Timer message;
                message.sender = 0;
                message.type = Event::Timer;
                message.eventId = id;
                message.userData = userData;
                listener->HandleEvent(&message);
            }
        }
    }
    delete[] ids;
}
