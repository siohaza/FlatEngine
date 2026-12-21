#define SECURITY_WIN32 1
#include <windows.h>
#include <commctrl.h>
#include <gdiplus.h>
#include <string.h>
#include <wchar.h>
#include <security.h>
#include "dialog.h"
#include "str.h"

namespace
{
enum
{
    kDialogChangeAppearance = 0x1F4,
    kDialogExitGame = 0x1F5,
    kDialogOptionsChanged = 0x1F8,
    kDialogExitGameMediaCenter = 0x1F9,
    kDialogOptionsChangedMediaCenter = 0x1FB,
    kTitleSavedGameFound = 0x178B,
    kMemberGame = 0x138D,
    kMemberDontSave = 0x138E,
    kMemberRememberSave = 0x138F,
    kControlGameList = 0x1388,
    kControlBoardList = 0x1389,
    kControlGameLabel = 0x138A,
    kControlBoardLabel = 0x138B,
    kControlRandomArt = 0x138C,
    kButtonChangeAppearanceOk = 1,
    kButtonChangeAppearanceCancel = 2,
    kStringExitTitle = 6001,
    kStringExitInstruction = 6002,
    kStringExitSave = 6003,
    kStringExitDontSave = 6004,
    kStringExitCancel = 6005,
    kStringOptionsTitle = 6014,
    kStringOptionsInstruction = 6015,
    kStringOptionsNewGame = 6016,
    kStringOptionsFinishGame = 6017,
    kStringExitRemember = 6022,
    kStringCorruptTitle = 0x1784,
    kStringCorruptText = 0x1785,
    kStringFatalTitle = 0x1788,
    kStringFatalMemory = 0x1789,
    kStringFatalFailure = 0x178A
};

struct GenericArray
{
    unsigned int count;
    unsigned int capacity;
    unsigned int growth;
    void** data;
};

struct GenericShowInfo
{
    HINSTANCE instance;
    HWND owner;
    void* streamFromFile;
    void* streamCallback;
    const wchar_t* gameStyleLabel;
    GenericArray* gameStyleNames;
    GenericArray* gameStyleThumbnails;
    int selectedGameStyle;
    const wchar_t* boardStyleLabel;
    GenericArray* boardStyleNames;
    GenericArray* boardStyleThumbnails;
    int selectedBoardStyle;
    const wchar_t* randomLabel;
    bool randomArt;
};

bool s_rememberSaveOnExit = false;
bool s_appearanceAccepted = false;
GenericShowInfo* s_appearanceInfo = 0;

void SetLocalizedControlText(HWND dialog, int controlId, const wchar_t* source)
{
    if (!source)
        return;
    wchar_t* text = LocalizeMessage(source);
    if (!text)
        return;
    SetDlgItemTextW(dialog, controlId, text);
    LocalFree(text);
}

IStream* OpenThumbnailStream(const wchar_t* path, void* streamFromFile)
{
    if (!path || !streamFromFile)
        return 0;
    typedef IStream*(__stdcall * OpenStream)(const wchar_t*);
    return reinterpret_cast<OpenStream>(streamFromFile)(path);
}

HBITMAP CreateThumbnailBitmap(IStream* stream, unsigned int canvasWidth, unsigned int canvasHeight)
{
    using namespace Gdiplus::DllExports;
    if (!stream)
        return 0;
    Gdiplus::GpBitmap* image = 0;
    if (GdipCreateBitmapFromStream(stream, &image) != Gdiplus::Ok || !image)
        return 0;
    UINT width = 0, height = 0;
    GdipGetImageWidth(image, &width);
    GdipGetImageHeight(image, &height);
    HBITMAP bitmap = 0;
    if (!width || !height || width > canvasWidth || height > canvasHeight)
    {
        GdipDisposeImage(image);
        return 0;
    }
    BITMAPINFO info;
    memset(&info, 0, sizeof(info));
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = static_cast<LONG>(canvasWidth);
    info.bmiHeader.biHeight = -static_cast<LONG>(canvasHeight);
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    unsigned char* pixels = 0;
    bitmap = CreateDIBSection(0, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&pixels), 0, 0);
    if (!bitmap || !pixels)
    {
        if (bitmap)
            DeleteObject(bitmap);
        GdipDisposeImage(image);
        return 0;
    }
    memset(pixels, 0, canvasWidth * canvasHeight * 4);
    Gdiplus::Rect area(0, 0, width, height);
    Gdiplus::BitmapData source;
    if (GdipBitmapLockBits(image, &area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &source) == Gdiplus::Ok)
    {
        unsigned int offsetX = (canvasWidth - width) / 2;
        unsigned int offsetY = (canvasHeight - height) / 2;
        const unsigned char* rowSource = static_cast<const unsigned char*>(source.Scan0);
        unsigned char* rowTarget = pixels + (offsetY * canvasWidth + offsetX) * 4;
        for (UINT y = 0; y < height; ++y)
        {
            memcpy(rowTarget, rowSource, width * 4);
            rowSource += source.Stride;
            rowTarget += canvasWidth * 4;
        }
        GdipBitmapUnlockBits(image, &source);
    }
    GdipDisposeImage(image);
    return bitmap;
}

