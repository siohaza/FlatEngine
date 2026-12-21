#include "texture.h"
#include "dxut_shared.h"
#include "dialog.h"
#include <wchar.h>

extern const wchar_t* GAME_NAME;

static void __cdecl DebugLog(const wchar_t* format, ...) {}

// FUNCTION: CHESS 0x010505c5
Texture::~Texture() {}

// FUNCTION: CHESS 0x01053b60
Texture::Texture(const Str& source, bool cubeMap) : Str(source)
{
    m_texture = 0;
    m_cubeMap = cubeMap;
}

// FUNCTION: CHESS 0x01053b81
void Texture::OnDestroyDevice()
{
    if (m_texture)
    {
        m_texture->Release();
        m_texture = 0;
    }
}

// FUNCTION: CHESS 0x01053b99
long Texture::OnCreateDevice(IDirect3DDevice9* device)
{
    DebugLog(L"Texture::OnCreateDevice: loading [%s]...", text);
    FileMgrBuffer buffer;
    buffer.m_pData = 0;
    buffer.m_nSize = 0;
    Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(*this, buffer);
    if (!buffer.m_pData)
    {
        Str message;
        Str format(0x94);
        message.Format(format.text, text);
        DialogHelper::ShowMessageBox(0, 0, 1, MAKEINTRESOURCEW(0xFFFE), GAME_NAME, message.text, true);
        return E_FAIL;
    }
    if (!m_cubeMap)
    {
        IDirect3DTexture9* texture = 0;
        if (TextureLoader::CreateTextureFromFileInMemory(device, buffer.m_pData, buffer.m_nSize, &texture, 0, 0) < 0)
        {
            DebugLog(L"FAILED!\n");
            return E_FAIL;
        }
        m_texture = texture;
    }
    else
    {
        IDirect3DCubeTexture9* texture = 0;
        if (TextureLoader::CreateCubeTextureFromFileInMemory(device, buffer.m_pData, buffer.m_nSize, &texture, 0) < 0)
        {
            DebugLog(L"FAILED!\n");
            return E_FAIL;
        }
        m_texture = reinterpret_cast<IDirect3DTexture9*>(texture);
    }
    DebugLog(L"done.\n");
    return 0;
}

// FUNCTION: CHESS 0x01053cdb
void Texture::ChangeFileName(IDirect3DDevice9* device, const Str& fileName)
{
    if (!Str::Equals(fileName))
    {
        Str::operator=(fileName);
        OnDestroyDevice();
        OnCreateDevice(device);
    }
}
