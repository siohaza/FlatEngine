#pragma once
#include <windows.h>

extern HINSTANCE g_hExecutableInstance;
extern HINSTANCE g_hResourceInstance;
extern bool g_bHostShell;

bool __stdcall InitializeResources(HINSTANCE executable);
void __stdcall ReleaseResources();
