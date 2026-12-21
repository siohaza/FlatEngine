#include <windows.h>
#include <math.h>

// FUNCTION: CHESS 0x0102dad5
extern "C" double __stdcall _floorf(float value)
{
    return floor(static_cast<double>(value));
}

// FUNCTION: CHESS 0x01049867
int __stdcall round(float value)
{
    int truncated = static_cast<int>(value);
    if (static_cast<double>(value) - truncated < 0.5)
        return truncated;
    return truncated + 1;
}
