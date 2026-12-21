#include "../runtime/core/gdiplus_runtime.h"

// FUNCTION: PURBLEPLACE 0x0104b96f
unsigned int Gdiplus::Image::GetWidth()
{
    int width = 0;
    int status = GdipGetImageWidth(nativeImage, &width);
    SetStatus(static_cast<Status>(status));
    return static_cast<unsigned int>(width);
}

// FUNCTION: PURBLEPLACE 0x0104b996
unsigned int Gdiplus::Image::GetHeight()
{
    int height = 0;
    int status = GdipGetImageHeight(nativeImage, &height);
    SetStatus(static_cast<Status>(status));
    return static_cast<unsigned int>(height);
}

// FUNCTION: PURBLEPLACE 0x0104b9df
Gdiplus::Graphics::Graphics(HDC hdc)
{
    void* graphics = 0;
    int status = GdipCreateFromHDC(hdc, &graphics);
    this->status = status;
    nativeGraphics = graphics;
}

// FUNCTION: PURBLEPLACE 0x0104ba07
float Gdiplus::Graphics::GetDpiY() const
{
    float dpi;
    int result = GdipGetDpiY(nativeGraphics, &dpi);
    SetStatus(static_cast<Status>(result));
    return dpi;
}

// FUNCTION: PURBLEPLACE 0x0104ba29
Gdiplus::Status Gdiplus::Graphics::DrawImage(Image* image, int x, int y)
{
    void* native = image ? image->nativeImage : 0;
    return SetStatus(static_cast<Status>(GdipDrawImageI(nativeGraphics, native, x, y)));
}

// FUNCTION: PURBLEPLACE 0x0104c5f4
Gdiplus::Status Gdiplus::Graphics::DrawImage(Image* image, int x, int y, int width, int height)
{
    void* native = image ? image->nativeImage : 0;
    return SetStatus(static_cast<Status>(GdipDrawImageRectI(nativeGraphics, native, x, y, width, height)));
}
