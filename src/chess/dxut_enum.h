#pragma once

#include <windows.h>
#include <d3d9.h>
#include "move.h"

struct CD3DEnumDSMSConflict
{
    D3DFORMAT Format;
    UINT MultiSampleType;
};

struct CD3DEnumDeviceSettingsCombo;

struct CD3DEnumDeviceInfo
{
    ~CD3DEnumDeviceInfo();
    D3DDEVTYPE DeviceType;
    D3DCAPS9 m_caps;
    CGrowableArray<CD3DEnumDeviceSettingsCombo*> m_deviceSettingsList;
};

struct CD3DEnumAdapterInfo
{
    CD3DEnumAdapterInfo();
    ~CD3DEnumAdapterInfo();
    UINT AdapterOrdinal;
    D3DADAPTER_IDENTIFIER9 m_adapterIdentifier;
    wchar_t m_szAdapterName[256];
    CGrowableArray<D3DDISPLAYMODE> m_displayModeList;
    CGrowableArray<CD3DEnumDeviceInfo*> m_deviceInfoList;
};

struct CD3DEnumDeviceSettingsCombo
{
    CD3DEnumDeviceSettingsCombo();
    ~CD3DEnumDeviceSettingsCombo();
    UINT AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    D3DFORMAT AdapterFormat;
    D3DFORMAT BackBufferFormat;
    BOOL Windowed;
    CGrowableArray<D3DFORMAT> m_depthStencilFormatList;
    CGrowableArray<D3DMULTISAMPLE_TYPE> m_multiSampleTypeList;
    CGrowableArray<DWORD> m_multiSampleQualityList;
    CGrowableArray<UINT> m_presentIntervalList;
    CGrowableArray<CD3DEnumDSMSConflict> m_DSMSConflictList;
    CD3DEnumAdapterInfo* m_pAdapterInfo;
    CD3DEnumDeviceInfo* m_pDeviceInfo;
};

class CD3DEnumeration
{
  public:
    ~CD3DEnumeration();

    CGrowableArray<CD3DEnumAdapterInfo*>* GetAdapterInfoList();
    void GetPossibleVertexProcessingList(bool* software, bool* hardware, bool* mixed, bool* pureHardware);
    CD3DEnumAdapterInfo* GetAdapterInfo(UINT adapterOrdinal);
    CD3DEnumDeviceInfo* GetDeviceInfo(UINT adapterOrdinal, D3DDEVTYPE deviceType);
    CD3DEnumDeviceSettingsCombo* GetDeviceSettingsCombo(UINT adapterOrdinal, D3DDEVTYPE deviceType,
                                                        D3DFORMAT adapterFormat, D3DFORMAT backBufferFormat,
                                                        BOOL windowed);
    void ResetPossibleDepthStencilFormats();
    void ResetPossibleMultisampleTypeList();
    void ResetPossiblePresentIntervalList();
    long Enumerate(IDirect3D9* pD3D, bool(__stdcall* isDeviceAcceptable)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*),
                   void* userContext);

    IDirect3D9* m_pD3D;
    bool(__stdcall* m_IsDeviceAcceptableFunc)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*);
    void* m_IsDeviceAcceptableFuncUserContext;
    bool m_bNeedsEnumerate;
    CGrowableArray<D3DFORMAT> m_possibleDepthStencilFormats;
    CGrowableArray<D3DMULTISAMPLE_TYPE> m_possibleMultisampleTypes;
    CGrowableArray<UINT> m_possiblePresentIntervals;
    bool m_bPossibleSoftwareVertexProcessing;
    bool m_bPossibleHardwareVertexProcessing;
    bool m_bPossibleMixedVertexProcessing;
    bool m_bPossiblePureHardwareVertexProcessing;
    int m_minWidth;
    int m_maxWidth;
    int m_minHeight;
    int m_maxHeight;
    int m_minRefreshRate;
    int m_maxRefreshRate;
    DWORD m_dwMaxMultiSampleQuality;
    CGrowableArray<CD3DEnumAdapterInfo*> m_adapterInfoList;

  private:
    CD3DEnumeration();
    void BuildDepthStencilFormatList(CD3DEnumDeviceSettingsCombo* combo);
    void BuildMultiSampleTypeList(CD3DEnumDeviceSettingsCombo* combo);
    void BuildDSMSConflictList(CD3DEnumDeviceSettingsCombo* combo);
    void BuildPresentIntervalList(CD3DEnumDeviceInfo* deviceInfo, CD3DEnumDeviceSettingsCombo* combo);
    void ClearAdapterInfoList();
    long EnumerateDevices(CD3DEnumAdapterInfo* adapterInfo, CGrowableArray<D3DFORMAT>* adapterFormats);
    long EnumerateDeviceCombos(CD3DEnumAdapterInfo* adapterInfo, CD3DEnumDeviceInfo* deviceInfo,
                               CGrowableArray<D3DFORMAT>* adapterFormats);
    friend CD3DEnumeration* __stdcall DXUTGetEnumeration();
};

CD3DEnumeration* __stdcall DXUTGetEnumeration();