void PopulateStyleList(HWND dialog, int controlId, GenericArray* names, GenericArray* thumbnails, void* streamFromFile,
                       int selected)
{
    HWND list = GetDlgItem(dialog, controlId);
    if (!list)
        return;
    LONG style = GetWindowLongW(list, GWL_STYLE);
    bool report = (style & LVS_TYPEMASK) == LVS_REPORT;
    if (report)
    {
        LVCOLUMNW column;
        memset(&column, 0, sizeof(column));
        column.mask = LVCF_WIDTH | LVCF_TEXT;
        column.cx = 360;
        column.pszText = const_cast<wchar_t*>(L"");
        SendMessageW(list, LVM_INSERTCOLUMNW, 0, reinterpret_cast<LPARAM>(&column));
    }
    if (!names)
        return;

    HIMAGELIST images = 0;
    unsigned int imageWidth = 0, imageHeight = 0;
    if (!report && thumbnails)
    {
        struct LoadedThumbnail
        {
            IStream* stream;
        };
        unsigned int count = thumbnails->count;
        if (count > names->count)
            count = names->count;
        LoadedThumbnail* loaded = new LoadedThumbnail[count];
        memset(loaded, 0, sizeof(LoadedThumbnail) * count);
        using namespace Gdiplus::DllExports;
        for (unsigned int i = 0; i < count; ++i)
        {
            const wchar_t* path = reinterpret_cast<const wchar_t*>(thumbnails->data[i]);
            IStream* stream = OpenThumbnailStream(path, streamFromFile);
            loaded[i].stream = stream;
            if (!stream)
                continue;
            Gdiplus::GpBitmap* image = 0;
            if (GdipCreateBitmapFromStream(stream, &image) == Gdiplus::Ok && image)
            {
                UINT width = 0, height = 0;
                GdipGetImageWidth(image, &width);
                GdipGetImageHeight(image, &height);
                if (width > imageWidth)
                    imageWidth = width;
                if (height > imageHeight)
                    imageHeight = height;
                GdipDisposeImage(image);
            }
        }
        if (imageWidth && imageHeight)
        {
            images = ImageList_Create(static_cast<int>(imageWidth), static_cast<int>(imageHeight), ILC_COLOR32,
                                      static_cast<int>(count), 0);
            if (images)
            {
                for (unsigned int i = 0; i < count; ++i)
                {
                    if (!loaded[i].stream)
                    {
                        continue;
                    }
                    LARGE_INTEGER zero = {};
                    loaded[i].stream->Seek(zero, STREAM_SEEK_SET, 0);
                    HBITMAP bitmap = CreateThumbnailBitmap(loaded[i].stream, imageWidth, imageHeight);
                    if (bitmap)
                    {
                        ImageList_Add(images, bitmap, 0);
                        DeleteObject(bitmap);
                    }
                    loaded[i].stream->Release();
                    loaded[i].stream = 0;
                }
                SendMessageW(list, LVM_SETIMAGELIST, LVSIL_NORMAL, reinterpret_cast<LPARAM>(images));
                SendMessageW(list, LVM_SETICONSPACING, 0, MAKELPARAM(imageWidth + 14, imageHeight + 24));
            }
        }
        for (unsigned int i = 0; i < count; ++i)
        {
            if (loaded[i].stream)
                loaded[i].stream->Release();
        }
        delete[] loaded;
    }

    for (unsigned int i = 0; i < names->count; ++i)
    {
        const wchar_t* name = reinterpret_cast<const wchar_t*>(names->data[i]);
        wchar_t* localized = LocalizeMessage(name ? name : L"");
        LVITEMW item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT;
        item.iItem = static_cast<int>(i);
        item.iSubItem = 0;
        item.pszText = localized ? localized : const_cast<wchar_t*>(L"");
        if (!report && images)
        {
            item.mask |= LVIF_IMAGE;
            item.iImage = thumbnails && i < thumbnails->count ? static_cast<int>(i) : -1;
        }
        SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item));
        if (localized)
            LocalFree(localized);
    }
    if (selected >= 0 && static_cast<unsigned int>(selected) < names->count)
    {
        LVITEMW stateItem;
        memset(&stateItem, 0, sizeof(stateItem));
        stateItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
        stateItem.state = LVIS_SELECTED | LVIS_FOCUSED;
        SendMessageW(list, LVM_SETITEMSTATE, selected, reinterpret_cast<LPARAM>(&stateItem));
        SendMessageW(list, LVM_ENSUREVISIBLE, selected, FALSE);
    }
}
int GetSelectedStyle(HWND dialog, int controlId)
{
    HWND list = GetDlgItem(dialog, controlId);
    if (!list)
        return -1;
    return static_cast<int>(SendMessageW(list, LVM_GETNEXTITEM, static_cast<WPARAM>(-1), LVNI_SELECTED));
}

