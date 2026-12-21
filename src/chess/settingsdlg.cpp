#include "settingsdlg.h"
#include <stdio.h>

// FUNCTION: CHESS 0x01047939
long CD3DSettingsDlg::OnLostDevice()
{
    if (m_pStateBlock)
    {
        m_pStateBlock->Release();
        m_pStateBlock = 0;
    }
    return 0;
}

// FUNCTION: CHESS 0x01047951
long CD3DSettingsDlg::OnDestroyDevice()
{
    CDXUTDialog::ClearFocus();
    return 0;
}

// FUNCTION: CHESS 0x010479e4
const wchar_t* __stdcall DXUTD3DDeviceTypeToString(D3DDEVTYPE deviceType)
{
    switch (deviceType)
    {
    case D3DDEVTYPE_HAL:
        return L"D3DDEVTYPE_HAL";
    case D3DDEVTYPE_REF:
        return L"D3DDEVTYPE_REF";
    case D3DDEVTYPE_SW:
        return L"D3DDEVTYPE_SW";
    }
    return L"Unknown devType";
}

// FUNCTION: CHESS 0x01047a13
const wchar_t* __stdcall DXUTMultisampleTypeToString(D3DMULTISAMPLE_TYPE multisampleType)
{
    switch (multisampleType)
    {
    case D3DMULTISAMPLE_NONE:
        return L"D3DMULTISAMPLE_NONE";
    case D3DMULTISAMPLE_NONMASKABLE:
        return L"D3DMULTISAMPLE_NONMASKABLE";
    case D3DMULTISAMPLE_2_SAMPLES:
        return L"D3DMULTISAMPLE_2_SAMPLES";
    case D3DMULTISAMPLE_3_SAMPLES:
        return L"D3DMULTISAMPLE_3_SAMPLES";
    case D3DMULTISAMPLE_4_SAMPLES:
        return L"D3DMULTISAMPLE_4_SAMPLES";
    case D3DMULTISAMPLE_5_SAMPLES:
        return L"D3DMULTISAMPLE_5_SAMPLES";
    case D3DMULTISAMPLE_6_SAMPLES:
        return L"D3DMULTISAMPLE_6_SAMPLES";
    case D3DMULTISAMPLE_7_SAMPLES:
        return L"D3DMULTISAMPLE_7_SAMPLES";
    case D3DMULTISAMPLE_8_SAMPLES:
        return L"D3DMULTISAMPLE_8_SAMPLES";
    case D3DMULTISAMPLE_9_SAMPLES:
        return L"D3DMULTISAMPLE_9_SAMPLES";
    case D3DMULTISAMPLE_10_SAMPLES:
        return L"D3DMULTISAMPLE_10_SAMPLES";
    case D3DMULTISAMPLE_11_SAMPLES:
        return L"D3DMULTISAMPLE_11_SAMPLES";
    case D3DMULTISAMPLE_12_SAMPLES:
        return L"D3DMULTISAMPLE_12_SAMPLES";
    case D3DMULTISAMPLE_13_SAMPLES:
        return L"D3DMULTISAMPLE_13_SAMPLES";
    case D3DMULTISAMPLE_14_SAMPLES:
        return L"D3DMULTISAMPLE_14_SAMPLES";
    case D3DMULTISAMPLE_15_SAMPLES:
        return L"D3DMULTISAMPLE_15_SAMPLES";
    case D3DMULTISAMPLE_16_SAMPLES:
        return L"D3DMULTISAMPLE_16_SAMPLES";
    }
    return L"Unknown Multisample Type";
}

// FUNCTION: CHESS 0x01047aeb
const wchar_t* __stdcall DXUTVertexProcessingTypeToString(unsigned long vertexProcessing)
{
    switch (vertexProcessing)
    {
    case 0x10:
        return L"Pure hardware vertex processing";
    case 0x20:
        return L"Software vertex processing";
    case 0x40:
        return L"Hardware vertex processing";
    case 0x80:
        return L"Mixed vertex processing";
    }
    return L"Unknown vertex processing type";
}

