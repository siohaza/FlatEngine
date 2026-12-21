#pragma once
#include <stddef.h>
class IEngineInterface;

bool RunMenuWindow(IEngineInterface& engine, const wchar_t* resourceDirectory);
bool RunGameWindow(IEngineInterface& engine, const wchar_t* resourceDirectory);
void __stdcall Engine_PumpMessages();
void ResetFrameClock();
#ifdef MINESWEEPER_TARGET
void RefreshGameWindowLayout();
#endif
