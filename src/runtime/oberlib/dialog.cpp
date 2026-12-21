#include <windows.h>
#include <wchar.h>
#include <time.h>
#include <commctrl.h>
#include "dialog.h"
#include "str.h"

#pragma intrinsic(wcslen)
// GLOBAL: PURBLEPLACE 0x010b7a04
wchar_t g_wSeparator = L'|';
HINSTANCE g_hStringResources = 0;

wchar_t* __stdcall LocalizeMessageV(const wchar_t* source, va_list* args)
{
    const wchar_t* text = source;
    size_t length = wcslen(source);
    if (length > 0x40000000)
        length = 0x40000000;
    if (length >= 1 && *source == g_wSeparator)
    {
        wchar_t* idEnd = 0;
        unsigned int id = wcstoul(source + 1, &idEnd, 10);
        if (id && *idEnd == g_wSeparator)
        {
            const wchar_t* contextEnd = wcschr(idEnd + 1, g_wSeparator);
            if (contextEnd)
            {
                text = contextEnd + 1;
                const wchar_t* note = wcsstr(text, L"//");
                length = note ? note - text : wcslen(text);
                while (note && length && text[length - 1] == L' ')
                    --length;
            }
        }
        if (id)
        {
            LPCWSTR block = MAKEINTRESOURCEW((id >> 4) + 1);
            HMODULE module = g_hStringResources ? g_hStringResources : GetModuleHandleW(0);
            HRSRC resource = FindResourceExW(module, MAKEINTRESOURCEW(6), block, 0);
            if (!resource)
                resource = FindResourceExW(module, MAKEINTRESOURCEW(6), block, LANGIDFROMLCID(GetThreadLocale()));
            if (!resource && module != GetModuleHandleW(0))
            {
                HMODULE executable = GetModuleHandleW(0);
                resource = FindResourceExW(executable, MAKEINTRESOURCEW(6), block, 0);
                if (!resource)
                    resource =
                        FindResourceExW(executable, MAKEINTRESOURCEW(6), block, LANGIDFROMLCID(GetThreadLocale()));
                if (resource)
                    module = executable;
            }
            if (resource)
            {
                HGLOBAL data = LoadResource(module, resource);
                if (data)
                {
                    const wchar_t* entry = static_cast<const wchar_t*>(LockResource(data));
                    if (entry)
                    {

                        for (unsigned int i = 0; i < (id & 15); ++i)
                            entry += *entry + 1;
                        if (*entry)
                        {
                            length = *entry;
                            text = entry + 1;
                        }
                    }
                }
            }
        }
    }
    wchar_t* copy = new wchar_t[length + 1];
    if (!copy)
        return 0;
    memcpy(copy, text, length * sizeof(wchar_t));
    copy[length] = 0;
    wchar_t* result = 0;
    if (wcslen(copy) == 0)
    {
        delete[] copy;
        result = static_cast<wchar_t*>(LocalAlloc(LPTR, sizeof(wchar_t)));
    }
    else
    {
        FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_STRING, copy, 0, 0,
                       reinterpret_cast<LPWSTR>(&result), 1, args);
        delete[] copy;
    }
    return result;
}

bool __stdcall IsRTL()
{
    DWORD layout = 0;
    GetProcessDefaultLayout(&layout);
    return (layout & LAYOUT_RTL) != 0;
}

wchar_t* LocalizeMessage(const wchar_t* source, ...)
{
    va_list args;
    va_start(args, source);
    wchar_t* result = LocalizeMessageV(source, &args);
    va_end(args);
    return result;
}

