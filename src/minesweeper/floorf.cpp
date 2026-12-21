#include "util.h"

extern "C" double __cdecl floor(double value);

// FUNCTION: MINESWEEPER 0x0101727e
extern "C" float __stdcall _floorf(float value)
{
    return static_cast<float>(floor(static_cast<double>(value)));
}
