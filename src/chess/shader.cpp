#include "shader.h"
#include <stdlib.h>
#include "dxut_shared.h"
#include "mesh.h"
#include "dialog.h"
#include <string.h>
#include <wchar.h>

extern const wchar_t* GAME_NAME;

// FUNCTION: CHESS 0x010536fb
Shader::Shader(const Str& source) : Str(source)
{
    m_pEffect = 0;
    m_bound = false;
}

// FUNCTION: CHESS 0x0105371a
long Shader::OnResetDevice(IDirect3DDevice9* device)
{
    return m_pEffect->OnResetDevice();
}

// FUNCTION: CHESS 0x01053729
void Shader::OnLostDevice()
{
    m_pEffect->OnLostDevice();
}

// FUNCTION: CHESS 0x01053736
void Shader::OnDestroyDevice()
{
    if (m_pEffect)
    {
        m_pEffect->Release();
        m_pEffect = 0;
    }
}

// FUNCTION: CHESS 0x0105374e
void Shader::Bind(const char* name)
{
    m_bound = true;
    m_pEffect->SetTechnique(name);
    UINT passes;
    m_pEffect->Begin(&passes, 1);
    m_pEffect->BeginPass(0);
}

// FUNCTION: CHESS 0x0105378e
void Shader::Unbind()
{
    m_bound = false;
    m_pEffect->EndPass();
    m_pEffect->End();
}

// FUNCTION: CHESS 0x010537b1
void Shader::CommitChanges()
{
    m_pEffect->CommitChanges();
}

// FUNCTION: CHESS 0x010537be
bool Shader::IsValid(const char* name)
{
    if (m_pEffect->ValidateTechnique(name) >= 0)
        return true;
    return false;
}

Shader::~Shader() {}
// FUNCTION: CHESS 0x010537db
void Shader::SetParameter(const char* name, float value)
{
    D3DXHANDLE handle = m_pEffect->GetParameterByName(0, name);
    m_pEffect->SetFloat(handle, value);
}

// FUNCTION: CHESS 0x01053807
void Shader::SetParameter(const char* name, const D3DXMATRIX* value)
{
    D3DXHANDLE handle = m_pEffect->GetParameterByName(0, name);
    m_pEffect->SetMatrix(handle, value);
}

// FUNCTION: CHESS 0x01053832
void Shader::SetParameter(const char* name, IDirect3DBaseTexture9* value)
{
    D3DXHANDLE handle = m_pEffect->GetParameterByName(0, name);
    m_pEffect->SetTexture(handle, value);
}

// FUNCTION: CHESS 0x01053934
long Shader::OnCreateDevice(IDirect3DDevice9* device)
{
    FileMgrBuffer buffer;
    buffer.m_pData = 0;
    buffer.m_nSize = 0;
    Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(*this, buffer);
    if (!buffer.m_pData)
        return E_FAIL;
    ID3DXIncludeFromMemory include;
    ID3DXBuffer* errors = 0;
    long hr = D3DXCreateEffect(device, buffer.m_pData, buffer.m_nSize, 0, &include,
                               D3DXSHADER_ENABLE_BACKWARDS_COMPATIBILITY, 0, &m_pEffect, &errors);
    if (hr < 0)
    {
        Str message;
        Str format(0x93);
        message.Format(format.text, text);
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
        if (errors)
        {
            const char* errorText = static_cast<const char*>(errors->GetBufferPointer());
            size_t length = strlen(errorText);
            wchar_t* wide = static_cast<wchar_t*>(operator new[](2 * (length + 1)));
            size_t converted;
            mbstowcs_s(&converted, wide, length + 1, errorText, length + 1);
            DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, wide, true);
            operator delete[](wide);
            if (errors)
            {
                errors->Release();
                errors = 0;
            }
        }
        return E_FAIL;
    }
    if (errors)
    {
        errors->Release();
        errors = 0;
    }
    return 0;
}

// FUNCTION: CHESS 0x01053ab8
bool Shader::ChangeFileName(IDirect3DDevice9* device, const Str& fileName)
{
    if (Str::Equals(fileName))
        return false;
    Str::operator=(fileName);
    OnLostDevice();
    OnDestroyDevice();
    OnCreateDevice(device);
    OnResetDevice(device);
    return true;
}
// FUNCTION: CHESS 0x01053b03
const char* Shader::GetTechniqueHandle(const Str& techniqueName)
{
    char buffer[1024];
    size_t converted;
    wcstombs_s(&converted, buffer, 0x400, techniqueName.text, techniqueName.length + 1);
    return m_pEffect->GetTechniqueByName(buffer);
}
