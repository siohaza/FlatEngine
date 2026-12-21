#include "nodebase.h"

// FUNCTION: PURBLEPLACE 0x0103e009
NodeBase* NodeBase::GetChild(unsigned int index)
{
    if (index < children.count)
        return children.data[index];
    return 0;
}
