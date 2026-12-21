#include "dxut_enum.h"

// FUNCTION: CHESS 0x0104124e
void CD3DEnumeration::BuildDepthStencilFormatList(CD3DEnumDeviceSettingsCombo* combo)
{
    for (int i = 0; i < m_possibleDepthStencilFormats.GetSize(); ++i)
    {
        D3DFORMAT depthFormat = m_possibleDepthStencilFormats.GetAt(i);
        if (m_pD3D->CheckDeviceFormat(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat, 2,
                                      D3DRTYPE_SURFACE, depthFormat) >= 0 &&
            m_pD3D->CheckDepthStencilMatch(combo->AdapterOrdinal, combo->DeviceType, combo->AdapterFormat,
                                           combo->BackBufferFormat, depthFormat) >= 0)
        {
            combo->m_depthStencilFormatList.Add(depthFormat);
        }
    }
}

// FUNCTION: CHESS 0x010412c1
void CD3DEnumeration::BuildMultiSampleTypeList(CD3DEnumDeviceSettingsCombo* combo)
{
    for (int i = 0; i < m_possibleMultisampleTypes.GetSize(); ++i)
    {
        D3DMULTISAMPLE_TYPE type = m_possibleMultisampleTypes.GetAt(i);
        DWORD quality;
        if (m_pD3D->CheckDeviceMultiSampleType(combo->AdapterOrdinal, combo->DeviceType, combo->BackBufferFormat,
                                               combo->Windowed, type, &quality) >= 0)
        {
            combo->m_multiSampleTypeList.Add(type);
            if (quality > m_dwMaxMultiSampleQuality + 1)
                quality = m_dwMaxMultiSampleQuality + 1;
            combo->m_multiSampleQualityList.Add(quality);
        }
    }
}

// FUNCTION: CHESS 0x01041338
void CD3DEnumeration::BuildDSMSConflictList(CD3DEnumDeviceSettingsCombo* combo)
{
    for (int i = 0; i < combo->m_depthStencilFormatList.GetSize(); ++i)
    {
        D3DFORMAT depthFormat = combo->m_depthStencilFormatList.GetAt(i);
        for (int j = 0; j < combo->m_multiSampleTypeList.GetSize(); ++j)
        {
            D3DMULTISAMPLE_TYPE type = combo->m_multiSampleTypeList.GetAt(j);
            if (m_pD3D->CheckDeviceMultiSampleType(combo->AdapterOrdinal, combo->DeviceType, depthFormat,
                                                   combo->Windowed, type, 0) < 0)
            {
                CD3DEnumDSMSConflict conflict;
                conflict.Format = depthFormat;
                conflict.MultiSampleType = type;
                combo->m_DSMSConflictList.Add(conflict);
            }
        }
    }
}

// FUNCTION: CHESS 0x010413b6
void CD3DEnumeration::BuildPresentIntervalList(CD3DEnumDeviceInfo* deviceInfo, CD3DEnumDeviceSettingsCombo* combo)
{
    for (int i = 0; i < m_possiblePresentIntervals.GetSize(); ++i)
    {
        UINT interval = m_possiblePresentIntervals.GetAt(i);
        if ((combo->Windowed == 0 || (interval != 2 && interval != 4 && interval != 8)) &&
            (interval == 0 || (interval & deviceInfo->m_caps.PresentationIntervals) != 0))
        {
            combo->m_presentIntervalList.Add(interval);
        }
    }
}

// FUNCTION: CHESS 0x010416d6
CD3DEnumAdapterInfo::CD3DEnumAdapterInfo() {}

// FUNCTION: CHESS 0x010416f7
CD3DEnumDeviceSettingsCombo::CD3DEnumDeviceSettingsCombo() {}

// FUNCTION: CHESS 0x01041729
CD3DEnumDeviceSettingsCombo::~CD3DEnumDeviceSettingsCombo() {}

// FUNCTION: CHESS 0x01041782
CD3DEnumDeviceInfo::~CD3DEnumDeviceInfo()
{
    for (int i = 0; i < m_deviceSettingsList.GetSize(); ++i)
    {
        CD3DEnumDeviceSettingsCombo* combo = m_deviceSettingsList.GetAt(i);
        if (combo)
            delete combo;
    }
    m_deviceSettingsList.SetSize(0);
}

// FUNCTION: CHESS 0x010419b3
CD3DEnumAdapterInfo::~CD3DEnumAdapterInfo()
{
    for (int i = 0; i < m_deviceInfoList.GetSize(); ++i)
    {
        CD3DEnumDeviceInfo* info = m_deviceInfoList.GetAt(i);
        if (info)
            delete info;
    }
    m_deviceInfoList.SetSize(0);
    m_displayModeList.SetSize(0);
}
