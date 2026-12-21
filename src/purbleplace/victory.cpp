#include "victory.h"
#include "../runtime/core/gdiplus_runtime.h"
#include <objidl.h>

extern "C" __declspec(dllimport) int __stdcall GdipLoadImageFromStream(IStream* stream, void** image);
extern "C" __declspec(dllimport) int __stdcall GdipDisposeImage(void* image);

namespace
{
IStream* OpenRankImage(VictoryGame game, bool highDpi)
{
    static const WORD images[][2] = {{179, 177}, {180, 181}, {226, 227}};
    HMODULE executable = GetModuleHandleW(0);
    HRSRC resource = FindResourceW(executable, MAKEINTRESOURCEW(images[game][highDpi]), L"PNG");
    if (!resource)
        return 0;
    DWORD size = SizeofResource(executable, resource);
    const void* bytes = LockResource(LoadResource(executable, resource));
    IStream* stream = 0;
    if (!bytes || !size || FAILED(CreateStreamOnHGlobal(0, TRUE, &stream)))
        return 0;
    LARGE_INTEGER start = {};
    if (FAILED(stream->Write(bytes, size, 0)) || FAILED(stream->Seek(start, STREAM_SEEK_SET, 0)))
    {
        stream->Release();
        return 0;
    }
    return stream;
}

void DrawRank(HWND dialog, Gdiplus::Graphics& graphics, VictoryGame game, int count)
{
    RECT heading, label;
    if (!GetWindowRect(GetDlgItem(dialog, 1132), &heading) || !GetWindowRect(GetDlgItem(dialog, 1133), &label))
        return;
    MapWindowPoints(0, dialog, reinterpret_cast<POINT*>(&heading), 2);
    MapWindowPoints(0, dialog, reinterpret_cast<POINT*>(&label), 2);
    const int available = label.top - heading.bottom;
    if (available <= 0)
        return;

    const bool highDpi = graphics.GetDpiY() > 96.0f;
    IStream* stream = OpenRankImage(game, highDpi);
    if (!stream)
        return;
    Gdiplus::Image image = {};
    if (GdipLoadImageFromStream(stream, &image.nativeImage) == Gdiplus::Ok)
    {
        int width = image.GetWidth();
        int height = image.GetHeight();
        if (width > 0 && height > 0)
        {
            const bool shop = game == PurbleShop;
            if (!shop && height > available)
            {
                width = width * available / height;
                height = available;
            }
            const int gap = shop ? (highDpi ? 5 : 10) : (highDpi ? 1 : 2);
            const int step = width + gap;
            int x = heading.right / 2 - count * step / 2;
            const int y = heading.bottom + available / 2 - height / 2;
            for (int i = 0; i < count; ++i, x += step)
            {
                if (shop)
                    graphics.DrawImage(&image, x, y);
                else
                    graphics.DrawImage(&image, x, y, width, height);
            }
        }
        GdipDisposeImage(image.nativeImage);
    }
    stream->Release();
}
}

void PaintVictoryRank(HWND dialog, VictoryGame game, int rank)
{
    PAINTSTRUCT paint;
    HDC dc = BeginPaint(dialog, &paint);
    if (dc && rank >= 0)
    {
        Gdiplus::Graphics graphics(dc);
        DrawRank(dialog, graphics, game, rank + 1);
    }
    EndPaint(dialog, &paint);
}
