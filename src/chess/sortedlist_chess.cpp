#include "sortedlist.h"

struct DecalSection;

template class SortedListW<DecalSection*>;

void __stdcall CheckAllocation(const void* memory)
{
    if (!memory)
        ExitProcess(0);
}
