#pragma once
#include <windows.h>

wchar_t* LocalizeMessage(const wchar_t* source, ...);
bool __stdcall IsRTL();

#pragma pack(push, 1)
struct TASKDIALOG_BUTTON
{
    int nButtonID;
    PCWSTR pszButtonText;
};

enum
{
    TDF_ALLOW_DIALOG_CANCELLATION = 8,
    TDF_USE_COMMAND_LINKS = 16
};
struct _TASKDIALOGCONFIG
{
    UINT cbSize;
    HWND hwndParent;
    HINSTANCE hInstance;
    DWORD dwFlags;
    DWORD dwCommonButtons;
    PCWSTR pszWindowTitle;
    union
    {
        HICON hMainIcon;
        PCWSTR pszMainIcon;
    };
    PCWSTR pszMainInstruction;
    PCWSTR pszContent;
    UINT cButtons;
    const TASKDIALOG_BUTTON* pButtons;
    int nDefaultButton;
    UINT cRadioButtons;
    const TASKDIALOG_BUTTON* pRadioButtons;
    int nDefaultRadioButton;
    PCWSTR pszVerificationText;
    PCWSTR pszExpandedInformation;
    PCWSTR pszExpandedControlText;
    PCWSTR pszCollapsedControlText;
    union
    {
        HICON hFooterIcon;
        PCWSTR pszFooterIcon;
    };
    PCWSTR pszFooter;
    HRESULT(CALLBACK* pfCallback)(HWND, UINT, WPARAM, LPARAM, LONG_PTR);
    LONG_PTR lpCallbackData;
    UINT cxWidth;
};
typedef _TASKDIALOGCONFIG TASKDIALOGCONFIG;
#pragma pack(pop)

#include "filestream.h"

namespace DialogHelper
{
typedef void(__stdcall* ShutdownCallback)();
typedef bool(__stdcall* ResourceLoader)(const wchar_t* name, const unsigned char** data, unsigned int* size);
void __stdcall SetResourceLoader(ResourceLoader loader);

bool __stdcall SetStaticText(HWND window, unsigned int id, const wchar_t* source);
bool __stdcall Init(HINSTANCE instance, HWND window, bool mediaCenter);
void __stdcall SetDialogShutdownCallback(ShutdownCallback callback);
void __stdcall Cleanup();
void __stdcall SetHwnd(HWND window);
int __stdcall ShowMessageBox(unsigned int titleId, unsigned int textId, unsigned long buttons, const wchar_t* icon,
                             const wchar_t* title, const wchar_t* message, bool useTaskDialog);
bool __stdcall SetStaticTextI(HWND window, unsigned int control, const wchar_t* format, int value, bool localizeFormat);
bool __stdcall SetStaticTextDate(HWND window, unsigned int control, const wchar_t* format, __int64 value,
                                 bool localizeFormat);
int __stdcall GetMCEFontSize(bool adjustForWidescreen);
int __stdcall DialogBoxMCE(const wchar_t* templateName, HWND parent, DLGPROC callback, int focusControl, bool topmost,
                           unsigned int templateId, long initParam);
int __stdcall ShowDialog(TASKDIALOGCONFIG* config, unsigned int dialogId, unsigned int* const buttons,
                         unsigned int buttonCount, unsigned int extraData, bool* result);
void __stdcall PositionDialog(HWND window, int x, int y);
void __stdcall GetDialogPosition(HWND window, int* x, int* y);
int __stdcall ShowEditBalloonTip(HWND control, unsigned int titleId, unsigned int textId, int iconId);
void __stdcall CenterDialog(HWND window);
void __stdcall DismissDialog(HWND window, int result);
IStream* __stdcall StreamFromFileCallback(const wchar_t* fileName);

}
