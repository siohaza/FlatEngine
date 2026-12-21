#include <wchar.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include "../runtime/oberlib/str.h"
#include "xmlnode.h"
#include "../runtime/oberengine/sheet.h"

#include "../purbleplace/engine.h"
#include "../purbleplace/state.h"
#include "../purbleplace/handlers.h"

const wchar_t* IEngineInterface::GetContextMenu()
{
    return 0;
}

void IEngineInterface::GetStatusBarParts(unsigned int, unsigned int, unsigned int* parts)
{
    (void)parts;
}

void IEngineInterface::OnGainFocus() {}

bool IEngineInterface::UseDoubleClick()
{
    return false;
}

void CommonControllerThread::ActivateRumble(bool, unsigned short) {}

void CommonControllerThread::DeactivateRumble(bool) {}

Event* __stdcall Event_AnimationFrame::Create()
{
    return Event::CreateGameEvent(Event::AnimationFrame);
}

Event* __stdcall Event_AnimationComplete::Create()
{
    return Event::CreateGameEvent(Event::AnimationComplete);
}

Event* __stdcall Event_AnimationInt::Create()
{
    return Event::CreateGameEvent(Event::AnimationInt);
}
