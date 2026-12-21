#include "managers.h"

// FUNCTION: CHESS 0x010387c2
void DecalMgr::OnLostDevice()
{
    m_shader.OnLostDevice();
}

// FUNCTION: CHESS 0x01050902
void MeshMgr::OnLostDevice()
{
    m_shader.OnLostDevice();
}
