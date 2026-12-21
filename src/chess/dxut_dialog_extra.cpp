#include "dxut_ui.h"
#include <wchar.h>

// FUNCTION: CHESS 0x01043c1a
long CDXUTDialog::SetFont(unsigned int index, const wchar_t* fontName, long height, long weight)
{
    if (!m_pResourceManager)
        return E_FAIL;
    if (m_fontIndices.GetSize() <= index)
    {
        int font = -1;
        for (unsigned int i = m_fontIndices.GetSize(); i <= index; ++i)
            m_fontIndices.Add(font);
    }
    int font = m_pResourceManager->AddFont(fontName, height, weight);
    m_fontIndices.SetAt(index, font);
    return 0;
}

// FUNCTION: CHESS 0x01043c8f
DXUTFontNode* CDXUTDialog::GetFont(unsigned int index)
{
    if (!m_pResourceManager)
        return 0;
    return m_pResourceManager->m_fonts.GetAt(m_fontIndices.GetAt(index));
}

// FUNCTION: CHESS 0x01043d5b
long CDXUTDialog::SetTexture(unsigned int index, const wchar_t* filename)
{
    if (!m_pResourceManager)
        return E_FAIL;
    if (m_textureIndices.GetSize() <= index)
    {
        int texture = -1;
        for (unsigned int i = m_textureIndices.GetSize(); i <= index; ++i)
            m_textureIndices.Add(texture);
    }
    int texture = m_pResourceManager->AddTexture(filename);
    m_textureIndices.SetAt(index, texture);
    return 0;
}

// FUNCTION: CHESS 0x01043dca
DXUTTextureNode* CDXUTDialog::GetTexture(unsigned int index)
{
    if (!m_pResourceManager)
        return 0;
    return m_pResourceManager->m_textures.GetAt(m_textureIndices.GetAt(index));
}

