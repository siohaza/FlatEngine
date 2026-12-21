#include "managers.h"
#include "dialog.h"
#include "dxut.h"
#include <string.h>

extern const wchar_t* GAME_NAME;
bool __stdcall DXUTGetOverrideForceFallback();

// FUNCTION: CHESS 0x010508cf
MeshMgr::ObjectInfo::ObjectInfo(Mesh* mesh, Texture* texture, const Str& name)
    : m_pMesh(mesh), m_pTexture(texture), m_name(name)
{
    m_handles[0] = 0;
    m_handles[1] = 0;
    m_handles[2] = 0;
    m_handles[3] = 0;
}

// FUNCTION: CHESS 0x01050a27
long MeshMgr::OnResetDevice(IDirect3DDevice9* device)
{
    if (m_shader.OnResetDevice(device) >= 0)
        return 0;
    Str message;
    message.Format(L"MeshMgr::OnResetDevice: Failed on [%s]", m_shader.text);
    DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
    return E_FAIL;
}

// FUNCTION: CHESS 0x01050a9c
void MeshMgr::FillTechniqueHandles()
{
    for (unsigned int i = 0; i < m_objects.count; ++i)
    {
        ObjectInfo* info = m_objects.values[i];
        info->m_handles[0] = m_shader.GetTechniqueHandle(info->m_name);

        Str technique(info->m_name);
        technique += L"_Environment";
        info->m_handles[1] = m_shader.GetTechniqueHandle(technique);

        technique = info->m_name;
        technique += L"_Reflections";
        info->m_handles[2] = m_shader.GetTechniqueHandle(technique);

        technique = info->m_name;
        technique += L"_EnvironmentReflections";
        info->m_handles[3] = m_shader.GetTechniqueHandle(technique);
        if (!m_shader.IsValid(info->m_handles[1]))
            info->m_handles[1] = 0;
        if (!m_shader.IsValid(info->m_handles[2]))
            info->m_handles[2] = 0;
        if (!m_shader.IsValid(info->m_handles[3]))
            info->m_handles[3] = 0;
    }
}

// FUNCTION: CHESS 0x01050c24
void MeshMgr::ClearTechniqueHandles()
{
    for (unsigned int i = 0; i < m_objects.count; ++i)
    {
        ObjectInfo* info = m_objects.values[i];
        info->m_handles[0] = 0;
        info->m_handles[1] = 0;
        info->m_handles[2] = 0;
        info->m_handles[3] = 0;
    }
}

// FUNCTION: CHESS 0x01050c4a
void MeshMgr::ChangeMeshSetPath(IDirect3DDevice9* device, const Str& path)
{
    if (!m_meshSetPath.Equals(path))
    {
        m_meshSetPath = path;
        for (unsigned int i = 0; i < m_meshes.count; ++i)
        {
            Mesh* mesh = m_meshes.values[i];
            Str fileName;
            fileName.Format(L"%s\\%s", m_meshSetPath.text, m_meshes.keys[i]);
            mesh->ChangeFileName(device, fileName);
        }
    }
}

// FUNCTION: CHESS 0x01050cd0
void MeshMgr::ChangeShaderFile(IDirect3DDevice9* device, const Str& file)
{
    if (m_shader.ChangeFileName(device, file))
    {
        ClearTechniqueHandles();
        FillTechniqueHandles();
    }
}

// FUNCTION: CHESS 0x01050e33
MeshMgr::MeshMgr(const Str& meshSetPath, const Str& shaderFile)
    : m_deviceInitialized(false), m_meshSetPath(meshSetPath), m_shader(shaderFile), m_objects(16), m_meshes(16),
      m_textures(16)
{
}

// FUNCTION: CHESS 0x01050e89
MeshMgr::~MeshMgr()
{
    for (unsigned int i = 0; i < m_objects.count; ++i)
    {
        ObjectInfo* info = m_objects.values[i];
        delete info;
    }
    for (unsigned int i = 0; i < m_meshes.count; ++i)
    {
        Mesh* mesh = m_meshes.values[i];
        delete mesh;
    }
    for (unsigned int i = 0; i < m_textures.count; ++i)
    {
        Texture* texture = m_textures.values[i];
        delete texture;
    }
}

