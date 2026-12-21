#include "widgets_internal.h"

// GLOBAL: PURBLEPLACE 0x010bb900
bool g_bDebugEnabled = false;

static void* g_historyVtable1[1] = {0};
static void* g_historySerializableVtable[1] = {0};
static void* g_historyVtable2[1] = {0};
static void* g_jarVtable[1] = {0};

// GLOBAL: PURBLEPLACE 0x0101785c
const int ConveyorBelt::TOOL_START_SLOT = 2;