namespace DialogHelper
{
typedef HRESULT(WINAPI* TaskDialogProc)(HWND, HINSTANCE, LPCWSTR, LPCWSTR, LPCWSTR, DWORD, LPCWSTR, int*);
typedef HRESULT(WINAPI* OldTaskDialogProc)(HWND, HINSTANCE, LPCWSTR, LPCWSTR, DWORD, LPCWSTR, int*);
struct OldTaskDialogConfig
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
typedef HRESULT(WINAPI* TaskDialogIndirectProc)(const TASKDIALOGCONFIG*, int*, int*, BOOL*);
typedef HRESULT(WINAPI* OldTaskDialogIndirectProc)(const OldTaskDialogConfig*, int*, int*);

// GLOBAL: PURBLEPLACE 0x010bc920
bool m_bRTL;

// GLOBAL: PURBLEPLACE 0x010bc924
HWND m_hLastFocus;

// GLOBAL: PURBLEPLACE 0x010bc92c
HFONT m_hFont;

// GLOBAL: PURBLEPLACE 0x010bc938
HWND m_hWnd;

// GLOBAL: PURBLEPLACE 0x010bc93c
HINSTANCE m_hInstance;

// GLOBAL: PURBLEPLACE 0x010bc940
TaskDialogProc m_TaskDialog;

// GLOBAL: PURBLEPLACE 0x010bc944
OldTaskDialogProc m_TaskDialogOld;

// GLOBAL: PURBLEPLACE 0x010bc948
TaskDialogIndirectProc m_TaskDialogIndirect;

// GLOBAL: PURBLEPLACE 0x010bc94c
OldTaskDialogIndirectProc m_TaskDialogIndirectOld;

// GLOBAL: PURBLEPLACE 0x010bc950
HMODULE m_hTaskDialogDll;

// GLOBAL: PURBLEPLACE 0x010bc958
bool m_bIsMediaCenter;

// GLOBAL: PURBLEPLACE 0x010bc95c
ShutdownCallback m_DialogShutdown;

// GLOBAL: PURBLEPLACE 0x010bc998
HGLOBAL m_hWritableTemplate;

// GLOBAL: PURBLEPLACE 0x010bc99c
unsigned int m_DlgTemplateAlloc;

// GLOBAL: PURBLEPLACE 0x01038c30
extern const wchar_t controlsLibrary[] = L"comctl32";

// GLOBAL: PURBLEPLACE 0x01038c24
extern const char taskDialogName[] = "TaskDialog";

// GLOBAL: PURBLEPLACE 0x01038c10
extern const char indirectName[] = "TaskDialogIndirect";

bool __stdcall Init(HINSTANCE instance, HWND window, bool mediaCenter)
{
    if (!instance)
        return false;
    m_hInstance = instance;
    g_hStringResources = instance;
    if (HINSTANCE localized = LoadLocalizedStringResources())
    {
        m_hInstance = localized;
        g_hStringResources = localized;
    }
    m_hWnd = window;
    m_bIsMediaCenter = mediaCenter;
    if (!m_hTaskDialogDll)
    {
        m_hTaskDialogDll = LoadLibraryW(controlsLibrary);
        if (m_hTaskDialogDll)
        {
            m_TaskDialog = reinterpret_cast<TaskDialogProc>(GetProcAddress(m_hTaskDialogDll, taskDialogName));
            m_TaskDialogIndirect =
                reinterpret_cast<TaskDialogIndirectProc>(GetProcAddress(m_hTaskDialogDll, indirectName));
            if (m_TaskDialog || m_TaskDialogIndirect)
            {
                OSVERSIONINFOW version;
                version.dwOSVersionInfoSize = sizeof(version);
                if (GetVersionExW(&version) && version.dwMajorVersion >= 6 && version.dwMinorVersion == 0 &&
                    version.dwPlatformId == VER_PLATFORM_WIN32_NT && version.dwBuildNumber < 5244)
                {
                    m_TaskDialogOld = reinterpret_cast<OldTaskDialogProc>(m_TaskDialog);
                    m_TaskDialog = 0;
                    m_TaskDialogIndirectOld = reinterpret_cast<OldTaskDialogIndirectProc>(m_TaskDialogIndirect);
                    m_TaskDialogIndirect = 0;
                }
            }
        }
        m_bRTL = IsRTL();
        m_DlgTemplateAlloc = 3000;
        m_hWritableTemplate = GlobalAlloc(GPTR, m_DlgTemplateAlloc);
        m_hLastFocus = 0;
    }
    return true;
}

void __stdcall SetDialogShutdownCallback(ShutdownCallback callback)
{
    m_DialogShutdown = callback;
}

void __stdcall SetHwnd(HWND window)
{
    m_hWnd = window;
}

int __stdcall ShowMessageBox(unsigned int titleId, unsigned int textId, unsigned long buttons, const wchar_t* icon,
                             const wchar_t* title, const wchar_t* message, bool useTaskDialog)
{
    int result = 0;
    wchar_t caption[256] = {0};
    wchar_t text[512] = {0};
    if (m_TaskDialog && useTaskDialog)
    {
        m_TaskDialog(m_hWnd, m_hInstance, !title ? MAKEINTRESOURCEW(titleId) : title,
                     !message ? MAKEINTRESOURCEW(textId) : message, 0, buttons, icon, &result);
    }
    else if (m_TaskDialogOld && useTaskDialog)
    {
        m_TaskDialogOld(m_hWnd, m_hInstance, !title ? MAKEINTRESOURCEW(titleId) : title,
                        !message ? MAKEINTRESOURCEW(textId) : message, buttons, icon, &result);
    }
    else
    {
        if (!title && !LoadStringW(m_hInstance, titleId, caption, 256))
            return 0;
        if (!message && !LoadStringW(m_hInstance, textId, text, 512))
            return 0;
        UINT flags = MB_OK;
        if ((buttons & 2) && (buttons & 4) && (buttons & 8))
            flags = MB_YESNOCANCEL;
        else if ((buttons & 2) && (buttons & 4))
            flags = MB_YESNO;
        else if ((buttons & 16) && (buttons & 8))
            flags = MB_RETRYCANCEL;

        else if ((buttons & 16) && (buttons & 8))
            flags = MB_RETRYCANCEL;
        else if ((buttons & 1) && (buttons & 8))
            flags = MB_OKCANCEL;

        if (icon == MAKEINTRESOURCEW(0xfffe))
        {
            flags |= MB_ICONERROR;
        }
        else
        {
            if (icon == MAKEINTRESOURCEW(0xffff))
                flags |= MB_ICONWARNING;
            if (icon == MAKEINTRESOURCEW(0xfffd))
                flags |= MB_ICONINFORMATION;
        }
        result = MessageBoxW(m_hWnd, !message ? text : message, title ? title : caption, flags);
    }
    if (m_DialogShutdown)
        m_DialogShutdown();
    return result;
}
}

