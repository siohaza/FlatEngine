#pragma once

#include <d3d9.h>
#include "str.h"

class Texture : public Str
{
    friend class MeshMgr;
    friend class DecalMgr;

  public:
    Texture(const Str& source, bool cubeMap);
    ~Texture();
    long OnCreateDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    void ChangeFileName(IDirect3DDevice9* device, const Str& fileName);
    IDirect3DTexture9* GetTexture() const
    {
        return m_texture;
    }

  private:
    bool m_cubeMap;
    IDirect3DTexture9* m_texture;
};

extern Texture g_EnvTexturePieces;
extern Texture g_EnvTextureTrim;
