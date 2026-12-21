#pragma once

#include <d3dx9mesh.h>
struct IDirect3DDevice9;
#include "str.h"
class Shader;

class ID3DXIncludeFromMemory : public ID3DXInclude
{
  public:
    ~ID3DXIncludeFromMemory();
    long __stdcall Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData,
                        UINT* pBytes);
    long __stdcall Close(LPCVOID pData);
};

class Mesh : public Str
{
  public:
    Mesh(const Str& source);
    ~Mesh();
    long OnCreateDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    void ChangeFileName(IDirect3DDevice9* device, const Str& fileName);
    void OnFrameRender(IDirect3DDevice9* device, Shader& shader, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                       const D3DXVECTOR3& translation, const D3DXQUATERNION& rotation, bool flip);

  private:
    ID3DXMesh* m_mesh;
    IDirect3DVertexDeclaration9* m_vertexDeclaration;
};
