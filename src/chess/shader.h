#pragma once

#include <d3dx9effect.h>
#include "str.h"

class Shader : public Str
{
  public:
    Shader(const Str& source);
    ~Shader();

    long OnCreateDevice(IDirect3DDevice9* device);
    long OnResetDevice(IDirect3DDevice9* device);
    void OnLostDevice();
    void OnDestroyDevice();
    bool ChangeFileName(IDirect3DDevice9* device, const Str& fileName);
    void Bind(const char* name);
    void SetParameter(const char* name, float value);
    void SetParameter(const char* name, const D3DXMATRIX* value);
    void SetParameter(const char* name, IDirect3DBaseTexture9* value);
    const char* GetTechniqueHandle(const Str& techniqueName);
    void Unbind();
    void CommitChanges();
    bool IsValid(const char* name);

  private:
    ID3DXEffect* m_pEffect;
    bool m_bound;
};
