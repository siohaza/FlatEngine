#pragma once
#include <windows.h>

extern "C"
{
    int __stdcall GdipDeleteBrush(void* brush);
    int __stdcall GdipDeleteGraphics(void* graphics);
    int __stdcall GdipDeleteStringFormat(void* format);
    int __stdcall GdipDeleteFontFamily(void* family);
    int __stdcall GdipDeleteFont(void* font);
    int __stdcall GdipDisposeImage(void* image);
    int __stdcall GdipCreateFromHDC(HDC hdc, void** graphics);
    int __stdcall GdipCreateStringFormat(int formatAttributes, unsigned short language, void** format);
    int __stdcall GdipCreateFontFamilyFromName(const wchar_t* name, void* collection, void** family);
    int __stdcall GdipCreateBitmapFromResource(HINSTANCE instance, const wchar_t* name, void** bitmap);
    int __stdcall GdipCreateSolidFill(unsigned int color, void** brush);
    int __stdcall GdipSetStringFormatFlags(void* format, int flags);
    int __stdcall GdipSetStringFormatAlign(void* format, int align);
    int __stdcall GdipSetStringFormatLineAlign(void* format, int align);
    int __stdcall GdipSetTextRenderingHint(void* graphics, int hint);
    int __stdcall GdipDrawString(void* graphics, const wchar_t* text, int length, void* font, const void* rect,
                                 void* format, void* brush);
    int __stdcall GdipDrawImageRectI(void* graphics, void* image, int x, int y, int width, int height);
    int __stdcall GdipCreateFont(void* family, float size, int style, int unit, void** font);
    int __stdcall GdipCloneBrush(void* brush, void** clone);
    int __stdcall GdipCloneImage(void* image, void** clone);
    void* __stdcall GdipAlloc(unsigned int size);
    void __stdcall GdipFree(void* memory);
}

namespace Gdiplus
{
enum Status
{
    Ok = 0
};
enum StringAlignment
{
    StringAlignmentNear = 0,
    StringAlignmentCenter = 1,
    StringAlignmentFar = 2
};
enum TextRenderingHint
{
    TextRenderingHintSystemDefault = 0
};
enum Unit
{
    UnitWorld = 0,
    UnitDisplay = 1,
    UnitPixel = 2,
    UnitPoint = 3,
    UnitInch = 4,
    UnitDocument = 5,
    UnitMillimeter = 6
};

struct Color
{
    unsigned int m_value;
};

struct RectF
{
    float X;
    float Y;
    float Width;
    float Height;
};

class FontCollection
{
  public:
    void* m_native;
};

class StringFormat
{
  public:
    StringFormat(int formatFlags, unsigned short language);
    ~StringFormat();
    Status SetFormatFlags(int flags);
    Status SetAlignment(StringAlignment alignment);
    Status SetLineAlignment(StringAlignment alignment);

    void* m_native;
    Status m_status;
};

class FontFamily
{
  public:
    FontFamily(const wchar_t* name, const FontCollection* collection);
    ~FontFamily();

    void* m_native;
    Status m_status;
};

class Font
{
  public:
    Font(const FontFamily* family, float size, int style, Unit unit);
    ~Font();

    void* m_native;
    Status m_status;
};

class Image
{
  public:
    virtual ~Image();
    virtual Image* Clone() const;
    __declspec(noinline) Status SetStatus(Status status) const;

    void* m_nativeImage;
    Status m_status;
};

class Bitmap : public Image
{
  public:
    Bitmap(HINSTANCE instance, const wchar_t* name);
};

class Brush
{
  public:
    virtual Brush* Clone() const;
    __declspec(noinline) Status SetStatus(Status status) const;

    void* m_nativeBrush;
    Status m_status;
};

class SolidBrush : public Brush
{
  public:
    SolidBrush(const Color& color);
    virtual ~SolidBrush();
};

class Graphics
{
  public:
    Graphics(HDC hdc);
    ~Graphics();
    __declspec(noinline) Status SetStatus(Status status) const;
    Status SetTextRenderingHint(TextRenderingHint hint);
    Status DrawString(const wchar_t* text, int length, const Font* font, const RectF& layoutRect,
                      const StringFormat* format, const Brush* brush);
    Status DrawImage(Image* image, int x, int y, int width, int height);

    void* m_nativeGraphics;
    Status m_status;
};
}