bool __stdcall DialogHelper::SetStaticText(HWND window, unsigned int id, const wchar_t* source)
{
    if (!source)
        return false;
    HWND control = GetDlgItem(window, id);
    if (!control)
        return false;
    wchar_t* text = LocalizeMessage(source);
    if (!text)
        return false;
    if (!SetWindowTextW(control, text))
        return false;
    LocalFree(text);
    return true;
}

extern const wchar_t dismissMessage[];

namespace
{
struct DialogBoxContext
{
    DLGPROC callback;
    LPARAM initParam;
    int focusControl;
    bool topmost;
    UINT dismissMessage;
};

INT_PTR CALLBACK DialogBoxMCEProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_INITDIALOG)
    {
        DialogBoxContext* context = reinterpret_cast<DialogBoxContext*>(lParam);
        SetWindowLongPtrW(dialog, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(context));
        if (context)
        {
            context->dismissMessage = RegisterWindowMessageW(dismissMessage);
            LRESULT result = context->callback(dialog, message, wParam, context->initParam);
            if (context->topmost)
                SetWindowPos(dialog, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            if (context->focusControl)
            {
                HWND control = GetDlgItem(dialog, context->focusControl);
                if (control)
                    SendMessageW(dialog, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(control), TRUE);
            }
            return result;
        }
        return FALSE;
    }
    DialogBoxContext* context = reinterpret_cast<DialogBoxContext*>(GetWindowLongPtrW(dialog, GWLP_USERDATA));
    if (!context)
        return FALSE;
    if (context->dismissMessage && message == context->dismissMessage)
    {
        EndDialog(dialog, LOWORD(wParam));
        return TRUE;
    }
    return context->callback(dialog, message, wParam, lParam);
}
}

int __stdcall DialogHelper::DialogBoxMCE(const wchar_t* templateName, HWND parent, DLGPROC callback, int focusControl,
                                         bool topmost, unsigned int templateId, long initParam)
{
    (void)templateId;
    if (!templateName || !callback)
        return 0;
    DialogBoxContext context;
    context.callback = callback;
    context.initParam = static_cast<LPARAM>(initParam);
    context.focusControl = focusControl;
    context.topmost = topmost;
    context.dismissMessage = 0;
    INT_PTR result =
        DialogBoxParamW(m_hInstance, templateName, parent, DialogBoxMCEProc, reinterpret_cast<LPARAM>(&context));
    if (result == -1)
        return 0;
    return static_cast<int>(result);
}

