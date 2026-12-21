#include "managers.h"
#include "dialog.h"
#include <string.h>

extern const wchar_t* GAME_NAME;

// FUNCTION: CHESS 0x01038842
void DecalMgr::CreateDecalRadius(DecalVertex* vertices, const D3DXVECTOR3& center, float radius, float param)
{
    vertices[0].x = center.x - radius;
    vertices[0].y = center.y;
    vertices[0].z = center.z - radius;
    vertices[1].x = center.x + radius;
    vertices[1].y = center.y;
    vertices[1].z = center.z - radius;
    vertices[2].x = center.x - radius;
    vertices[2].y = center.y;
    vertices[2].z = center.z + radius;
    vertices[3].x = center.x + radius;
    vertices[3].y = center.y;
    vertices[3].z = center.z + radius;
    vertices[0].w = param;
    vertices[1].w = param;
    vertices[2].w = param;
    vertices[3].w = param;
}

// FUNCTION: CHESS 0x010388ef
long DecalMgr::OnCreateDevice(IDirect3DDevice9* device)
{
    m_initialized = true;
    for (unsigned int i = 0; i < m_sheets.count; ++i)
    {
        if (m_sheets.values[i]->OnCreateDevice(device, m_quickMode) < 0)
            return E_FAIL;
    }
    if (m_quickMode)
    {
        if (device->CreateVertexDeclaration(DecalVertexQuick::DeclElem, &m_pDecl) < 0)
            return E_FAIL;
    }
    else
    {
        if (device->CreateVertexDeclaration(DecalVertex::DeclElem, &m_pDecl) < 0)
            return E_FAIL;
        if (m_texture.OnCreateDevice(device) < 0)
            return E_FAIL;
    }
    if (m_shader.OnCreateDevice(device) < 0)
        return E_FAIL;
    const wchar_t* names[] = {m_quickMode ? L"TWorldDecalQuick" : L"TWorldDecal", L"TScreenDecal", L"TScreenDecalPoint",
                              L"TScreenDecalImmediate"};
    for (unsigned int i = 0; i < 4; ++i)
    {
        Str name(names[i]);
        m_techniques[i] = m_shader.GetTechniqueHandle(name);
    }
    return 0;
}

// FUNCTION: CHESS 0x01038a53
long DecalMgr::OnResetDevice(IDirect3DDevice9* device)
{
    if (m_shader.OnResetDevice(device) >= 0)
        return 0;
    Str message;
    message.Format(L"MeshMgr::OnResetDevice: Failed on [%s]", m_shader.text);
    DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
    return E_FAIL;
}

// FUNCTION: CHESS 0x01038ac8
void DecalMgr::RenderQuadImmediate(IDirect3DDevice9* device, IDirect3DBaseTexture9* texture, float x, float y,
                                   float width, float height)
{
    device->SetVertexDeclaration(m_pDecl);
    D3DXMATRIX world;
    D3DXMatrixIdentity(&world);
    m_shader.SetParameter("World", &world);
    m_shader.SetParameter("DecalTexture", texture);
    m_shader.SetParameter("GradientTexture", m_texture.m_texture);
    m_shader.Bind(m_techniques[3]);
    float vertices[36];
    float bottom = y - height;
    float right = x + width;
    vertices[0] = x;
    vertices[1] = y;
    vertices[2] = 0.0f;
    vertices[3] = 0.0f;
    vertices[4] = 0.0f;
    vertices[5] = 1.0f;
    vertices[6] = x;
    vertices[7] = bottom;
    vertices[8] = 0.0f;
    vertices[9] = 0.0f;
    vertices[10] = 1.0f;
    vertices[11] = 1.0f;
    vertices[12] = right;
    vertices[13] = y;
    vertices[14] = 0.0f;
    vertices[15] = 1.0f;
    vertices[16] = 0.0f;
    vertices[17] = 1.0f;
    vertices[18] = right;
    vertices[19] = y;
    vertices[20] = 0.0f;
    vertices[21] = 1.0f;
    vertices[22] = 0.0f;
    vertices[23] = 1.0f;
    vertices[24] = x;
    vertices[25] = bottom;
    vertices[26] = 0.0f;
    vertices[27] = 0.0f;
    vertices[28] = 1.0f;
    vertices[29] = 1.0f;
    vertices[30] = right;
    vertices[31] = bottom;
    vertices[32] = 0.0f;
    vertices[33] = 1.0f;
    vertices[34] = 1.0f;
    vertices[35] = 1.0f;
    device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 2, vertices, 24);
    m_shader.Unbind();
}

