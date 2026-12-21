#pragma once

#include <d3d9.h>
#include "texture.h"

struct DecalVertex
{
    float x;
    float y;
    float z;
    float u;
    float v;
    float w;

    static const D3DVERTEXELEMENT9 DeclElem[4];
};

class DecalVertexQuick
{
  public:
    DecalVertexQuick(const DecalVertex& vertex);

    float m_x;
    float m_y;
    float m_z;
    float m_u;
    float m_v;

    static const D3DVERTEXELEMENT9 DeclElem[3];
};

class DecalSheet;

class DecalSection
{
  public:
    DecalSection(DecalSheet* sheet, float u1, float v1, float u2, float v2);

    DecalSheet* m_pSheet;
    float m_u1;
    float m_v1;
    float m_u2;
    float m_v2;
};

class DecalSheet : public Texture
{
    friend class DecalMgr;

  public:
    DecalSheet(const Str& fileName, bool overlayPass, bool alternateTechnique);
    long OnCreateDevice(IDirect3DDevice9* device, bool quickMode);
    void OnDestroyDevice();

  private:
    IDirect3DVertexBuffer9* m_pVertexBuffer;
    int m_vertexCount;
    unsigned char* m_vertexDataStandard;
    unsigned char* m_vertexDataQuick;
    bool m_overlayPass;
    bool m_alternateTechnique;
};
