#include "state.h"
#include <string.h>

// FUNCTION: PURBLEPLACE 0x0103d50b
IEventListener::~IEventListener() {}

// FUNCTION: PURBLEPLACE 0x0103d512
IStateMachine::~IStateMachine() {}
// FUNCTION: PURBLEPLACE 0x0103d519
void IStateMachine::SetState(int next)
{
    OnLeaveState(state);
    state = next;
    OnEnterState(state);
}

// FUNCTION: PURBLEPLACE 0x0103d53c
void IStateMachine::RunStateMachine()
{
    int next = OnRunState(state);
    if (next != state)
        SetState(next);
}

// FUNCTION: PURBLEPLACE 0x0104e9ad
Event* __stdcall Event_MovieComplete::Create()
{
    Event_MovieComplete* result = new Event_MovieComplete();
    if (!result)
        return 0;
    result->type = 36;
    return result;
}
