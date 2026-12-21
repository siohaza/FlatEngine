#include "decal.h"

const D3DVERTEXELEMENT9 DecalVertex::DeclElem[4] = {
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 20, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()};

const D3DVERTEXELEMENT9 DecalVertexQuick::DeclElem[3] = {
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()};
#include <string.h>

// FUNCTION: CHESS 0x010386e9
DecalVertexQuick::DecalVertexQuick(const DecalVertex& vertex)
{
    memcpy(this, &vertex, 20);
}

// FUNCTION: CHESS 0x0103870e
DecalSheet::DecalSheet(const Str& fileName, bool overlayPass, bool alternateTechnique) : Texture(fileName, false)
{
    m_alternateTechnique = false;
    m_pVertexBuffer = 0;
    m_vertexCount = 0;
    m_vertexDataStandard = 0;
    m_vertexDataQuick = 0;
    m_overlayPass = overlayPass;
    m_alternateTechnique = alternateTechnique;
}

// FUNCTION: CHESS 0x01038742
void DecalSheet::OnDestroyDevice()
{
    Texture::OnDestroyDevice();
    if (m_pVertexBuffer)
    {
        m_pVertexBuffer->Release();
        m_pVertexBuffer = 0;
    }
    operator delete(m_vertexDataStandard);
    m_vertexDataStandard = 0;
    operator delete(m_vertexDataQuick);
    m_vertexDataQuick = 0;
}

// FUNCTION: CHESS 0x01038779
DecalSection::DecalSection(DecalSheet* sheet, float u1, float v1, float u2, float v2)
{
    m_u1 = u1;
    m_pSheet = sheet;
    m_v1 = v1;
    m_u2 = u2;
    m_v2 = v2;
}

// FUNCTION: CHESS 0x010387ca
long DecalSheet::OnCreateDevice(IDirect3DDevice9* device, bool quickMode)
{
    if (Texture::OnCreateDevice(device) < 0)
        return E_FAIL;
    if (device->CreateVertexBuffer((4 * !quickMode + 20) << 8, 0, 0, D3DPOOL_MANAGED, &m_pVertexBuffer, 0) < 0)
    {
        return E_FAIL;
    }
    if (quickMode)
        m_vertexDataQuick = static_cast<unsigned char*>(operator new[](0x1400));
    else
        m_vertexDataStandard = static_cast<unsigned char*>(operator new[](0x1800));
    return 0;
}