// FUNCTION: CHESS 0x01038cd6
void DecalMgr::OnDestroyDevice()
{
    m_initialized = false;
    for (unsigned int i = 0; i < m_sheets.count; ++i)
        m_sheets.values[i]->OnDestroyDevice();
    if (m_pDecl)
    {
        m_pDecl->Release();
        m_pDecl = 0;
    }
    m_texture.OnDestroyDevice();
    m_shader.OnDestroyDevice();
    m_techniques[0] = 0;
    m_techniques[1] = 0;
    m_techniques[2] = 0;
    m_techniques[3] = 0;
}

// FUNCTION: CHESS 0x01038d29
void DecalMgr::ChangeQuickMode(IDirect3DDevice9* device, bool quickMode)
{
    if (m_quickMode != quickMode)
    {
        OnDestroyDevice();
        m_quickMode = quickMode;
        OnCreateDevice(device);
    }
}

// FUNCTION: CHESS 0x01038d81
void DecalMgr::AddSheet(const Str& name, const Str& fileName, bool overlayPass, bool alternateTechnique)
{
    DecalSheet* sheet = new DecalSheet(fileName, overlayPass, alternateTechnique);
    m_sheets.Add(name.text, sheet);
    Str copy(name.text);
    m_sheetNames.Add(copy);
}

// FUNCTION: CHESS 0x01038df9
void DecalMgr::AddSection(const Str& sectionName, const Str& sheetName, float u1, float v1, float u2, float v2)
{
    DecalSheet* sheet = 0;
    if (m_sheets.TryGet(sheetName.text, &sheet))
    {
        DecalSection* section = new DecalSection(sheet, u1, v1, u2, v2);
        m_sections.Add(sectionName.text, section);
    }
}

// FUNCTION: CHESS 0x01038e69
void DecalMgr::AddQuad(const Str& name, const DecalVertex& vertex1, const DecalVertex& vertex2,
                       const DecalVertex& vertex3, const DecalVertex& vertex4)
{
    DecalSection* section = 0;
    if (!m_sections.TryGet(name.text, &section))
        return;
    DecalSheet* sheet = section->m_pSheet;
    DecalVertex topLeft = vertex1;
    topLeft.u = section->m_u1;
    topLeft.v = section->m_v1;
    DecalVertex topRight = vertex2;
    topRight.u = section->m_u2;
    topRight.v = section->m_v1;
    DecalVertex bottomLeft = vertex3;
    bottomLeft.u = section->m_u1;
    bottomLeft.v = section->m_v2;
    DecalVertex bottomRight = vertex4;
    bottomRight.u = section->m_u2;
    bottomRight.v = section->m_v2;
    int count = sheet->m_vertexCount;
    if (count + 6 < 256)
    {
        if (m_quickMode)
        {
            if (sheet->m_vertexDataQuick)
            {
                DecalVertexQuick* out = reinterpret_cast<DecalVertexQuick*>(sheet->m_vertexDataQuick);
                out[count + 0] = DecalVertexQuick(topLeft);
                out[count + 1] = DecalVertexQuick(bottomLeft);
                out[count + 2] = DecalVertexQuick(topRight);
                out[count + 3] = DecalVertexQuick(topRight);
                out[count + 4] = DecalVertexQuick(bottomLeft);
                out[count + 5] = DecalVertexQuick(bottomRight);
            }
        }
        else
        {
            if (sheet->m_vertexDataStandard)
            {
                DecalVertex* out = reinterpret_cast<DecalVertex*>(sheet->m_vertexDataStandard);
                out[count + 0] = topLeft;
                out[count + 1] = bottomLeft;
                out[count + 2] = topRight;
                out[count + 3] = topRight;
                out[count + 4] = bottomLeft;
                out[count + 5] = bottomRight;
            }
        }
        sheet->m_vertexCount += 6;
    }
}

