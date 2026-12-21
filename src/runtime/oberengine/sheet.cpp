#include "sheet.h"
#include "../../purbleplace/engine.h"
#include <d3d9.h>
#include <gdiplus.h>
#include <fdi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace
{

IStream* OpenData(HMODULE module, const wchar_t* name)
{
    wchar_t resourceName[512];
    wcsncpy_s(resourceName, 512, name, _TRUNCATE);
    for (wchar_t* p = resourceName; *p; ++p)
    {
        if (*p == L'/')
            *p = L'\\';
    }
    HRSRC resource = FindResourceW(module, resourceName, L"DATA");
    if (!resource)
        return 0;
    DWORD size = SizeofResource(module, resource);
    const void* bytes = LockResource(LoadResource(module, resource));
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

struct Cabinet
{
    IStream* input;
    IStream* output;
    bool complete;
};
#ifdef __GNUC__
__thread Cabinet* activeCabinet;
#else
__declspec(thread) Cabinet* activeCabinet;
#endif
enum StreamHandle
{
    CabinetFile = 1,
    BitmapFile = 2
};

FNOPEN(OpenCabinet)
{
    LARGE_INTEGER start = {};
    return SUCCEEDED(activeCabinet->input->Seek(start, STREAM_SEEK_SET, 0)) ? CabinetFile : -1;
}

FNREAD(ReadCabinet)
{
    ULONG bytes = 0;
    if (hf != CabinetFile || FAILED(activeCabinet->input->Read(pv, cb, &bytes)))
        return UINT_MAX;
    return bytes;
}

FNSEEK(SeekCabinet)
{
    LARGE_INTEGER offset;
    offset.QuadPart = dist;
    ULARGE_INTEGER position;
    if (hf != CabinetFile || FAILED(activeCabinet->input->Seek(offset, seektype, &position)))
        return -1;
    return position.LowPart;
}

FNWRITE(WriteBitmap)
{
    ULONG bytes = 0;
    if (hf != BitmapFile || FAILED(activeCabinet->output->Write(pv, cb, &bytes)))
        return UINT_MAX;
    return bytes;
}

FNCLOSE(CloseStream)
{
    return 0;
}
FNALLOC(Allocate)
{
    return malloc(cb);
}
FNFREE(Free)
{
    free(pv);
}

FNFDINOTIFY(ExtractBitmap)
{
    switch (fdint)
    {
    case fdintCOPY_FILE:
        return activeCabinet->complete ? -1 : BitmapFile;
    case fdintCLOSE_FILE_INFO:
        activeCabinet->complete = true;
        return TRUE;
    case fdintNEXT_CABINET:
        return -1;
    default:
        return 0;
    }
}

IStream* UnpackAlpha(IStream* input)
{
    Cabinet cabinet = {input, 0, false};
    if (FAILED(CreateStreamOnHGlobal(0, TRUE, &cabinet.output)))
        return 0;
    ERF error = {};
    HFDI decoder =
        FDICreate(Allocate, Free, OpenCabinet, ReadCabinet, WriteBitmap, CloseStream, SeekCabinet, cpuUNKNOWN, &error);
    bool success = false;
    if (decoder)
    {
        Cabinet* previous = activeCabinet;
        activeCabinet = &cabinet;
        char name[] = "alpha.cab";
        char path[] = "";
        success = FDICopy(decoder, name, path, 0, ExtractBitmap, 0, 0) != FALSE;
        FDIDestroy(decoder);
        activeCabinet = previous;
    }
    LARGE_INTEGER start = {};
    if (success && cabinet.complete && SUCCEEDED(cabinet.output->Seek(start, STREAM_SEEK_SET, 0)))
        return cabinet.output;
    cabinet.output->Release();
    return 0;
}

class SheetBitmap
{
  public:
    explicit SheetBitmap(IStream* stream) : image(0), width(0), height(0)
    {
        using namespace Gdiplus::DllExports;
        if (stream && GdipCreateBitmapFromStream(stream, &image) == Gdiplus::Ok)
        {
            GdipGetImageWidth(image, &width);
            GdipGetImageHeight(image, &height);
        }
    }

    ~SheetBitmap()
    {
        if (image)
            Gdiplus::DllExports::GdipDisposeImage(image);
    }

    Gdiplus::GpBitmap* image;
    UINT width, height;

  private:
    SheetBitmap(const SheetBitmap&);
    SheetBitmap& operator=(const SheetBitmap&);
};

IDirect3DTexture9* Combine(IDirect3DDevice9& device, IStream* jpeg, IStream* mask, bool forceOpaque = false)
{
    using namespace Gdiplus::DllExports;
    SheetBitmap color(jpeg), alpha(mask);
    const UINT width = color.width;
    const UINT height = color.height;
    if (!width || !height || (mask && (width != alpha.width || height != alpha.height)))
        return 0;

    Gdiplus::Rect area(0, 0, width, height);
    Gdiplus::BitmapData rgb, opacity;
    if (GdipBitmapLockBits(color.image, &area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &rgb) != Gdiplus::Ok)
        return 0;
    if (mask && GdipBitmapLockBits(alpha.image, &area, Gdiplus::ImageLockModeRead, PixelFormat8bppIndexed, &opacity) !=
                    Gdiplus::Ok)
    {
        GdipBitmapUnlockBits(color.image, &rgb);
        return 0;
    }

    UINT texWidth = 1, texHeight = 1;
    while (texWidth < width)
        texWidth <<= 1;
    while (texHeight < height)
        texHeight <<= 1;
    IDirect3DTexture9* texture = 0;
    if ((!mask || opacity.Stride >= 0) &&
        SUCCEEDED(device.CreateTexture(texWidth, texHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture, 0)))
    {
        D3DLOCKED_RECT target;
        HRESULT result = texture->LockRect(0, &target, 0, 0);
        if (SUCCEEDED(result))
        {
            const BYTE* colors = static_cast<const BYTE*>(rgb.Scan0);
            const BYTE* coverage = mask ? static_cast<const BYTE*>(opacity.Scan0) : 0;
            BYTE* row = static_cast<BYTE*>(target.pBits);
            for (UINT y = 0; y < texHeight; ++y)
            {
                DWORD* pixels = reinterpret_cast<DWORD*>(row);
                if (y < height)
                {
                    const DWORD* source = reinterpret_cast<const DWORD*>(colors);
                    if (mask)
                    {
                        for (UINT x = 0; x < width; ++x)
                            pixels[x] = (static_cast<DWORD>(coverage[x]) << 24) | (source[x] & 0xffffff);
                        coverage += opacity.Stride;
                    }
                    else if (forceOpaque)
                    {
                        for (UINT x = 0; x < width; ++x)
                            pixels[x] = source[x] | 0xFF000000u;
                    }
                    else
                    {
                        memcpy(pixels, source, width * sizeof(DWORD));
                    }
                    colors += rgb.Stride;
                }
                for (UINT x = y < height ? width : 0; x < texWidth; ++x)
                    pixels[x] = 0;
                row += target.Pitch;
            }
            result = texture->UnlockRect(0);
        }
        if (FAILED(result))
        {
            texture->Release();
            texture = 0;
        }
    }
    if (mask)
        GdipBitmapUnlockBits(alpha.image, &opacity);
    GdipBitmapUnlockBits(color.image, &rgb);
    return texture;
}

}

void SheetTexture::Release()
{
    if (--references == 0)
    {
        for (unsigned int i = 0; i < partCount; ++i)
            if (parts[i])
                parts[i]->Release();
        delete this;
    }
}

namespace
{
IDirect3DTexture9* LoadRawSheet(IDirect3DDevice9& device, HMODULE resources, const wchar_t* path)
{
    wchar_t colorName[MAX_PATH], alphaName[MAX_PATH];
    if (!resources || !path)
        return 0;
    const wchar_t* extension = wcsrchr(path, L'.');
    if (!extension)
        return 0;
    if (!_wcsicmp(extension, L".jpg") || !_wcsicmp(extension, L".png"))
    {
        IStream* stream = OpenData(resources, path);
        if (!stream)
            return 0;
        IDirect3DTexture9* texture = Combine(device, stream, 0, _wcsicmp(extension, L".jpg") == 0);
        stream->Release();
        return texture;
    }
    if (_wcsicmp(extension, L".sht") != 0 || extension - path >= MAX_PATH)
        return 0;
    const int length = extension - path;
    if (_snwprintf_s(colorName, MAX_PATH, _TRUNCATE, L"%.*s.JPG", length, path) < 0 ||
        _snwprintf_s(alphaName, MAX_PATH, _TRUNCATE, L"%.*s.BMP.CAB", length, path) < 0)
        return 0;
    IStream* color = OpenData(resources, colorName);
    if (!color)
        return 0;
    IStream* archive = OpenData(resources, alphaName);
    IStream* mask = archive ? UnpackAlpha(archive) : 0;
    if (archive)
        archive->Release();
    IDirect3DTexture9* texture = mask ? Combine(device, color, mask) : 0;
    if (mask)
        mask->Release();
    color->Release();
    return texture;
}

bool InsertBeforeExtension(const wchar_t* path, const wchar_t* insert, wchar_t* out, unsigned int outChars)
{
    if (!path || !insert || !out || !outChars)
        return false;
    const wchar_t* dot = wcsrchr(path, L'.');
    if (!dot)
        return false;
    const int prefixLength = static_cast<int>(dot - path);
    return _snwprintf_s(out, outChars, _TRUNCATE, L"%.*s%s%s", prefixLength, path, insert, dot) >= 0;
}

void NormalizePath(const wchar_t* path, wchar_t* out, unsigned int outChars)
{
    if (!out || !outChars)
        return;
    unsigned int i = 0;
    if (path)
    {
        for (; i + 1 < outChars && path[i]; ++i)
            out[i] = path[i] == L'/' ? L'\\' : path[i];
    }
    out[i] = 0;
}

const char* FindAttribute(const char* start, const char* end, const char* key, const char*& valueEnd)
{
    const size_t keyLength = strlen(key);
    for (const char* p = start; p + keyLength < end; ++p)
    {
        if (p > start)
        {
            const unsigned char before = static_cast<unsigned char>(p[-1]);
            if (before != ' ' && before != '\t' && before != '\r' && before != '\n')
                continue;
        }
        if (_strnicmp(p, key, keyLength) != 0)
            continue;
        const char* q = p + keyLength;
        while (q < end && (*q == ' ' || *q == '\t'))
            ++q;
        if (q >= end || *q != '=')
            continue;
        ++q;
        while (q < end && (*q == ' ' || *q == '\t'))
            ++q;
        if (q >= end || *q != '"')
            continue;
        ++q;
        const char* closing = q;
        while (closing < end && *closing != '"')
            ++closing;
        if (closing >= end)
            return 0;
        valueEnd = closing;
        return q;
    }
    return 0;
}

bool FindSplitDims(HMODULE module, const wchar_t* path, unsigned int& width, unsigned int& height)
{
    if (!module || !path)
        return false;
    HRSRC resource = FindResourceW(module, L"SPLITLIST.XML", L"DATA");
    if (!resource)
        return false;
    DWORD size = SizeofResource(module, resource);
    const char* bytes = static_cast<const char*>(LockResource(LoadResource(module, resource)));
    if (!bytes || !size)
        return false;
    wchar_t normalized[512];
    NormalizePath(path, normalized, 512);
    const char* end = bytes + size;
    for (const char* p = bytes; p < end;)
    {
        const char* open = static_cast<const char*>(memchr(p, '<', end - p));
        if (!open)
            break;
        if (open + 8 < end && _strnicmp(open, "<Texture", 8) == 0)
        {
            const char* tagEnd = open + 8;
            while (tagEnd < end && *tagEnd != '>')
                ++tagEnd;
            const char* nameEnd = 0;
            const char* nameStart = FindAttribute(open + 8, tagEnd, "name", nameEnd);
            if (nameStart)
            {
                wchar_t name[512];
                unsigned int length = 0;
                for (const char* q = nameStart; q < nameEnd && length + 1 < 512; ++q)
                    name[length++] = static_cast<wchar_t>(static_cast<unsigned char>(*q));
                name[length] = 0;
                wchar_t normalizedName[512];
                NormalizePath(name, normalizedName, 512);
                if (_wcsicmp(normalized, normalizedName) == 0)
                {
                    const char* widthEnd = 0;
                    const char* heightEnd = 0;
                    const char* widthStart = FindAttribute(open + 8, tagEnd, "width", widthEnd);
                    const char* heightStart = FindAttribute(open + 8, tagEnd, "height", heightEnd);
                    if (!widthStart || !heightStart)
                        return false;
                    width = static_cast<unsigned int>(strtoul(widthStart, 0, 10));
                    height = static_cast<unsigned int>(strtoul(heightStart, 0, 10));
                    return width && height;
                }
            }
        }
        p = open + 1;
    }
    return false;
}
}

SheetTexture* OberEngine::LoadSheet(IDirect3DDevice9& device, HMODULE resources, const wchar_t* path)
{
    if (!resources || !path)
        return 0;
    unsigned int splitWidth = 0, splitHeight = 0;
    if (g_bDoubleDPI && FindSplitDims(resources, path, splitWidth, splitHeight))
    {
        wchar_t x2Path[MAX_PATH];
        if (!InsertBeforeExtension(path, L"X2", x2Path, MAX_PATH))
            return 0;
        SheetTexture* sheet = new SheetTexture();
        if (!sheet)
            return 0;
        memset(sheet, 0, sizeof(*sheet));
        sheet->split = true;
        sheet->width = splitWidth;
        sheet->height = splitHeight;
        sheet->partCount = 4;
        sheet->references = 1;
        for (unsigned int i = 0; i < 4; ++i)
        {
            wchar_t digit[2] = {static_cast<wchar_t>(L'1' + i), 0};
            wchar_t partPath[MAX_PATH];
            if (!InsertBeforeExtension(x2Path, digit, partPath, MAX_PATH))
                continue;
            IDirect3DTexture9* part = LoadRawSheet(device, resources, partPath);
            if (!part)
                continue;
            D3DSURFACE_DESC desc;
            if (SUCCEEDED(part->GetLevelDesc(0, &desc)))
            {
                sheet->parts[i] = part;
                sheet->partWidth[i] = desc.Width;
                sheet->partHeight[i] = desc.Height;
            }
            else
                part->Release();
        }
        bool any = false;
        for (unsigned int i = 0; i < 4; ++i)
            any = any || sheet->parts[i] != 0;
        if (!any)
        {
            delete sheet;
            return 0;
        }
        return sheet;
    }
    wchar_t x2Path[MAX_PATH];
    const wchar_t* loadPath = path;
    bool halveDimensions = false;
    if (g_bDoubleDPI && InsertBeforeExtension(path, L"X2", x2Path, MAX_PATH))
    {
        loadPath = x2Path;
        halveDimensions = true;
    }
    IDirect3DTexture9* texture = LoadRawSheet(device, resources, loadPath);
    if (!texture && loadPath != path)
    {
        texture = LoadRawSheet(device, resources, path);
        halveDimensions = false;
    }
    if (!texture)
        return 0;
    D3DSURFACE_DESC desc;
    if (FAILED(texture->GetLevelDesc(0, &desc)))
    {
        texture->Release();
        return 0;
    }
    SheetTexture* sheet = new SheetTexture();
    if (!sheet)
    {
        texture->Release();
        return 0;
    }
    memset(sheet, 0, sizeof(*sheet));
    sheet->split = false;
    sheet->partCount = 1;
    sheet->parts[0] = texture;
    sheet->partWidth[0] = desc.Width;
    sheet->partHeight[0] = desc.Height;
    sheet->width = halveDimensions ? desc.Width >> 1 : desc.Width;
    sheet->height = halveDimensions ? desc.Height >> 1 : desc.Height;
    if (!sheet->width)
        sheet->width = 1;
    if (!sheet->height)
        sheet->height = 1;
    sheet->references = 1;
    return sheet;
}

static HBITMAP DecodeBoardBitmap(IStream* image, IStream* mask)
{
    using namespace Gdiplus::DllExports;
    SheetBitmap color(image), alpha(mask);
    if (!color.width || !color.height || color.width > 4096 || color.height > 4096 ||
        (mask && (alpha.width != color.width || alpha.height != color.height)))
        return 0;
    Gdiplus::Rect area(0, 0, color.width, color.height);
    Gdiplus::BitmapData rgb, opacity;
    if (GdipBitmapLockBits(color.image, &area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &rgb) != Gdiplus::Ok)
        return 0;
    if (mask && GdipBitmapLockBits(alpha.image, &area, Gdiplus::ImageLockModeRead, PixelFormat8bppIndexed, &opacity) !=
                    Gdiplus::Ok)
    {
        GdipBitmapUnlockBits(color.image, &rgb);
        return 0;
    }
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = color.width;
    info.bmiHeader.biHeight = -static_cast<LONG>(color.height);
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = 0;
    HBITMAP bitmap = CreateDIBSection(0, &info, DIB_RGB_COLORS, &bits, 0, 0);
    if (bitmap)
    {
        BYTE* out = static_cast<BYTE*>(bits);
        for (int y = 0; y < area.Height; ++y)
        {
            const BYTE* pixel = static_cast<BYTE*>(rgb.Scan0) + y * rgb.Stride;
            const BYTE* coverage = mask ? static_cast<BYTE*>(opacity.Scan0) + y * opacity.Stride : 0;
            for (int x = 0; x < area.Width; ++x, pixel += 4)
            {
                BYTE a = coverage ? coverage[x] : pixel[3];
                for (int channel = 0; channel < 3; ++channel)
                    *out++ = (pixel[channel] * a + 127) / 255;
                *out++ = a;
            }
        }
    }
    if (mask)
        GdipBitmapUnlockBits(alpha.image, &opacity);
    GdipBitmapUnlockBits(color.image, &rgb);
    return bitmap;
}

HBITMAP OberEngine::LoadBoardBitmap(HMODULE module, const wchar_t* image, const wchar_t* mask)
{
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    if (!module || Gdiplus::GdiplusStartup(&token, &input, 0) != Gdiplus::Ok)
        return 0;
    IStream* color = OpenData(module, image);
    IStream* cabinet = mask ? OpenData(module, mask) : 0;
    IStream* alpha = cabinet ? UnpackAlpha(cabinet) : 0;
    HBITMAP result = color && (!mask || alpha) ? DecodeBoardBitmap(color, alpha) : 0;
    if (alpha)
        alpha->Release();
    if (cabinet)
        cabinet->Release();
    if (color)
        color->Release();
    Gdiplus::GdiplusShutdown(token);
    return result;
}