// FUNCTION: CHESS 0x01050f36
void MeshMgr::AddObject(const Str& objectName, const Str& meshFileName, const Str& techniqueName,
                        const Str& textureFileName)
{
    Mesh* mesh = 0;
    if (!m_meshes.TryGet(meshFileName.text, &mesh))
    {
        Str fullPath;
        fullPath.Format(L"%s\\%s", m_meshSetPath.text, meshFileName.text);
        mesh = new Mesh(fullPath);
        m_meshes.Add(meshFileName.text, mesh);
    }
    Texture* texture = 0;
    if (!m_textures.TryGet(textureFileName.text, &texture))
    {
        texture = new Texture(textureFileName, false);
        m_textures.Add(textureFileName.text, texture);
    }
    ObjectInfo* info = new ObjectInfo(mesh, texture, techniqueName);
    m_objects.Add(objectName.text, info);
}

// FUNCTION: CHESS 0x0105105f
long MeshMgr::OnCreateDevice(IDirect3DDevice9* device)
{
    m_deviceInitialized = true;
    Str message;
    if (m_shader.OnCreateDevice(device) < 0)
    {
        message.Format(L"MeshMgr::OnCreateDevice: Failed on [%s]", m_shader.text);
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
        return E_FAIL;
    }
    for (unsigned int i = 0; i < m_meshes.count; ++i)
    {
        Mesh* mesh = m_meshes.values[i];
        if (mesh->OnCreateDevice(device) < 0)
        {
            message.Format(L"MeshMgr::OnCreateDevice: Failed on [%s]", mesh->text);
            DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
            return E_FAIL;
        }
    }
    for (unsigned int i = 0; i < m_textures.count; ++i)
    {
        Texture* texture = m_textures.values[i];
        if (texture->OnCreateDevice(device) < 0)
        {
            message.Format(L"MeshMgr::OnCreateDevice: Failed on [%s]", texture->text);
            DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
            return E_FAIL;
        }
    }
    FillTechniqueHandles();
    return 0;
}

// FUNCTION: CHESS 0x01051193
void MeshMgr::OnFrameRender(const Str& objectName, IDirect3DDevice9* device, Texture& environment,
                            IDirect3DBaseTexture9* reflection, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                            const D3DXVECTOR3& translation, const D3DXQUATERNION& rotation, bool mirrorView,
                            bool useEnvironment, bool useReflections, float alpha, bool transparentPass)
{
    if (transparentPass)
    {
        if (alpha == 1.0f)
            return;
    }
    else
    {
        if (alpha != 1.0f)
            return;
    }
    ObjectInfo* info = 0;
    if (!m_objects.TryGet(objectName.text, &info))
        return;
    if (!info->m_pMesh)
        return;
    if (!info->m_pTexture)
        return;
    bool useNormal = useEnvironment;
    bool useEnv = useReflections;
    if (DXUTGetOverrideForceFallback())
    {
        useNormal = false;
        useEnv = false;
    }
    if (useNormal)
    {
        if (useEnv)
        {
            if (!info->m_handles[3])
                useEnv = false;
            if (!useEnv)
            {
                if (!info->m_handles[1])
                    useNormal = false;
            }
        }
        else
        {
            if (!info->m_handles[1])
                useNormal = false;
        }
    }
    if (!useNormal)
    {
        if (useEnv && !info->m_handles[2])
            useEnv = false;
    }
    m_shader.SetParameter("Alpha", alpha);
    m_shader.SetParameter("AlbedoTexture", info->m_pTexture->m_texture);
    m_shader.SetParameter("EnvTexture", environment.m_texture);
    m_shader.SetParameter("ReflTexture", reflection);
    if (useNormal)
    {
        if (useEnv)
            m_shader.Bind(info->m_handles[3]);
        else
            m_shader.Bind(info->m_handles[1]);
    }
    else if (useEnv)
    {
        m_shader.Bind(info->m_handles[2]);
    }
    else
    {
        m_shader.Bind(info->m_handles[0]);
    }
    info->m_pMesh->OnFrameRender(device, m_shader, view, projection, translation, rotation, mirrorView);
    m_shader.Unbind();
}

// FUNCTION: CHESS 0x010512d6
void MeshMgr::OnDestroyDevice()
{
    m_deviceInitialized = false;
    m_shader.OnDestroyDevice();
    for (unsigned int i = 0; i < m_meshes.count; ++i)
        m_meshes.values[i]->OnDestroyDevice();
    for (unsigned int j = 0; j < m_textures.count; ++j)
        m_textures.values[j]->OnDestroyDevice();
    ClearTechniqueHandles();
}

// FUNCTION: CHESS 0x01051320
void MeshMgr::ChangeTextureFile(IDirect3DDevice9* device, const Str& objectName, const Str& fileName)
{
    ObjectInfo* info = 0;
    if (m_objects.TryGet(objectName.text, &info))
    {
        if (info->m_pTexture)
            info->m_pTexture->ChangeFileName(device, fileName);
    }
}
