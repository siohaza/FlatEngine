#include "dxut_ui.h"
#include "dxut.h"
#include "dxut_ime.h"
#include "dxut_shared.h"
#include <d3dx9core.h>
#include <wchar.h>
#include <string.h>
IDirect3DDevice9* __stdcall DXUTGetD3DDevice();

// FUNCTION: CHESS 0x01042785
long CDXUTDialogResourceManager::OnResetDevice()
{
    for (int i = 0; i < m_fonts.GetSize(); ++i)
    {
        DXUTFontNode* node = m_fonts.GetAt(i);
        if (node->m_pFont)
            node->m_pFont->OnResetDevice();
    }
    if (m_pSprite)
        m_pSprite->OnResetDevice();
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    long result = device->CreateStateBlock(D3DSBT_ALL, &m_pStateBlock);
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x010427d9
void CDXUTDialogResourceManager::OnLostDevice()
{
    for (int i = 0; i < m_fonts.GetSize(); ++i)
    {
        DXUTFontNode* node = m_fonts.GetAt(i);
        if (node->m_pFont)
            node->m_pFont->OnLostDevice();
    }
    if (m_pSprite)
        m_pSprite->OnLostDevice();
    if (m_pStateBlock)
    {
        m_pStateBlock->Release();
        m_pStateBlock = 0;
    }
}

// FUNCTION: CHESS 0x01042823
void CDXUTDialogResourceManager::OnDestroyDevice()
{
    m_pD3DDevice = 0;
    for (int i = 0; i < m_fonts.GetSize(); ++i)
    {
        DXUTFontNode* node = m_fonts.GetAt(i);
        if (node->m_pFont)
        {
            node->m_pFont->Release();
            node->m_pFont = 0;
        }
    }
    for (int i = 0; i < m_textures.GetSize(); ++i)
    {
        DXUTTextureNode* node = m_textures.GetAt(i);
        if (node->m_pTexture)
        {
            node->m_pTexture->Release();
            node->m_pTexture = 0;
        }
    }
    if (m_pSprite)
    {
        m_pSprite->Release();
        m_pSprite = 0;
    }
}

// FUNCTION: CHESS 0x01042a7a
int CDXUTDialogResourceManager::CreateFontW(unsigned int index)
{
    DXUTFontNode* node = m_fonts.GetAt(index);
    if (node->m_pFont)
    {
        node->m_pFont->Release();
        node->m_pFont = 0;
    }
    long result = D3DXCreateFontW(m_pD3DDevice, node->m_nHeight, 0, node->m_nWeight, 1, FALSE, DEFAULT_CHARSET,
                                  OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, node->m_strFont,
                                  &node->m_pFont);
    if (result < 0)
        return result;
    return 0;
}

// FUNCTION: CHESS 0x01042ad2
int CDXUTDialogResourceManager::CreateTexture(unsigned int index)
{
    DXUTTextureNode* node = m_textures.GetAt(index);
    if (!node->m_strFilename[0])
        return 0;
    FileMgrBuffer buffer = {0, 0};
    Str filename(node->m_strFilename);
    Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(filename, buffer);
    if (!buffer.m_pData)
        return 0;
    unsigned int height = 0;
    long result =
        TextureLoader::CreateTextureFromFileInMemory(m_pD3DDevice, buffer.m_pData, buffer.m_nSize, &node->m_pTexture,
                                                     reinterpret_cast<unsigned int*>(&index), &height);
    if (result >= 0)
    {
        node->m_nWidth = index;
        node->m_nHeight = height;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01043a03
long CDXUTDialogResourceManager::OnCreateDevice(IDirect3DDevice9* device)
{
    m_pD3DDevice = device;
    for (int i = 0; i < m_fonts.GetSize(); ++i)
    {
        long result = CreateFontW(i);
        if (result < 0)
            return result;
    }
    for (int i = 0; i < m_textures.GetSize(); ++i)
    {
        long result = CreateTexture(i);
        if (result < 0)
            return result;
    }
    long result = D3DXCreateSprite(device, &m_pSprite);
    if (result >= 0)
    {
        CDXUTIMEEditBox::StaticOnCreateDevice();
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01043a61
bool CDXUTDialogResourceManager::RegisterDialog(CDXUTDialog* dialog)
{
    for (int i = 0; i < m_dialogs.GetSize(); ++i)
    {
        if (m_dialogs.GetAt(i) == dialog)
            return true;
    }
    if (m_dialogs.Add(dialog) >= 0)
    {
        int count = m_dialogs.GetSize();
        if (count > 1)
            m_dialogs.GetAt(count - 2)->SetNextDialog(dialog);
        m_dialogs.GetAt(count - 1)->SetNextDialog(m_dialogs.GetAt(0));
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x01043acd
void CDXUTDialogResourceManager::EnableKeyboardInputForAllDialogs()
{
    for (int i = 0; i < m_dialogs.GetSize(); ++i)
        m_dialogs.GetAt(i)->m_bKeyboardInputEnabled = true;
}

// FUNCTION: CHESS 0x01043b4b
int CDXUTDialogResourceManager::AddFont(const wchar_t* name, long height, long weight)
{
    for (int i = 0; i < m_fonts.GetSize(); ++i)
    {
        DXUTFontNode* node = m_fonts.GetAt(i);
        if (!_wcsnicmp(node->m_strFont, name, 0x103) && node->m_nHeight == height && node->m_nWeight == weight)
            return i;
    }
    DXUTFontNode* node = new DXUTFontNode();
    if (!node)
        return -1;
    memset(node, 0, sizeof(DXUTFontNode));
    wcscpy_s(node->m_strFont, 0x104, name);
    node->m_nHeight = height;
    node->m_nWeight = weight;
    m_fonts.Add(node);
    int index = m_fonts.GetSize() - 1;
    if (m_pD3DDevice)
        CreateFontW(index);
    return index;
}

// FUNCTION: CHESS 0x01043cb4
int CDXUTDialogResourceManager::AddTexture(const wchar_t* filename)
{
    for (int i = 0; i < m_textures.GetSize(); ++i)
    {
        DXUTTextureNode* node = m_textures.GetAt(i);
        if (!_wcsnicmp(node->m_strFilename, filename, 0x103))
            return i;
    }
    DXUTTextureNode* node = new DXUTTextureNode();
    if (!node)
        return -1;
    memset(node, 0, sizeof(DXUTTextureNode));
    wcscpy_s(node->m_strFilename, 0x104, filename);
    m_textures.Add(node);
    int index = m_textures.GetSize() - 1;
    if (m_pD3DDevice)
        CreateTexture(index);
    return index;
}

// FUNCTION: CHESS 0x01046af2
CDXUTDialogResourceManager::CDXUTDialogResourceManager()
{
    m_pStateBlock = 0;
    m_pSprite = 0;
    m_pD3DDevice = 0;
}

// FUNCTION: CHESS 0x01046b1a
CDXUTDialogResourceManager::~CDXUTDialogResourceManager()
{
    for (int i = 0; i < m_fonts.GetSize(); ++i)
        delete m_fonts.GetAt(i);
    m_fonts.SetSize(0);
    for (int i = 0; i < m_textures.GetSize(); ++i)
        delete m_textures.GetAt(i);
    m_textures.SetSize(0);
    CUniBuffer::Uninitialize();
    CDXUTIMEEditBox::Uninitialize();
}

// FUNCTION: CHESS 0x01046ba4
bool CDXUTDialogResourceManager::MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)hWnd;
    return CDXUTIMEEditBox::StaticMsgProc(message, wParam, lParam);
}
