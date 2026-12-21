#pragma once
#include <windows.h>

struct IDirect3DDevice9;
struct IDirect3DTexture9;
class NodeSprite;

struct SheetTexture
{
    IDirect3DTexture9* parts[4];
    unsigned int partWidth[4];
    unsigned int partHeight[4];
    unsigned int partCount;
    unsigned int width;
    unsigned int height;
    bool split;
    unsigned long references;

    void AddRef()
    {
        ++references;
    }
    void Release();
};

namespace OberEngine
{

SheetTexture* LoadSheet(IDirect3DDevice9& device, HMODULE resources, const wchar_t* path);

bool DrawSprite(IDirect3DDevice9& device, const SheetTexture& sheet, const NodeSprite& sprite);

bool DrawTextureQuad(IDirect3DDevice9& device, IDirect3DTexture9& texture, int left, int top, int right, int bottom,
                     int alpha, unsigned int color, float rotation, bool upperLeft);

bool DrawTextureRect(IDirect3DDevice9& device, IDirect3DTexture9& texture, int left, int top, int right, int bottom,
                     int alpha, unsigned int color, float rotation, bool upperLeft, float u0, float v0, float u1,
                     float v1, bool additive = false);

bool DrawSheetRect(IDirect3DDevice9& device, const SheetTexture& sheet, int left, int top, int right, int bottom,
                   int alpha, unsigned int color, float rotation, bool upperLeft, float u0, float v0, float u1,
                   float v1, bool additive = false);
}

namespace OberEngine
{
HBITMAP LoadBoardBitmap(HMODULE module, const wchar_t* image, const wchar_t* mask);
}
