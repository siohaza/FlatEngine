#pragma once

#include <wchar.h>

void __cdecl Log(unsigned int level, const wchar_t* format, ...);
void __cdecl Log(const wchar_t* context, const wchar_t* format, ...);

typedef const wchar_t*(__stdcall* LogNameResolver)(unsigned int);
void __stdcall RegisterLogNameResolver(LogNameResolver resolver);