// FUNCTION: CHESS 0x01045d15
void CDXUTDialog::InitDefaultElements()
{
    SetTexture(0, L"Media\\DXUTControls.dds");
    SetFont(0, L"Arial", 14, 400);

    CDXUTElement element;
    RECT rc;

    m_element.SetFont(0, 0xFFFFFFFF, 5);
    SetRect(&rc, 17, 269, 241, 287);
    m_element.SetTexture(0, &rc, 0xFFFFFFFF);
    m_element.m_TextureColor.SetState(0, 0xFFFFFFFF);
    m_element.m_FontColor.SetState(0, 0xFFFFFFFF);
    m_element.SetFont(0, 0xFFFFFFFF, 4);
    m_element.m_TextureColor.Blend(0, 10.0f, 0.7f);
    m_element.m_FontColor.Blend(0, 10.0f, 0.7f);

    element.SetFont(0, 0xFFFFFFFF, 5);
    element.m_FontColor.SetState(1, 0xC8C8C8C8);
    SetDefaultElement(1, 0, &element);

    SetRect(&rc, 0, 0, 136, 54);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 5);
    element.m_TextureColor.SetState(0, 0x96FFFFFF);
    element.m_TextureColor.SetState(5, 0xC8FFFFFF);
    element.m_FontColor.SetState(4, 0xFF000000);
    SetDefaultElement(0, 0, &element);

    SetRect(&rc, 136, 0, 272, 54);
    element.SetTexture(0, &rc, 0x00FFFFFF);
    element.m_TextureColor.SetState(4, 0xA0FFFFFF);
    element.m_TextureColor.SetState(5, 0x3C000000);
    element.m_TextureColor.SetState(3, 0x1EFFFFFF);
    SetDefaultElement(0, 1, &element);

    SetRect(&rc, 0, 54, 27, 81);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 4);
    element.m_TextureColor.SetState(5, 0xFFFFFFFF);
    element.m_FontColor.SetState(1, 0xC8C8C8C8);
    element.m_TextureColor.SetState(0, 0x96FFFFFF);
    element.m_TextureColor.SetState(3, 0xC8FFFFFF);
    SetDefaultElement(2, 0, &element);

    SetRect(&rc, 27, 54, 54, 81);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(2, 1, &element);

    SetRect(&rc, 54, 54, 81, 81);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 4);
    element.m_TextureColor.SetState(5, 0xFFFFFFFF);
    element.m_FontColor.SetState(1, 0xC8C8C8C8);
    element.m_TextureColor.SetState(0, 0x96FFFFFF);
    element.m_TextureColor.SetState(3, 0xC8FFFFFF);
    SetDefaultElement(3, 0, &element);

    SetRect(&rc, 81, 54, 108, 81);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(3, 1, &element);

    SetRect(&rc, 7, 81, 247, 123);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 5);
    element.m_TextureColor.SetState(0, 0x96C8C8C8);
    element.m_TextureColor.SetState(3, 0xAAE6E6E6);
    element.m_TextureColor.SetState(1, 0x46C8C8C8);
    element.m_FontColor.SetState(4, 0xFF000000);
    element.m_FontColor.SetState(5, 0xFF000000);
    element.m_FontColor.SetState(1, 0xC8C8C8C8);
    SetDefaultElement(4, 0, &element);

    SetRect(&rc, 272, 0, 325, 49);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.m_TextureColor.SetState(0, 0x96FFFFFF);
    element.m_TextureColor.SetState(5, 0xFF969696);
    element.m_TextureColor.SetState(3, 0xC8FFFFFF);
    element.m_TextureColor.SetState(1, 0x46FFFFFF);
    SetDefaultElement(4, 1, &element);

    SetRect(&rc, 7, 123, 241, 265);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFF000000, 0);
    SetDefaultElement(4, 2, &element);

    SetRect(&rc, 7, 266, 241, 289);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 0);
    SetDefaultElement(4, 3, &element);

    SetRect(&rc, 1, 290, 280, 331);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.m_TextureColor.SetState(0, 0x96FFFFFF);
    element.m_TextureColor.SetState(3, 0xC8FFFFFF);
    element.m_TextureColor.SetState(1, 0x46FFFFFF);
    SetDefaultElement(5, 0, &element);

    SetRect(&rc, 248, 55, 289, 96);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(5, 1, &element);

    SetRect(&rc, 243, 144, 265, 155);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.m_TextureColor.SetState(1, 0xFFC8C8C8);
    SetDefaultElement(9, 0, &element);

    SetRect(&rc, 243, 124, 265, 144);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.m_TextureColor.SetState(1, 0xFFC8C8C8);
    SetDefaultElement(9, 1, &element);

    SetRect(&rc, 243, 155, 265, 176);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.m_TextureColor.SetState(1, 0xFFC8C8C8);
    SetDefaultElement(9, 2, &element);

    SetRect(&rc, 266, 123, 286, 167);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(9, 3, &element);

    element.SetFont(0, 0xFF000000, 0);
    SetRect(&rc, 14, 90, 241, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 0, &element);

    SetRect(&rc, 8, 82, 14, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 1, &element);

    SetRect(&rc, 14, 82, 241, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 2, &element);

    SetRect(&rc, 241, 82, 246, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 3, &element);

    SetRect(&rc, 8, 90, 14, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 4, &element);

    SetRect(&rc, 241, 90, 246, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 5, &element);

    SetRect(&rc, 8, 113, 14, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 6, &element);

    SetRect(&rc, 14, 113, 241, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 7, &element);

    SetRect(&rc, 241, 113, 246, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(6, 8, &element);

    element.SetFont(0, 0xFF000000, 0);
    SetRect(&rc, 14, 90, 241, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 0, &element);

    SetRect(&rc, 8, 82, 14, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 1, &element);

    SetRect(&rc, 14, 82, 241, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 2, &element);

    SetRect(&rc, 241, 82, 246, 90);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 3, &element);

    SetRect(&rc, 8, 90, 14, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 4, &element);

    SetRect(&rc, 241, 90, 246, 113);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 5, &element);

    SetRect(&rc, 8, 113, 14, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 6, &element);

    SetRect(&rc, 14, 113, 241, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 7, &element);

    SetRect(&rc, 241, 113, 246, 121);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    SetDefaultElement(7, 8, &element);

    SetRect(&rc, 0, 0, 136, 54);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFF000000, 5);
    SetDefaultElement(7, 9, &element);

    SetRect(&rc, 13, 124, 241, 265);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFF000000, 0);
    SetDefaultElement(8, 0, &element);

    SetRect(&rc, 17, 269, 241, 287);
    element.SetTexture(0, &rc, 0xFFFFFFFF);
    element.SetFont(0, 0xFFFFFFFF, 0);
    SetDefaultElement(8, 1, &element);
}
// FUNCTION: CHESS 0x0104696e
CDXUTDialog::CDXUTDialog()
{
    m_fLastRefreshTime = 0.0;
    m_rcClient.left = 0;
    m_rcClient.top = 0;
    m_rcClient.right = 0;
    m_rcClient.bottom = 0;
    m_pResourceManager = 0;
    m_dwBackgroundColors[0] = 0;
    m_dwBackgroundColors[1] = 0;
    m_dwBackgroundColors[2] = 0;
    m_dwBackgroundColors[3] = 0;
    m_pCallback = 0;
    m_pCallbackUserContext = 0;
    m_nCaptionHeight = 18;
    m_pControlMouseOver = 0;
    m_bVisible = true;
    m_bCaption = false;
    m_bMinimized = false;
    m_szTitle[0] = 0;
    m_dwSpareState = 0xFFFF;
    m_bEventDispatchEnabled = false;
    m_bKeyboardInputEnabled = false;
    m_bMouseInputEnabled = true;
    m_pNextDialog = this;
    m_pPreviousDialog = this;
}

