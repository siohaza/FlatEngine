#include "str.h"

template <class T> Str __stdcall operator+(T lhs, const Str& rhs)
{
    Str temp(lhs);
    return temp += rhs;
}

template Str __stdcall operator+ <Str>(Str, const Str&);
