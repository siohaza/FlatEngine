#include "gdiplus_chess.h"

// FUNCTION: CHESS 0x0103bdca
Gdiplus::Status Gdiplus::Brush::SetStatus(Status status) const
{
    Status result = status;
    if (result)
        const_cast<Brush*>(this)->m_status = result;
    else
        result = Ok;
    return result;
}

Gdiplus::Status Gdiplus::Image::SetStatus(Status status) const
{
    Status result = status;
    if (result)
        const_cast<Image*>(this)->m_status = result;
    else
        result = Ok;
    return result;
}

// FUNCTION: CHESS 0x0103be0a
Gdiplus::SolidBrush::~SolidBrush()
{
    GdipDeleteBrush(m_nativeBrush);
}

// FUNCTION: CHESS 0x0103be19
Gdiplus::StringFormat::StringFormat(int formatFlags, unsigned short language)
{
    m_native = 0;
    m_status = static_cast<Status>(GdipCreateStringFormat(formatFlags, language, &m_native));
}

// FUNCTION: CHESS 0x0103be3a
Gdiplus::StringFormat::~StringFormat()
{
    GdipDeleteStringFormat(m_native);
}

// FUNCTION: CHESS 0x0103be42
Gdiplus::Graphics::~Graphics()
{
    GdipDeleteGraphics(m_nativeGraphics);
}

// FUNCTION: CHESS 0x0103be4a
Gdiplus::Status Gdiplus::Graphics::SetStatus(Status status) const
{
    Status result = status;
    if (result)
        const_cast<Graphics*>(this)->m_status = result;
    else
        result = Ok;
    return result;
}

// FUNCTION: CHESS 0x0103be61
Gdiplus::FontFamily::FontFamily(const wchar_t* name, const FontCollection* collection)
{
    m_native = 0;
    void* nativeCollection = collection ? collection->m_native : 0;
    m_status = static_cast<Status>(GdipCreateFontFamilyFromName(name, nativeCollection, &m_native));
}

// FUNCTION: CHESS 0x0103be8e
Gdiplus::FontFamily::~FontFamily()
{
    GdipDeleteFontFamily(m_native);
}

// FUNCTION: CHESS 0x0103be96
Gdiplus::Font::~Font()
{
    GdipDeleteFont(m_native);
}

// FUNCTION: CHESS 0x0103be9e
Gdiplus::Bitmap::Bitmap(HINSTANCE instance, const wchar_t* name)
{
    void* nativeBitmap = 0;
    m_status = static_cast<Status>(GdipCreateBitmapFromResource(instance, name, &nativeBitmap));
    m_nativeImage = nativeBitmap;
}

Gdiplus::Image::~Image()
{
    GdipDisposeImage(m_nativeImage);
}

// FUNCTION: CHESS 0x0103c346
Gdiplus::SolidBrush::SolidBrush(const Color& color)
{
    void* nativeBrush = 0;
    m_status = static_cast<Status>(6);
    m_status = static_cast<Status>(GdipCreateSolidFill(color.m_value, &nativeBrush));
    m_nativeBrush = nativeBrush;
}

// FUNCTION: CHESS 0x0103c37f
Gdiplus::Status Gdiplus::StringFormat::SetFormatFlags(int flags)
{
    Status result = static_cast<Status>(GdipSetStringFormatFlags(m_native, flags));
    if (result)
        m_status = result;
    return result;
}

// FUNCTION: CHESS 0x0103c39d
Gdiplus::Status Gdiplus::StringFormat::SetAlignment(StringAlignment alignment)
{
    Status result = static_cast<Status>(GdipSetStringFormatAlign(m_native, alignment));
    if (result)
        m_status = result;
    return result;
}

// FUNCTION: CHESS 0x0103c3bb
Gdiplus::Status Gdiplus::StringFormat::SetLineAlignment(StringAlignment alignment)
{
    Status result = static_cast<Status>(GdipSetStringFormatLineAlign(m_native, alignment));
    if (result)
        m_status = result;
    return result;
}

// FUNCTION: CHESS 0x0103c3d9
Gdiplus::Graphics::Graphics(HDC hdc)
{
    void* nativeGraphics = 0;
    m_status = static_cast<Status>(GdipCreateFromHDC(hdc, &nativeGraphics));
    m_nativeGraphics = nativeGraphics;
}

// FUNCTION: CHESS 0x0103c401
Gdiplus::Status Gdiplus::Graphics::SetTextRenderingHint(TextRenderingHint hint)
{
    Status result = static_cast<Status>(GdipSetTextRenderingHint(m_nativeGraphics, hint));
    return SetStatus(result);
}

// FUNCTION: CHESS 0x0103c420
Gdiplus::Status Gdiplus::Graphics::DrawString(const wchar_t* text, int length, const Font* font,
                                              const RectF& layoutRect, const StringFormat* format, const Brush* brush)
{
    void* nativeBrush = brush ? brush->m_nativeBrush : 0;
    void* nativeFormat = format ? format->m_native : 0;
    void* nativeFont = font ? font->m_native : 0;
    Status result = static_cast<Status>(
        GdipDrawString(m_nativeGraphics, text, length, nativeFont, &layoutRect, nativeFormat, nativeBrush));
    return SetStatus(result);
}

// FUNCTION: CHESS 0x0103c470
Gdiplus::Status Gdiplus::Graphics::DrawImage(Image* image, int x, int y, int width, int height)
{
    void* nativeImage = image ? image->m_nativeImage : 0;
    Status result = static_cast<Status>(GdipDrawImageRectI(m_nativeGraphics, nativeImage, x, y, width, height));
    return SetStatus(result);
}

// FUNCTION: CHESS 0x0103c4a7
Gdiplus::Font::Font(const FontFamily* family, float size, int style, Unit unit)
{
    void* nativeFont = 0;
    void* nativeFamily = family ? family->m_native : 0;
    m_status = static_cast<Status>(GdipCreateFont(nativeFamily, size, style, unit, &nativeFont));
    m_native = nativeFont;
}

// FUNCTION: CHESS 0x0103c621
Gdiplus::Brush* Gdiplus::Brush::Clone() const
{
    void* nativeClone = 0;
    Status result = static_cast<Status>(GdipCloneBrush(m_nativeBrush, &nativeClone));
    SetStatus(result);
    Brush* clone = static_cast<Brush*>(GdipAlloc(sizeof(Brush)));
    if (clone)
    {
        clone->m_nativeBrush = nativeClone;
        clone->m_status = m_status;
    }
    else
    {
        clone = 0;
    }
    if (!clone)
        GdipDeleteBrush(nativeClone);
    return clone;
}

// FUNCTION: CHESS 0x0103c676
Gdiplus::Image* Gdiplus::Image::Clone() const
{
    void* nativeClone = 0;
    Status result = static_cast<Status>(GdipCloneImage(m_nativeImage, &nativeClone));
    SetStatus(result);
    Image* clone = static_cast<Image*>(GdipAlloc(16));
    if (clone)
    {
        clone->m_nativeImage = nativeClone;
        clone->m_status = m_status;
    }
    else
    {
        clone = 0;
    }
    return clone;
}
