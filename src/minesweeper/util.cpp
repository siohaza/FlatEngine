#include <new>
#include "util.h"
#include "error.h"
#include "strings.h"
#include "../runtime/oberlib/logging.h"
#include "../purbleplace/xmlnode.h"
#include <stdlib.h>
#include <wchar.h>

// GLOBAL: MINESWEEPER 0x01073948
unsigned int g_randomSeed;

// FUNCTION: MINESWEEPER 0x01023069
int __stdcall GetRandom(int minimum, int maximum)
{
    return minimum + rand() % (maximum - minimum + 1);
}

// FUNCTION: MINESWEEPER 0x01023087
unsigned int __stdcall GetRandomSeed()
{
    return g_randomSeed;
}

// FUNCTION: MINESWEEPER 0x0102308d
void __stdcall SetRandomSeed(unsigned int seed)
{
    srand(seed);
    g_randomSeed = seed;
}

// FUNCTION: MINESWEEPER 0x010230a9
Str __stdcall XmlUtil::GetStrFromXml(const XmlNode*& node, Str path)
{
    Str result(strString);
    const XmlNode* found = node->XPathElementSearchSingle(path.text);
    if (found)
    {
        wchar_t* value = found->GetNodeValue();
        result = Str(value);
        delete value;
    }
    return result;
}

// FUNCTION: MINESWEEPER 0x010231c3
Str __stdcall XmlUtil::GetAttrAsStr(bool required, const XmlNode* node, const wchar_t* attribute, bool* found)
{
    wchar_t* value = node->XPathAttributeSearchSingle(attribute);
    if (!value)
    {
        if (required)
        {
            wchar_t* nodeName = node->GetNodeName();
            Str attrErrorText(strAttributeNotDe);
            Str nodeNameText(nodeName);
            StrErr((Str(attribute) + attrErrorText) + nodeNameText, true);
            delete[] nodeName;
        }
        *found = false;
        return Str(strString);
    }
    Str result(value);
    delete value;
    *found = true;
    return result;
}