INT_PTR CALLBACK ExitGameDialogProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_INITDIALOG)
    {
        DialogHelper::CenterDialog(hwnd);
        return TRUE;
    }
    if (message == WM_COMMAND)
    {
        unsigned int commandId = LOWORD(wParam);
        if (commandId == IDCANCEL || commandId == kMemberGame || commandId == kMemberDontSave)
        {
            DialogHelper::DismissDialog(hwnd, static_cast<int>(commandId));
        }
        else if (commandId == kMemberRememberSave)
        {
            s_rememberSaveOnExit = SendMessageW(reinterpret_cast<HWND>(lParam), BM_GETCHECK, 0, 0) == BST_CHECKED;
        }
        return TRUE;
    }
    return FALSE;
}

INT_PTR CALLBACK AppearanceDialogProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (message == WM_INITDIALOG)
    {
        if (s_appearanceInfo)
        {
            SetLocalizedControlText(hwnd, kControlGameLabel, s_appearanceInfo->gameStyleLabel);
            SetLocalizedControlText(hwnd, kControlBoardLabel, s_appearanceInfo->boardStyleLabel);
            SetLocalizedControlText(hwnd, kControlRandomArt, s_appearanceInfo->randomLabel);
            PopulateStyleList(hwnd, kControlGameList, s_appearanceInfo->gameStyleNames,
                              s_appearanceInfo->gameStyleThumbnails, s_appearanceInfo->streamFromFile,
                              s_appearanceInfo->selectedGameStyle);
            PopulateStyleList(hwnd, kControlBoardList, s_appearanceInfo->boardStyleNames,
                              s_appearanceInfo->boardStyleThumbnails, s_appearanceInfo->streamFromFile,
                              s_appearanceInfo->selectedBoardStyle);
            CheckDlgButton(hwnd, kControlRandomArt, s_appearanceInfo->randomArt ? BST_CHECKED : BST_UNCHECKED);
            DialogHelper::CenterDialog(hwnd);
        }
        return TRUE;
    }
    if (message == WM_COMMAND)
    {
        unsigned int commandId = LOWORD(wParam);
        if (commandId == kButtonChangeAppearanceOk)
        {
            if (s_appearanceInfo)
            {
                s_appearanceInfo->selectedGameStyle = GetSelectedStyle(hwnd, kControlGameList);
                s_appearanceInfo->selectedBoardStyle = GetSelectedStyle(hwnd, kControlBoardList);
                s_appearanceInfo->randomArt = IsDlgButtonChecked(hwnd, kControlRandomArt) == BST_CHECKED;
            }
            s_appearanceAccepted = true;
            DialogHelper::DismissDialog(hwnd, 0);
        }
        else if (commandId == kButtonChangeAppearanceCancel)
        {
            s_appearanceAccepted = false;
            DialogHelper::DismissDialog(hwnd, 0);
        }
        return TRUE;
    }
    if (message == WM_CLOSE)
    {
        s_appearanceAccepted = false;
        DialogHelper::DismissDialog(hwnd, 0);
        return TRUE;
    }
    return FALSE;
}
}

