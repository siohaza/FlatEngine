#pragma once

#include <d3dx9math.h>
struct IDirect3DDevice9;
#include "str.h"

class Animation : public Str
{
  public:
    Animation(const Str& source);
    ~Animation();
    float GetLength();
    long OnCreateDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    void GetTransformation(float time, D3DXQUATERNION& rotation, D3DXVECTOR3& translation);

  private:
    int ReadInt(char** buffer, unsigned int* remaining) const;
    D3DXVECTOR3 ReadVector3(char** buffer, unsigned int* remaining) const;
    D3DXQUATERNION ReadQuaternion(char** buffer, unsigned int* remaining) const;

    int m_frameCount;
    D3DXVECTOR3* m_translations;
    D3DXQUATERNION* m_rotations;
};