// FUNCTION: CHESS 0x0103904d
void DecalMgr::AddDecal(const Str& name, int tileX, int tileY)
{
    float x0 = static_cast<float>(static_cast<double>(tileX) * 5.0 - 20.0);
    float x1 = static_cast<float>(static_cast<double>(tileX) * 5.0 - 15.0);
    float y0 = static_cast<float>(static_cast<double>(tileY) * 5.0 - 20.0);
    float y1 = static_cast<float>(static_cast<double>(tileY) * 5.0 - 15.0);
    DecalVertex topLeft = {x0, 0.0f, y0, 0.0f, 0.0f, 1.0f};
    DecalVertex topRight = {x1, 0.0f, y0, 0.0f, 0.0f, 1.0f};
    DecalVertex bottomLeft = {x0, 0.0f, y1, 0.0f, 0.0f, 1.0f};
    DecalVertex bottomRight = {x1, 0.0f, y1, 0.0f, 0.0f, 1.0f};
    AddQuad(name, topLeft, topRight, bottomLeft, bottomRight);
}

// FUNCTION: CHESS 0x01039123
void DecalMgr::ChangeSheetFile(IDirect3DDevice9* device, const Str& name, const Str& fileName)
{
    DecalSheet* sheet = 0;
    if (m_sheets.TryGet(name.text, &sheet))
        sheet->ChangeFileName(device, fileName);
}

// FUNCTION: CHESS 0x01039156
void DecalMgr::OnFrameRender(IDirect3DDevice9* device, const D3DXMATRIX& view, const D3DXMATRIX& projection,
                             bool overlayPass)
{
    D3DXMATRIX world;
    D3DXMatrixIdentity(&world);
    m_shader.SetParameter("World", &world);
    m_shader.SetParameter("View", &view);
    m_shader.SetParameter("Projection", &projection);
    device->SetVertexDeclaration(m_pDecl);
    for (int i = 0; i < m_sheetNames.GetSize(); ++i)
    {
        DecalSheet* sheet = 0;
        if (!m_sheets.TryGet(m_sheetNames.GetAt(i).text, &sheet))
            continue;
        if (sheet->m_overlayPass != overlayPass)
            continue;
        if (!sheet->m_vertexCount)
            continue;
        int stride = m_quickMode ? 20 : 24;
        UINT size = sheet->m_vertexCount * stride;
        void* data = 0;
        if (sheet->m_pVertexBuffer->Lock(0, size, &data, 0) >= 0)
        {
            if (m_quickMode)
                memcpy(data, sheet->m_vertexDataQuick, size);
            else
                memcpy(data, sheet->m_vertexDataStandard, size);
            sheet->m_pVertexBuffer->Unlock();
            m_shader.SetParameter("DecalTexture", sheet->m_texture);
            if (!m_quickMode || sheet->m_overlayPass)
                m_shader.SetParameter("GradientTexture", m_texture.m_texture);
            device->SetStreamSource(0, sheet->m_pVertexBuffer, 0, stride);
            if (sheet->m_overlayPass)
            {
                if (sheet->m_alternateTechnique)
                    m_shader.Bind(m_techniques[2]);
                else
                    m_shader.Bind(m_techniques[1]);
            }
            else
            {
                m_shader.Bind(m_techniques[0]);
            }
            device->DrawPrimitive(D3DPT_TRIANGLELIST, 0, sheet->m_vertexCount / 3);
            m_shader.Unbind();
        }
        sheet->m_vertexCount = 0;
    }
}

// FUNCTION: CHESS 0x01039325
void DecalMgr::AddSectionAndSheet(const Str& name, const Str& fileName, bool overlayPass, bool alternateTechnique)
{
    AddSheet(name, fileName, overlayPass, alternateTechnique);
    AddSection(name, name, 0.0f, 0.0f, 1.0f, 1.0f);
}

// FUNCTION: CHESS 0x01039366
DecalMgr::DecalMgr()
    : m_quickMode(false), m_sheets(16), m_sections(16), m_pDecl(0), m_texture(Str(L"Media\\Gradient.dds"), false),
      m_shader(Str(L"Media\\Shaders\\decal.fx"))
{
    m_techniques[0] = 0;
    m_techniques[1] = 0;
    m_techniques[2] = 0;
    m_techniques[3] = 0;
    m_quickMode = false;
}

// FUNCTION: CHESS 0x0103940c
DecalMgr::~DecalMgr()
{
    for (unsigned int i = 0; i < m_sheets.count; ++i)
    {
        DecalSheet* sheet = m_sheets.values[i];
        delete sheet;
    }
    for (unsigned int j = 0; j < m_sections.count; ++j)
        operator delete(m_sections.values[j]);
}
