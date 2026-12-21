#include "serialxml.h"
#include "../purbleplace/xmlnode.h"

// FUNCTION: MAHJONG 0x010169a4
void SerialXML::Reset()
{
    indentLength = 0;
    buffer = L"";
    delete root;
    root = 0;
}
