#pragma once

#include <d3d9.h>
#include "dxut_ui.h"

struct IDirect3DStateBlock9;
struct CD3DEnumAdapterInfo;
struct CD3DEnumDeviceInfo;
struct CD3DEnumDeviceSettingsCombo;

namespace SharedDialogs
{
namespace FatalDialog
{
enum Reason
{
    Failure = 0
};
int __stdcall Show(Reason reason);
}
namespace LoadGame
{
bool __stdcall Show(HWND hwnd, bool mediaCenter, bool* useAutoload);
}
namespace ResetStatistics
{
bool __stdcall Show(HWND parent);
}
namespace CorruptSaveDialog
{
int __stdcall Show();
}
}

class CD3DSettingsDlg
{
  public:
    CD3DSettingsDlg();
    ~CD3DSettingsDlg();
    void Init(CDXUTDialogResourceManager* resourceManager);
    long OnCreateDevice(IDirect3DDevice9* device);
    long OnRender(float elapsedTime);
    long OnLostDevice();
    long OnDestroyDevice();
    long OnResetDevice();
    long MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam);

    unsigned int GetSelectedAdapter();
    void AddDeviceType(D3DDEVTYPE deviceType);
    D3DDEVTYPE GetSelectedDeviceType();
    D3DFORMAT GetSelectedBackBufferFormat();
    D3DFORMAT GetSelectedDepthStencilBufferFormat();
    void AddMultisampleType(D3DMULTISAMPLE_TYPE multisampleType);
    D3DMULTISAMPLE_TYPE GetSelectedMultisampleType();
    void AddMultisampleQuality(unsigned long quality);
    unsigned long GetSelectedMultisampleQuality();
    void AddVertexProcessingType(unsigned long vertexProcessing);
    unsigned long GetSelectedVertexProcessingType();
    void AddPresentInterval(unsigned long presentInterval);
    unsigned long GetSelectedPresentInterval();
    bool IsDeviceClip();

  protected:
    CD3DEnumAdapterInfo* GetCurrentAdapterInfo();
    CD3DEnumDeviceInfo* GetCurrentDeviceInfo();
    CD3DEnumDeviceSettingsCombo* GetCurrentDeviceSettingsCombo();
    void AddDepthStencilBufferFormat(D3DFORMAT format);
    void CreateControls();
    long OnMultisampleQualityChanged();
    long OnVertexProcessingChanged();
    long OnPresentIntervalChanged();
    long OnDeviceClipChanged();
    long OnMultisampleTypeChanged();
    long OnDepthStencilBufferFormatChanged();
    long OnBackBufferFormatChanged();
    long OnDeviceTypeChanged();
    long OnAdapterChanged();
    void OnEvent(unsigned int eventId, int controlId, CDXUTControl* control);
    static void __stdcall StaticOnEvent(unsigned int eventId, int controlId, CDXUTControl* control, void* userContext);

  public:
    IDirect3DStateBlock9* m_pStateBlock;
    CDXUTDialog m_dialog;
    bool m_dialogVisible;
};

const wchar_t* __stdcall DXUTD3DDeviceTypeToString(D3DDEVTYPE deviceType);
const wchar_t* __stdcall DXUTMultisampleTypeToString(D3DMULTISAMPLE_TYPE multisampleType);
const wchar_t* __stdcall DXUTVertexProcessingTypeToString(unsigned long vertexProcessing);
const wchar_t* __stdcall DXUTPresentIntervalToString(unsigned long presentInterval);
