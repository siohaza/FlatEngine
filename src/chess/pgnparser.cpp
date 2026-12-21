#include "pgnparser.h"

// FUNCTION: CHESS 0x010516fe
void PGNParser::WriteLine(FILE* stream, const wchar_t* text)
{
    for (int i = 0; text[i]; ++i)
        fputwc(text[i], stream);
}
