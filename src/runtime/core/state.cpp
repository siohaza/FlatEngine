#include "state.h"
#include <string.h>

namespace
{
typedef Event*(__stdcall* EventFactory)();
EventFactory g_eventFactories[Event::DpiChange + 1];

template <class T> Event* CreateTypedEvent(Event::GameEventId type)
{
    Event* event = new T();
    if (event)
        event->type = type;
    return event;
}
}

Event::~Event() {}

Event_AnimationFrame::~Event_AnimationFrame()
{
    delete[] text;
}

bool __stdcall Event::RegisterEventType(GameEventId type, Event*(__stdcall* create)())
{
    if (type < ButtonClick || type > DpiChange)
        return false;
    g_eventFactories[type] = create;
    return true;
}

Event* __stdcall Event::CreateGameEvent(GameEventId type)
{
    if (type < ButtonClick || type > DpiChange)
        return 0;
    EventFactory factory = g_eventFactories[type];
    if (factory)
    {
        Event* event = factory();
        if (event)
            event->type = type;
        return event;
    }
    switch (type)
    {
    case ButtonClick:
        return CreateTypedEvent<Event_ButtonClick>(type);
    case MouseEnter:
    case MouseLeave:
    case MouseDown:
    case MouseDoubleClick:
    case MouseRelease:
    case MouseReleaseOut:
    case MouseStatusBarClick:
    case MouseOuterDown:
    case MouseOuterRelease:
    case MouseGlobalRelease:
        return CreateTypedEvent<Event_Mouse>(type);
    case AnimationFrame:
        return CreateTypedEvent<Event_AnimationFrame>(type);
    case AnimationComplete:
        return CreateTypedEvent<Event_AnimationComplete>(type);
    case AnimationInt:
        return CreateTypedEvent<Event_AnimationInt>(type);
    case Timer:
        return CreateTypedEvent<Event_Timer>(type);
    case FocusCheck:
        return CreateTypedEvent<Event_FocusCheck>(type);
    case FocusSelect:
        return CreateTypedEvent<Event_FocusSelect>(type);
    case FocusUnSelect:
        return CreateTypedEvent<Event_FocusUnSelect>(type);
    case FocusGetNodeAtDir:
        return CreateTypedEvent<Event_FocusGetNodeAtDir>(type);
    case FocusGetNextTabNode:
        return CreateTypedEvent<Event_FocusGetNextTabNode>(type);
    case KeyDown:
    case KeyUp:
    case ControllerKey:
        return CreateTypedEvent<Event_Key>(type);
    case MovieComplete:
        return CreateTypedEvent<Event_MovieComplete>(type);
    default:
        return CreateTypedEvent<Event>(type);
    }
}

void Event_AnimationFrame::SetEventText(const wchar_t* text)
{
    delete[] this->text;
    this->text = 0;
    if (!text)
        return;
    size_t length = wcslen(text) + 1;
    this->text = new wchar_t[length];
    if (this->text)
        memcpy(this->text, text, length * sizeof(wchar_t));
}

void Event::Delete()
{
    delete this;
}
