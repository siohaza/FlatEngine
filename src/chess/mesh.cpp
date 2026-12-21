#include "mesh.h"
#include "shader.h"
#include "dxut_shared.h"
#include <string.h>

// FUNCTION: CHESS 0x010505a6
Mesh::Mesh(const Str& source) : Str(source)
{
    m_mesh = 0;
    m_vertexDeclaration = 0;
}

Mesh::~Mesh() {}

// FUNCTION: CHESS 0x010505ca
void Mesh::OnDestroyDevice()
{
    if (m_mesh)
    {
        m_mesh->Release();
        m_mesh = 0;
    }
    if (m_vertexDeclaration)
    {
        m_vertexDeclaration->Release();
        m_vertexDeclaration = 0;
    }
}

// FUNCTION: CHESS 0x010505f3
long Mesh::OnCreateDevice(IDirect3DDevice9* device)
{
    FileMgrBuffer buffer;
    buffer.m_pData = 0;
    buffer.m_nSize = 0;
    Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(*this, buffer);
    if (!buffer.m_pData)
        return E_FAIL;
    if (m_mesh)
    {
        m_mesh->Release();
        m_mesh = 0;
    }
    long hr = D3DXLoadMeshFromXInMemory(buffer.m_pData, buffer.m_nSize, 0x220, device, 0, 0, 0, 0, &m_mesh);
    if (hr < 0)
        return hr;
    DWORD numFaces = m_mesh->GetNumFaces();
    DWORD* adjacency = static_cast<DWORD*>(operator new[](numFaces * 3 * sizeof(DWORD)));
    if (!adjacency)
        return E_OUTOFMEMORY;
    m_mesh->GenerateAdjacency(0.000001f, adjacency);
    m_mesh->OptimizeInplace(0x16000000, adjacency, 0, 0, 0);
    operator delete(adjacency);
    D3DVERTEXELEMENT9 declaration[MAX_FVF_DECL_SIZE];
    if (m_mesh->GetDeclaration(declaration) < 0)
        return E_FAIL;
    if (device->CreateVertexDeclaration(declaration, &m_vertexDeclaration) < 0)
        return E_FAIL;
    return 0;
}

// FUNCTION: CHESS 0x01050728
void Mesh::OnFrameRender(IDirect3DDevice9* device, Shader& shader, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                         const D3DXVECTOR3& translation, const D3DXQUATERNION& rotation, bool flip)
{
    D3DXMATRIX viewMatrix = view;
    if (flip)
    {
        viewMatrix._21 = -viewMatrix._21;
        viewMatrix._22 = -viewMatrix._22;
        viewMatrix._23 = -viewMatrix._23;
    }
    device->SetVertexDeclaration(m_vertexDeclaration);
    D3DXMATRIX translationMatrix;
    D3DXMatrixTranslation(&translationMatrix, translation.x, translation.y, translation.z);
    D3DXMATRIX rotationMatrix;
    D3DXMatrixRotationQuaternion(&rotationMatrix, &rotation);
    D3DXMATRIX world;
    D3DXMatrixMultiply(&world, &rotationMatrix, &translationMatrix);
    D3DXMATRIX worldView;
    D3DXMatrixMultiply(&worldView, &world, &viewMatrix);
    D3DXMATRIX worldViewProjection;
    D3DXMatrixMultiply(&worldViewProjection, &worldView, &projection);
    D3DXMATRIX viewInverse;
    D3DXMatrixInverse(&viewInverse, 0, &viewMatrix);
    shader.SetParameter("WorldViewProjection", &worldViewProjection);
    shader.SetParameter("WorldView", &worldView);
    shader.SetParameter("World", &world);
    shader.SetParameter("View", &viewMatrix);
    shader.SetParameter("ViewInv", &viewInverse);
    shader.SetParameter("Projection", &projection);
    shader.CommitChanges();
    DWORD subsetCount = 0;
    if (m_mesh)
        m_mesh->GetAttributeTable(0, &subsetCount);
    for (DWORD i = 0; i < subsetCount; ++i)
    {
        if (m_mesh)
            m_mesh->DrawSubset(i);
    }
}

// FUNCTION: CHESS 0x010508a9
void Mesh::ChangeFileName(IDirect3DDevice9* device, const Str& fileName)
{
    Str::operator=(fileName);
    OnDestroyDevice();
    OnCreateDevice(device);
}

// FUNCTION: CHESS 0x010536e0
ID3DXIncludeFromMemory::~ID3DXIncludeFromMemory() {}

// FUNCTION: CHESS 0x010536e7
long __stdcall ID3DXIncludeFromMemory::Close(LPCVOID pData)
{
    operator delete(const_cast<void*>(pData));
    return 0;
}

// FUNCTION: CHESS 0x0105385d
long __stdcall ID3DXIncludeFromMemory::Open(D3DXINCLUDE_TYPE includeType, LPCSTR pFileName, LPCVOID pParentData,
                                            LPCVOID* ppData, UINT* pBytes)
{
    (void)includeType;
    (void)pParentData;
    size_t length = strlen(pFileName) + 1;
    wchar_t* wide = new wchar_t[length];
    size_t converted;
    errno_t result = mbstowcs_s(&converted, wide, length, pFileName, length);
    if (result != 0)
    {
        delete[] wide;
        return E_FAIL;
    }
    Str name(wide);
    delete[] wide;

    FileMgrBuffer buffer = {0, 0};
    if (!Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(name, buffer))
        return E_FAIL;

    *ppData = buffer.m_pData;
    *pBytes = buffer.m_nSize;
    buffer.m_pData = 0;
    return S_OK;
}
