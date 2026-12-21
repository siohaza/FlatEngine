#include "tilegrid.h"
#include "../purbleplace/engine.h"

// FUNCTION: MAHJONG 0x01017423
bool TileGrid::StopAllAnimations(bool stop, bool render)
{
    bool result = false;
    m_animationMgr.KillAllAnimations(stop);
    if (IsTileMovementAnimating())
    {
        FinishMovementAnimations();
        SelectFirstAvailableTile();
        result = true;
    }
    if (render)
        g_pRenderManager->Render(true);
    return result;
}