namespace SharedDialogs
{
namespace ChangeAppearance
{
struct SShowInfo
{
    HINSTANCE instance;
    HWND owner;
    void* streamFromFile;
    void* streamCallback;
    const wchar_t* gameStyleLabel;
    void* gameStyleNames;
    void* gameStyleThumbnails;
    int selectedGameStyle;
    const wchar_t* boardStyleLabel;
    void* boardStyleNames;
    void* boardStyleThumbnails;
    int selectedBoardStyle;
    const wchar_t* randomLabel;
    bool randomArt;
};

bool __stdcall Show(SShowInfo& info)
{
    s_appearanceInfo = reinterpret_cast<GenericShowInfo*>(&info);
    s_appearanceAccepted = false;
    DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(kDialogChangeAppearance), info.owner, AppearanceDialogProc, 2, false, 0,
                               0);
    s_appearanceInfo = 0;
    return s_appearanceAccepted;
}
}
namespace FatalDialog
{
enum Reason
{
    Failure = 0
};
int __stdcall Show(Reason reason)
{
    unsigned int textId = reason ? kStringFatalMemory : kStringFatalFailure;
    DialogHelper::ShowMessageBox(kStringFatalTitle, textId, 1, MAKEINTRESOURCEW(0xFFFE), 0, 0, true);
    ExitProcess(0);
    return 0;
}
}
namespace ExitGame
{
int __stdcall Show(HWND hwnd, bool mediaCenter, bool* remember)
{
    const TASKDIALOG_BUTTON buttons[] = {{-1, MAKEINTRESOURCEW(kStringExitSave)},
                                         {-2, MAKEINTRESOURCEW(kStringExitDontSave)},
                                         {IDCANCEL, MAKEINTRESOURCEW(kStringExitCancel)}};
    unsigned int results[3] = {kMemberGame, kMemberDontSave, IDCANCEL};
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION;
    config.pszWindowTitle = MAKEINTRESOURCEW(kStringExitTitle);
    config.pszMainInstruction = MAKEINTRESOURCEW(kStringExitInstruction);
    config.pszVerificationText = MAKEINTRESOURCEW(kStringExitRemember);
    config.cButtons = 3;
    config.pButtons = buttons;
    config.nDefaultButton = kMemberGame;
    int result;
    if (mediaCenter)
    {
        s_rememberSaveOnExit = false;
        result = DialogHelper::DialogBoxMCE(MAKEINTRESOURCEW(kDialogExitGameMediaCenter), hwnd, ExitGameDialogProc, 2,
                                            false, kTitleSavedGameFound, 0);
        if (remember)
            *remember = s_rememberSaveOnExit;
    }
    else
    {
        result = DialogHelper::ShowDialog(&config, kDialogExitGame, results, 3, 0, remember);
    }
    if (result == IDCANCEL)
        return 3;
    if (result == kMemberDontSave)
        return 2;
    return 1;
}
}
namespace OptionsChanged
{
bool __stdcall Show(HWND hwnd, bool mediaCenter)
{
    const TASKDIALOG_BUTTON buttons[] = {{IDOK, MAKEINTRESOURCEW(kStringOptionsNewGame)},
                                         {IDCANCEL, MAKEINTRESOURCEW(kStringOptionsFinishGame)}};
    unsigned int results[2] = {IDOK, IDCANCEL};
    TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
    config.hwndParent = hwnd;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_USE_COMMAND_LINKS;
    config.pszWindowTitle = MAKEINTRESOURCEW(kStringOptionsTitle);
    config.pszMainInstruction = MAKEINTRESOURCEW(kStringOptionsInstruction);
    config.cButtons = 2;
    config.pButtons = buttons;
    config.nDefaultButton = IDOK;
    int result =
        DialogHelper::ShowDialog(&config, mediaCenter ? kDialogOptionsChangedMediaCenter : kDialogOptionsChanged,
                                 results, 2, mediaCenter ? kTitleSavedGameFound : 0, 0);
    return result == IDOK;
}
}
namespace OverwriteSavedGame
{

int __stdcall Show()
{
    return 6;
}
}
namespace CorruptSaveDialog
{
int __stdcall Show()
{
    return DialogHelper::ShowMessageBox(kStringCorruptTitle, kStringCorruptText, 1, MAKEINTRESOURCEW(0xFFFF), 0, 0,
                                        true);
}
}
}

Str __stdcall RequestGetUsername(unsigned long size)
{
    Str result(L"");
    if (!size || size > 0x8000)
        return result;
    wchar_t* buffer = new wchar_t[size];
    if (!buffer)
        return result;
    ULONG length = size;
    if (GetUserNameExW(NameDisplay, buffer, &length) || (length = size, GetUserNameW(buffer, &length)))
    {
        buffer[size - 1] = 0;
        result = Str(buffer);
    }
    delete[] buffer;
    return result;
}

namespace
{
void EatMessages(UINT minimum, UINT maximum)
{
    MSG message;
    while (PeekMessageW(&message, 0, minimum, maximum, PM_REMOVE))
    {
    }
}
}