// FUNCTION: CHESS 0x01046a29
CDXUTDialog::~CDXUTDialog()
{
    RemoveAllControls();
    m_controls.SetSize(0);
    m_fontIndices.SetSize(0);
    for (int i = 0; i < m_defaultElements.GetSize(); ++i)
        delete m_defaultElements.GetAt(i);
    m_defaultElements.SetSize(0);
    m_textureIndices.SetSize(0);
}

// FUNCTION: CHESS 0x01046ac9
void CDXUTDialog::Init(CDXUTDialogResourceManager* resourceManager, bool registerDialog)
{
    m_pResourceManager = resourceManager;
    if (registerDialog)
        resourceManager->RegisterDialog(this);
    InitDefaultElements();
}

// FUNCTION: CHESS 0x01046e63
long CDXUTDialog::AddStatic(int id, const wchar_t* text, int x, int y, int width, int height, bool isDefault,
                            CDXUTStatic** outStatic)
{
    CDXUTStatic* control = new CDXUTStatic(this);
    if (outStatic)
        *outStatic = control;
    if (!control)
        return E_OUTOFMEMORY;
    long result = AddControl(control);
    if (result >= 0)
    {
        control->m_ID = id;
        control->SetText(text);
        control->SetLocation(x, y);
        control->SetSize(width, height);
        control->m_bIsDefault = isDefault;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01046ef3
long CDXUTDialog::AddButton(int id, const wchar_t* text, int x, int y, int width, int height, unsigned int hotkey,
                            bool isDefault, CDXUTButton** outButton)
{
    CDXUTButton* control = new CDXUTButton(this);
    if (outButton)
        *outButton = control;
    if (!control)
        return E_OUTOFMEMORY;
    long result = AddControl(control);
    if (result >= 0)
    {
        control->m_ID = id;
        control->SetText(text);
        control->SetLocation(x, y);
        control->SetSize(width, height);
        control->m_dwHotkey = hotkey;
        control->m_bIsDefault = isDefault;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01046f89
long CDXUTDialog::AddCheckBox(int id, const wchar_t* text, int x, int y, int width, int height, bool checked,
                              unsigned int hotkey, bool isDefault, CDXUTCheckBox** outCheckBox)
{
    CDXUTCheckBox* control = new CDXUTCheckBox(this);
    if (outCheckBox)
        *outCheckBox = control;
    if (!control)
        return E_OUTOFMEMORY;
    long result = AddControl(control);
    if (result >= 0)
    {
        control->m_ID = id;
        control->SetText(text);
        control->SetLocation(x, y);
        control->SetSize(width, height);
        control->m_dwHotkey = hotkey;
        control->m_bIsDefault = isDefault;
        control->SetCheckedInternal(checked, false);
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x01047157
long CDXUTDialog::AddComboBox(int id, int x, int y, int width, int height, unsigned int hotkey, bool isDefault,
                              CDXUTComboBox** outCombo)
{
    CDXUTComboBox* control = new CDXUTComboBox(this);
    if (outCombo)
        *outCombo = control;
    if (!control)
        return E_OUTOFMEMORY;
    long result = AddControl(control);
    if (result >= 0)
    {
        control->m_ID = id;
        control->SetLocation(x, y);
        control->SetSize(width, height);
        control->m_dwHotkey = hotkey;
        control->m_bIsDefault = isDefault;
        return 0;
    }
    return result;
}
