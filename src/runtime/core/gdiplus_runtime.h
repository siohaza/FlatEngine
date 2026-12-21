#pragma once
#include <windows.h>

extern "C"
{
    __declspec(dllimport) int __stdcall GdipGetImageWidth(void* image, int* width);
    __declspec(dllimport) int __stdcall GdipGetImageHeight(void* image, int* height);
    __declspec(dllimport) int __stdcall GdipCreateFromHDC(HDC hdc, void** graphics);
    __declspec(dllimport) int __stdcall GdipDeleteGraphics(void* graphics);
    __declspec(dllimport) int __stdcall GdipGetDpiY(void* graphics, float* dpi);
    __declspec(dllimport) int __stdcall GdipDrawImageI(void* graphics, void* image, int x, int y);
    __declspec(dllimport) int __stdcall GdipDrawImageRectI(void* graphics, void* image, int x, int y, int width,
                                                           int height);
    __declspec(dllimport) int __stdcall GdipFree(void* memory);
}

namespace Gdiplus
{
enum Status
{
    Ok = 0
};
class Image
{
  public:
    int status;
    void* nativeImage;
    __declspec(noinline) unsigned int GetWidth();
    __declspec(noinline) unsigned int GetHeight();

  protected:
    __declspec(noinline) Status SetStatus(Status status) const;
};
class Graphics
{
  public:
    void* nativeGraphics;
    int status;
    Graphics(HDC hdc);
    ~Graphics()
    {
        GdipDeleteGraphics(nativeGraphics);
    }
    void operator delete(void* memory)
    {
        GdipFree(memory);
    }
    __declspec(noinline) float GetDpiY() const;
    __declspec(noinline) Status DrawImage(Image* image, int x, int y);
    __declspec(noinline) Status DrawImage(Image* image, int x, int y, int width, int height);

  protected:
    __declspec(noinline) Status SetStatus(Status status) const;
};
}
