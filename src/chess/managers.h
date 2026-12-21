#pragma once

#include "decal.h"
#include "mesh.h"
#include "texture.h"
#include "shader.h"
#include "sortedlist.h"
#include "move.h"

class DecalMgr
{
  public:
    DecalMgr();
    ~DecalMgr();
    void OnLostDevice();
    long OnResetDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    long OnCreateDevice(IDirect3DDevice9* device);
    void ChangeQuickMode(IDirect3DDevice9* device, bool quickMode);
    void ChangeSheetFile(IDirect3DDevice9* device, const Str& name, const Str& fileName);
    void AddSheet(const Str& name, const Str& fileName, bool overlayPass, bool alternateTechnique);
    void AddSection(const Str& sectionName, const Str& sheetName, float u1, float v1, float u2, float v2);
    void AddQuad(const Str& name, const DecalVertex& vertex1, const DecalVertex& vertex2, const DecalVertex& vertex3,
                 const DecalVertex& vertex4);
    void AddDecal(const Str& name, int tileX, int tileY);
    void AddSectionAndSheet(const Str& name, const Str& fileName, bool overlayPass, bool alternateTechnique);
    void OnFrameRender(IDirect3DDevice9* device, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                       bool overlayPass);
    void CreateDecalRadius(DecalVertex* vertices, const D3DXVECTOR3& center, float radius, float param);
    void RenderQuadImmediate(IDirect3DDevice9* device, IDirect3DBaseTexture9* texture, float x, float y, float width,
                             float height);

  private:
    bool m_initialized;
    SortedListW<DecalSheet*> m_sheets;
    SortedListW<DecalSection*> m_sections;
    CGrowableArray<Str> m_sheetNames;
    IDirect3DVertexDeclaration9* m_pDecl;
    Texture m_texture;
    Shader m_shader;
    const char* m_techniques[4];
    bool m_quickMode;
};

class MeshMgr
{
  public:
    struct ObjectInfo
    {
        ObjectInfo(Mesh* mesh, Texture* texture, const Str& name);
        Mesh* m_pMesh;
        Texture* m_pTexture;
        Str m_name;
        const char* m_handles[4];
    };

    MeshMgr(const Str& meshSetPath, const Str& shaderFile);
    ~MeshMgr();
    void OnLostDevice();
    long OnCreateDevice(IDirect3DDevice9* device);
    long OnResetDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    void ClearTechniqueHandles();
    void FillTechniqueHandles();
    void ChangeMeshSetPath(IDirect3DDevice9* device, const Str& path);
    void ChangeShaderFile(IDirect3DDevice9* device, const Str& file);
    void ChangeTextureFile(IDirect3DDevice9* device, const Str& objectName, const Str& fileName);
    void OnFrameRender(const Str& objectName, IDirect3DDevice9* device, Texture& environment,
                       IDirect3DBaseTexture9* reflection, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                       const D3DXVECTOR3& translation, const D3DXQUATERNION& rotation, bool mirrorView,
                       bool useEnvironment, bool useReflections, float alpha, bool transparentPass);
    void AddObject(const Str& objectName, const Str& meshFileName, const Str& techniqueName,
                   const Str& textureFileName);

  private:
    bool m_deviceInitialized;
    Str m_meshSetPath;
    Shader m_shader;
    SortedListW<ObjectInfo*> m_objects;
    SortedListW<Mesh*> m_meshes;
    SortedListW<Texture*> m_textures;
};

extern MeshMgr g_MeshMgr;
extern DecalMgr g_DecalMgr;
