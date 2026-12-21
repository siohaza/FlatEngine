#include "dxut_ui.h"
#include <d3dx9core.h>

static DWORD DXUTColorFromFloat(double value)
{
    int result = 255;
    if (value < 1.0)
    {
        if (value > 0.0)
            result = static_cast<int>(value * 255.0 + 0.5);
        else
            result = 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01043def
long CDXUTDialog::DrawSprite(CDXUTElement* element, RECT* rect)
{
    if (element->m_TextureColor.m_CurrentColor.a == 0.0f)
        return 0;
    RECT rc = *rect;
    OffsetRect(&rc, m_rcClient.left, m_rcClient.top);
    if (m_bCaption)
        OffsetRect(&rc, 0, m_nCaptionHeight);
    DXUTTextureNode* texture = GetTexture(element->m_iTexture);
    if (!texture)
        return E_FAIL;
    D3DXMATRIX matrix;
    float scaleX = static_cast<float>(rc.right - rc.left) /
                   static_cast<float>(element->m_rcTexture.right - element->m_rcTexture.left);
    float scaleY = static_cast<float>(rc.bottom - rc.top) /
                   static_cast<float>(element->m_rcTexture.bottom - element->m_rcTexture.top);
    D3DXMatrixScaling(&matrix, scaleX, scaleY, 1.0f);
    m_pResourceManager->m_pSprite->SetTransform(&matrix);
    D3DXVECTOR3 position(static_cast<float>(rc.left) / scaleX, static_cast<float>(rc.top) / scaleY, 0.0f);
    int r = DXUTColorFromFloat(element->m_TextureColor.m_CurrentColor.r);
    int g = DXUTColorFromFloat(element->m_TextureColor.m_CurrentColor.g);
    int b = DXUTColorFromFloat(element->m_TextureColor.m_CurrentColor.b);
    int a = DXUTColorFromFloat(element->m_TextureColor.m_CurrentColor.a);
    DWORD color =
        static_cast<DWORD>(a) << 24 | static_cast<DWORD>(r) << 16 | static_cast<DWORD>(g) << 8 | static_cast<DWORD>(b);
    return m_pResourceManager->m_pSprite->Draw(texture->m_pTexture, &element->m_rcTexture, 0, &position, color);
}

// FUNCTION: CHESS 0x0104403b
long CDXUTDialog::DrawTextW(const wchar_t* text, CDXUTElement* element, RECT* rect, bool shadow, int noSizeChange)
{
    if (element->m_FontColor.m_CurrentColor.a == 0.0f)
        return 0;
    RECT rc = *rect;
    OffsetRect(&rc, m_rcClient.left, m_rcClient.top);
    if (m_bCaption)
        OffsetRect(&rc, 0, m_nCaptionHeight);
    D3DXMATRIX matrix;
    D3DXMatrixIdentity(&matrix);
    ID3DXSprite* sprite = m_pResourceManager->m_pSprite;
    sprite->SetTransform(&matrix);
    DXUTFontNode* node = GetFont(element->m_iFont);
    if (shadow)
    {
        RECT shadowRect = rc;
        OffsetRect(&shadowRect, 1, 1);
        int alpha = static_cast<int>(element->m_FontColor.m_CurrentColor.a * 255.0);
        long result = node->m_pFont->DrawTextW(sprite, text, noSizeChange, &shadowRect, element->m_dwFontColor,
                                               static_cast<DWORD>(alpha) << 24);
        if (result < 0)
            return result;
    }
    int r = DXUTColorFromFloat(element->m_FontColor.m_CurrentColor.r);
    int g = DXUTColorFromFloat(element->m_FontColor.m_CurrentColor.g);
    int b = DXUTColorFromFloat(element->m_FontColor.m_CurrentColor.b);
    int a = DXUTColorFromFloat(element->m_FontColor.m_CurrentColor.a);
    DWORD color =
        static_cast<DWORD>(a) << 24 | static_cast<DWORD>(r) << 16 | static_cast<DWORD>(g) << 8 | static_cast<DWORD>(b);
    long result = node->m_pFont->DrawTextW(sprite, text, noSizeChange, &rc, element->m_dwFontColor, color);
    if (result < 0)
        return result;
    return 0;
}
