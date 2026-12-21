#pragma once
#include <windows.h>
#include "str.h"

template <class T> Str __stdcall operator+(T lhs, const Str& rhs);