// GLOBAL: PURBLEPLACE 0x01038c58
extern const wchar_t dismissMessage[] = L"MCEDialogDismiss";

void __stdcall DialogHelper::DismissDialog(HWND window, int result)
{
    if (m_bIsMediaCenter)
        PostMessageW(window, RegisterWindowMessageW(dismissMessage), LOWORD(result), 0);
    else
        EndDialog(window, result);
    if (m_DialogShutdown)
        m_DialogShutdown();
}

void __stdcall DialogHelper::CenterDialog(HWND window)
{
    HWND owner = GetWindow(window, GW_OWNER);
    bool useMonitor = !owner;
    if (owner)
    {
        LONG style = GetWindowLongW(owner, GWL_STYLE);
        useMonitor = !(style & WS_VISIBLE) || (style & WS_MINIMIZE);
    }

    RECT dialog;
    GetWindowRect(window, &dialog);
    RECT bounds = {};
    if (useMonitor)
    {
        HMONITOR monitor = MonitorFromWindow(owner, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO info = {sizeof(info)};
        GetMonitorInfoW(monitor, &info);
        bounds = m_bIsMediaCenter ? info.rcMonitor : info.rcWork;
    }
    else
    {
        GetWindowRect(owner, &bounds);
    }

    int width = dialog.right - dialog.left;
    int height = dialog.bottom - dialog.top;
    LONG left = (bounds.left + bounds.right) / 2 - width / 2;
    LONG top = (bounds.top + bounds.bottom) / 2 - height / 2;
    if (left < bounds.left)
        left = bounds.left;
    else if (left + width > bounds.right)
        left = bounds.right - width;
    if (top < bounds.top)
        top = bounds.top;
    else if (top + height > bounds.bottom)
        top = bounds.bottom - height;
    SetWindowPos(window, 0, left, top, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void __stdcall DialogHelper::Cleanup() {}

bool __stdcall DialogHelper::SetStaticTextI(HWND window, unsigned int control, const wchar_t* format, int value,
                                            bool localizeFormat)
{
    HWND item = GetDlgItem(window, static_cast<int>(control));
    if (!item)
        return false;
    int numeric = value;
    wchar_t buffer[256];
    wchar_t* text = buffer;
    if (localizeFormat && format)
    {
        text = LocalizeMessage(format, numeric);
        if (!text)
            return false;
    }
    else
    {
        swprintf_s(buffer, 256, L"%d", numeric);
    }
    BOOL result = SetWindowTextW(item, text);
    if (text != buffer)
        LocalFree(text);
    return result != 0;
}

bool __stdcall DialogHelper::SetStaticTextDate(HWND window, unsigned int control, const wchar_t* format, __int64 value,
                                               bool localizeFormat)
{
    HWND item = GetDlgItem(window, static_cast<int>(control));
    if (!item)
        return false;
    wchar_t dateText[256] = {0};
    if (value)
    {
        __time64_t timeValue = value;
        struct tm localTime;
        if (_localtime64_s(&localTime, &timeValue) == 0)
        {
            SYSTEMTIME systemTime = {};
            systemTime.wYear = static_cast<WORD>(localTime.tm_year + 1900);
            systemTime.wMonth = static_cast<WORD>(localTime.tm_mon + 1);
            systemTime.wDayOfWeek = static_cast<WORD>(localTime.tm_wday);
            systemTime.wDay = static_cast<WORD>(localTime.tm_mday);
            systemTime.wHour = static_cast<WORD>(localTime.tm_hour);
            systemTime.wMinute = static_cast<WORD>(localTime.tm_min);
            systemTime.wSecond = static_cast<WORD>(localTime.tm_sec);
            GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &systemTime, 0, dateText, 256);
        }
    }
    wchar_t* text = dateText;
    if (localizeFormat && format)
    {
        text = LocalizeMessage(format, dateText);
        if (!text)
            return false;
    }
    BOOL result = SetWindowTextW(item, text);
    if (text != dateText)
        LocalFree(text);
    return result != 0;
}

static TASKDIALOGCONFIG* g_activeTaskDialogConfig;

static INT_PTR CALLBACK TaskDialogTemplateProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    switch (message)
    {
    case WM_INITDIALOG:
    {
        DialogHelper::CenterDialog(dialog);
        int defaultId = g_activeTaskDialogConfig ? g_activeTaskDialogConfig->nDefaultButton : 0;
        HWND defaultButton = defaultId ? GetDlgItem(dialog, defaultId) : 0;
        if (defaultButton)
        {
            SendMessageW(dialog, DM_SETDEFID, defaultId, 0);
            LONG style = GetWindowLongW(defaultButton, GWL_STYLE);
            SetWindowLongW(defaultButton, GWL_STYLE, (style & ~0xFu) | BS_DEFPUSHBUTTON);
            SetFocus(defaultButton);
        }
        return TRUE;
    }
    case WM_COMMAND:
    {
        unsigned int id = LOWORD(wParam);
        if (id == IDOK)
        {
            int result = (g_activeTaskDialogConfig && g_activeTaskDialogConfig->nDefaultButton)
                             ? g_activeTaskDialogConfig->nDefaultButton
                             : IDOK;
            EndDialog(dialog, result);
            return TRUE;
        }
        if (id == IDCANCEL)
        {
            EndDialog(dialog, IDCANCEL);
            return TRUE;
        }
        if (HIWORD(wParam) == BN_CLICKED && id != 0)
        {
            HWND control = reinterpret_cast<HWND>(lParam);
            LONG style = control ? GetWindowLongW(control, GWL_STYLE) : 0;
            LONG type = style & BS_TYPEMASK;
            if (type == BS_CHECKBOX || type == BS_AUTOCHECKBOX || type == BS_RADIOBUTTON ||
                type == BS_AUTORADIOBUTTON || type == BS_3STATE || type == BS_AUTO3STATE)
                return TRUE;
            EndDialog(dialog, id);
            return TRUE;
        }
        break;
    }
    case WM_CLOSE:
        EndDialog(dialog, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

int __stdcall DialogHelper::ShowDialog(TASKDIALOGCONFIG* config, unsigned int dialogId, unsigned int* const buttons,
                                       unsigned int buttonCount, unsigned int extraData, bool* result)
{
    if (!buttons || !buttonCount || !config)
        return -1;
    int selected = -1;
    TASKDIALOGCONFIG* previousConfig = g_activeTaskDialogConfig;
    g_activeTaskDialogConfig = config;
    if ((!m_TaskDialogIndirect && !m_TaskDialogIndirectOld) || m_bIsMediaCenter)
    {
        HWND parent = config->hwndParent ? config->hwndParent : m_hWnd;
        selected = DialogBoxMCE(MAKEINTRESOURCEW(static_cast<unsigned short>(dialogId)), parent, TaskDialogTemplateProc,
                                2, false, extraData, 0);
    }
    else
    {
        config->hInstance = m_hInstance;
        const wchar_t* originalTitle = config->pszWindowTitle;
        wchar_t title[256];
        if (originalTitle && IS_INTRESOURCE(originalTitle) &&
            LoadStringW(m_hInstance, LOWORD(originalTitle), title, 256))
            config->pszWindowTitle = title;
        if (!config->hwndParent)
            config->hwndParent = m_hWnd;
        if (config->hwndParent && !IsIconic(config->hwndParent))
            config->dwFlags |= 0x1000u;
        int button = 0;
        BOOL verificationChecked = 0;
        HRESULT hr = E_FAIL;
        if (m_TaskDialogIndirect)
        {
            verificationChecked = 0;
            hr = m_TaskDialogIndirect(config, &button, 0, &verificationChecked);
            if (result)
                *result = verificationChecked != 0;
        }
        else if (m_TaskDialogIndirectOld)
        {
            OldTaskDialogConfig oldConfig;
            oldConfig.cbSize = sizeof(oldConfig);
            oldConfig.hwndParent = config->hwndParent;
            oldConfig.hInstance = config->hInstance;
            oldConfig.dwFlags = config->dwFlags;
            oldConfig.dwCommonButtons = config->dwCommonButtons;
            oldConfig.pszWindowTitle = config->pszWindowTitle;
            oldConfig.hMainIcon = config->hMainIcon;
            oldConfig.pszMainInstruction = config->pszMainInstruction;
            oldConfig.pszContent = config->pszContent;
            oldConfig.cButtons = config->cButtons;
            oldConfig.pButtons = config->pButtons;
            oldConfig.nDefaultButton = config->nDefaultButton;
            oldConfig.pszVerificationText = config->pszVerificationText;
            oldConfig.pszExpandedInformation = config->pszExpandedInformation;
            oldConfig.pszExpandedControlText = config->pszExpandedControlText;
            oldConfig.pszCollapsedControlText = config->pszCollapsedControlText;
            oldConfig.hFooterIcon = config->hFooterIcon;
            oldConfig.pszFooter = config->pszFooter;
            oldConfig.pfCallback = config->pfCallback;
            oldConfig.lpCallbackData = config->lpCallbackData;
            oldConfig.cxWidth = config->cxWidth;
            verificationChecked = 0;
            hr = m_TaskDialogIndirectOld(&oldConfig, &button, 0);
            if (result)
                *result = verificationChecked != 0;
        }
        config->pszWindowTitle = originalTitle;
        if (hr == S_OK)
        {
            if (button == IDOK || button == IDCANCEL)
            {
                selected = button;
            }
            else
            {
                int index = -1 - button;
                if (index >= 0 && static_cast<unsigned int>(index) < buttonCount)
                    selected = static_cast<int>(buttons[index]);
            }
        }
    }
    g_activeTaskDialogConfig = previousConfig;
    if (m_DialogShutdown)
        m_DialogShutdown();
    return selected;
}

int __stdcall DialogHelper::GetMCEFontSize(bool adjustForWidescreen)
{
    HDC dc = GetDC(m_hWnd);
    int width = GetDeviceCaps(dc, HORZRES);
    float aspect = static_cast<double>(width) / GetDeviceCaps(dc, VERTRES);
    ReleaseDC(m_hWnd, dc);

    int adjustment = adjustForWidescreen && aspect > 1.4 ? -2 : 0;
    int size;
    if (width < 800)
        size = 10;
    else if (width < 1024)
        size = 12;
    else if (width < 1280)
        size = 14;
    else if (width < 1600)
        size = 16;
    else if (width < 1819)
        size = 20;
    else
        size = 20 + 2 * ((width - 1600) / 220);
    return size + adjustment;
}

void __stdcall DialogHelper::PositionDialog(HWND window, int x, int y)
{
    RECT workArea;
    memset(&workArea, 0, sizeof(workArea));
    HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info;
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info))
        workArea = info.rcWork;
    else
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);

    RECT windowRect;
    GetWindowRect(window, &windowRect);
    int centerX = x + (windowRect.right - windowRect.left) / 2;
    int centerY = y + (windowRect.bottom - windowRect.top) / 2;
    if (centerX < workArea.left || centerX > workArea.right || centerY < workArea.top || centerY > workArea.bottom)
    {
        CenterDialog(window);
    }
    else
    {
        SetWindowPos(window, 0, x, y, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void __stdcall DialogHelper::GetDialogPosition(HWND window, int* x, int* y)
{
    WINDOWPLACEMENT placement;
    memset(&placement, 0, sizeof(placement));
    placement.length = sizeof(placement);
    GetWindowPlacement(window, &placement);
    if (x)
        *x = placement.rcNormalPosition.left;
    if (y)
        *y = placement.rcNormalPosition.top;
}

int __stdcall DialogHelper::ShowEditBalloonTip(HWND control, unsigned int titleId, unsigned int textId, int iconId)
{
    if (m_bIsMediaCenter)
        return 0;
    wchar_t title[256];
    wchar_t text[512];
    memset(title, 0, sizeof(title));
    memset(text, 0, sizeof(text));
    if (!LoadStringW(m_hInstance, titleId, title, 256) || !LoadStringW(m_hInstance, textId, text, 512))
        return 0;
    EDITBALLOONTIP tip;
    tip.cbStruct = sizeof(tip);
    tip.pszTitle = title;
    tip.pszText = text;
    tip.ttiIcon = iconId;
    return static_cast<int>(SendMessageW(control, EM_SHOWBALLOONTIP, 0, reinterpret_cast<LPARAM>(&tip)));
}
