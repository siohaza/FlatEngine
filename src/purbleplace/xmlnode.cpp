#include "xmlnode.h"
#include <wchar.h>
#include <string.h>

// FUNCTION: PURBLEPLACE 0x0104471c
const XmlNode* XmlNode::GetChild(unsigned int index) const
{
    if (index >= children.count)
        return 0;
    return children.data[index];
}
