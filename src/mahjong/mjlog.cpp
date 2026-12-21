#include <wchar.h>

namespace MjLog
{

// FUNCTION: MAHJONG 0x01018c46
const wchar_t* __stdcall MjLogResolver(unsigned int category)
{
    const wchar_t* result = 0;
    switch (category)
    {
    case 0x10000:
        result = L"General";
        break;
    case 0x80000:
        result = L"Ui";
        break;
    case 0x100000:
        result = L"Ai";
        break;
    case 0x200000:
        result = L"Rules";
        break;
    case 0x400000:
        result = L"Scoring";
        break;
    case 0x800000:
        result = L"Events";
        break;
    }
    return result;
}

}