// FUNCTION: CHESS 0x01047b2c
const wchar_t* __stdcall DXUTPresentIntervalToString(unsigned long presentInterval)
{
    switch (presentInterval)
    {
    case 0:
        return L"D3DPRESENT_INTERVAL_DEFAULT";
    case 1:
        return L"D3DPRESENT_INTERVAL_ONE";
    case 2:
        return L"D3DPRESENT_INTERVAL_TWO";
    case 4:
        return L"D3DPRESENT_INTERVAL_THREE";
    case 8:
        return L"D3DPRESENT_INTERVAL_FOUR";
    case 0x80000000:
        return L"D3DPRESENT_INTERVAL_IMMEDIATE";
    }
    return L"Unknown PresentInterval";
}

// FUNCTION: CHESS 0x01047c22
unsigned int CD3DSettingsDlg::GetSelectedAdapter()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(3, 4, true));
    return static_cast<unsigned int>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047c37
void CD3DSettingsDlg::AddDeviceType(D3DDEVTYPE deviceType)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(4, 4, true));
    const wchar_t* text = DXUTD3DDeviceTypeToString(deviceType);
    if (!control->ContainsItem(text, 0))
        control->AddItem(text, deviceType);
}

// FUNCTION: CHESS 0x01047c77
D3DDEVTYPE CD3DSettingsDlg::GetSelectedDeviceType()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(4, 4, true));
    return static_cast<D3DDEVTYPE>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047c8c
D3DFORMAT CD3DSettingsDlg::GetSelectedBackBufferFormat()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(13, 4, true));
    return static_cast<D3DFORMAT>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047ce9
D3DFORMAT CD3DSettingsDlg::GetSelectedDepthStencilBufferFormat()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(14, 4, true));
    return static_cast<D3DFORMAT>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047cfe
void CD3DSettingsDlg::AddMultisampleType(D3DMULTISAMPLE_TYPE multisampleType)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(15, 4, true));
    const wchar_t* text = DXUTMultisampleTypeToString(multisampleType);
    if (!control->ContainsItem(text, 0))
        control->AddItem(text, multisampleType);
}

// FUNCTION: CHESS 0x01047d3e
D3DMULTISAMPLE_TYPE CD3DSettingsDlg::GetSelectedMultisampleType()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(15, 4, true));
    return static_cast<D3DMULTISAMPLE_TYPE>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047d53
void CD3DSettingsDlg::AddMultisampleQuality(unsigned long quality)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(16, 4, true));
    wchar_t buffer[50];
    swprintf_s(buffer, 0x32, L"%d", quality);
    if (!control->ContainsItem(buffer, 0))
        control->AddItem(buffer, quality);
}

// FUNCTION: CHESS 0x01047dbd
unsigned long CD3DSettingsDlg::GetSelectedMultisampleQuality()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(16, 4, true));
    return static_cast<unsigned long>(control->GetSelectedData());
}

// FUNCTION: CHESS 0x01047dd2
void CD3DSettingsDlg::AddVertexProcessingType(unsigned long vertexProcessing)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(17, 4, true));
    const wchar_t* text = DXUTVertexProcessingTypeToString(vertexProcessing);
    if (!control->ContainsItem(text, 0))
        control->AddItem(text, vertexProcessing);
}

// FUNCTION: CHESS 0x01047e12
unsigned long CD3DSettingsDlg::GetSelectedVertexProcessingType()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(17, 4, true));
    return control->GetSelectedData();
}

// FUNCTION: CHESS 0x01047e27
void CD3DSettingsDlg::AddPresentInterval(unsigned long presentInterval)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(18, 4, true));
    const wchar_t* text = DXUTPresentIntervalToString(presentInterval);
    if (!control->ContainsItem(text, 0))
        control->AddItem(text, presentInterval);
}

// FUNCTION: CHESS 0x01047e67
unsigned long CD3DSettingsDlg::GetSelectedPresentInterval()
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(18, 4, true));
    return control->GetSelectedData();
}

// FUNCTION: CHESS 0x01047e7c
bool CD3DSettingsDlg::IsDeviceClip()
{
    CDXUTControl* control = m_dialog.GetControl(19, 2, true);
    if (!control)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        return static_cast<CDXUTCheckBox*>(control)->m_bChecked;
    }
    return false;
}
