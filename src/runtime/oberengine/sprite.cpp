#include "sheet.h"
#include "../../purbleplace/engine.h"
#include "../../purbleplace/xmlnode.h"
#include "../../purbleplace/nodebase.h"
#include <d3d9.h>
#include <math.h>
#include <string.h>

namespace
{
struct MaterialBasicVertex
{
    float x, y, z, rhw;
    D3DCOLOR color;
    float u, v;
};

struct QuadVertex
{
    float x, y;
    float u, v;
};

bool DrawQuadVertices(IDirect3DDevice9& device, IDirect3DTexture9& texture, const QuadVertex* vertices, bool rotated,
                      unsigned int color, int alpha, bool additive)
{
    const D3DCOLOR vertexColor = D3DCOLOR_ARGB(alpha, (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
    const float correction = rotated ? 0.0f : 0.5f;
    MaterialBasicVertex out[4];
    for (int i = 0; i < 4; ++i)
    {
        int x = static_cast<int>(vertices[i].x);
        int y = static_cast<int>(vertices[i].y);
        if (g_pUserInterface && g_pUserInterface->layoutWidth && g_pUserInterface->layoutHeight &&
            g_pUserInterface->renderWidth && g_pUserInterface->renderHeight)
            g_pUserInterface->LayoutToRender(x, y, x, y);
        out[i].x = x - correction;
        out[i].y = y - correction;
        out[i].z = 0.51f;
        out[i].rhw = 0.5f;
        out[i].color = vertexColor;
        out[i].u = vertices[i].u;
        out[i].v = vertices[i].v;
    }
    if (FAILED(device.SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)) ||
        FAILED(device.SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE)) ||
        FAILED(device.SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA)) ||
        FAILED(device.SetRenderState(D3DRS_DESTBLEND, additive ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP)) ||
        FAILED(device.SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP)) ||
        FAILED(device.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE)) ||
        FAILED(device.SetTexture(0, &texture)))
        return false;
    HRESULT result = device.DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, out, sizeof(MaterialBasicVertex));
    device.SetTexture(0, 0);
    return SUCCEEDED(result);
}

bool IsRotated(float rotation)
{
    return rotation != 0.0f;
}

void RotateVertices(QuadVertex* vertices, float pivotX, float pivotY, float rotation)
{
    const float cosine = cosf(rotation);
    const float sine = sinf(rotation);
    for (int i = 0; i < 4; ++i)
    {
        const float dx = vertices[i].x - pivotX;
        const float dy = vertices[i].y - pivotY;
        vertices[i].x = pivotX + dx * cosine - dy * sine;
        vertices[i].y = pivotY + dx * sine + dy * cosine;
    }
}

bool DrawTextureQuadInternal(IDirect3DDevice9& device, IDirect3DTexture9& sheet, int left, int top, int right,
                             int bottom, int alpha, unsigned int color, float rotation, bool upperLeft, float u0,
                             float v0, float u1, float v1, bool additive = false)
{
    if (!alpha)
        return true;
    QuadVertex vertices[4] = {{static_cast<float>(left), static_cast<float>(bottom), u0, v1},
                              {static_cast<float>(right), static_cast<float>(bottom), u1, v1},
                              {static_cast<float>(right), static_cast<float>(top), u1, v0},
                              {static_cast<float>(left), static_cast<float>(top), u0, v0}};
    const bool rotated = IsRotated(rotation);
    if (rotated)
    {
        const float pivotX = upperLeft ? static_cast<float>(left) : (left + right) * 0.5f;
        const float pivotY = upperLeft ? static_cast<float>(top) : (top + bottom) * 0.5f;
        RotateVertices(vertices, pivotX, pivotY, rotation);
    }
    return DrawQuadVertices(device, sheet, vertices, rotated, color, alpha, additive);
}

bool DrawSplitQuad(IDirect3DDevice9& device, const SheetTexture& sheet, int left, int top, int right, int bottom,
                   int alpha, unsigned int color, float rotation, bool upperLeft, float u0, float v0, float u1,
                   float v1, bool additive)
{
    if (!alpha)
        return true;
    const bool rotated = IsRotated(rotation);
    const float pivotX = upperLeft ? static_cast<float>(left) : (left + right) * 0.5f;
    const float pivotY = upperLeft ? static_cast<float>(top) : (top + bottom) * 0.5f;
    const float du = u1 - u0;
    const float dv = v1 - v0;
    if (du <= 0.0f || dv <= 0.0f || !sheet.width || !sheet.height)
        return false;
    const float fullWidth = static_cast<float>(sheet.width) * 2.0f;
    const float fullHeight = static_cast<float>(sheet.height) * 2.0f;
    bool success = true;
    for (unsigned int row = 0; row < 2; ++row)
    {
        for (unsigned int column = 0; column < 2; ++column)
        {
            const float cutU0 = column * 0.5f;
            const float cutU1 = (column + 1) * 0.5f;
            const float cutV0 = row * 0.5f;
            const float cutV1 = (row + 1) * 0.5f;
            const float qu0 = u0 > cutU0 ? u0 : cutU0;
            const float qu1 = u1 < cutU1 ? u1 : cutU1;
            const float qv0 = v0 > cutV0 ? v0 : cutV0;
            const float qv1 = v1 < cutV1 ? v1 : cutV1;
            if (qu1 <= qu0 || qv1 <= qv0)
                continue;
            const unsigned int index = row * 2 + column;
            IDirect3DTexture9* part = sheet.parts[index];
            if (!part || !sheet.partWidth[index] || !sheet.partHeight[index])
                continue;
            const float lu0 = (qu0 * fullWidth - column * sheet.width) / static_cast<float>(sheet.partWidth[index]);
            const float lu1 = (qu1 * fullWidth - column * sheet.width) / static_cast<float>(sheet.partWidth[index]);
            const float lv0 = (qv0 * fullHeight - row * sheet.height) / static_cast<float>(sheet.partHeight[index]);
            const float lv1 = (qv1 * fullHeight - row * sheet.height) / static_cast<float>(sheet.partHeight[index]);
            const float fx0 = (qu0 - u0) / du;
            const float fx1 = (qu1 - u0) / du;
            const float fy0 = (qv0 - v0) / dv;
            const float fy1 = (qv1 - v0) / dv;
            const float sx0 = left + (right - left) * fx0;
            const float sx1 = left + (right - left) * fx1;
            const float sy0 = top + (bottom - top) * fy0;
            const float sy1 = top + (bottom - top) * fy1;
            QuadVertex vertices[4] = {
                {sx0, sy1, lu0, lv1}, {sx1, sy1, lu1, lv1}, {sx1, sy0, lu1, lv0}, {sx0, sy0, lu0, lv0}};
            if (rotated)
                RotateVertices(vertices, pivotX, pivotY, rotation);
            if (!DrawQuadVertices(device, *part, vertices, rotated, color, alpha, additive))
                success = false;
        }
    }
    return success;
}
}

bool OberEngine::DrawSprite(IDirect3DDevice9& device, const SheetTexture& sheet, const NodeSprite& sprite)
{
    if (!sprite.visible || !sprite.alpha)
        return true;
    if (sprite.animationIndex < 0 || static_cast<unsigned int>(sprite.animationIndex) >= sprite.animationCount)
        return false;
    const NodeSprite::Animation& clip = sprite.animations[sprite.animationIndex];
    if (!clip.framesPerRow || !sheet.width || !sheet.height || !sprite.sourceWidth || !sprite.sourceHeight)
        return false;
    const UINT frameCount = clip.frameCount ? clip.frameCount : 1;
    const UINT frame = sprite.currentFrame < frameCount ? sprite.currentFrame : frameCount - 1;
    const UINT border = clip.filtered ? 1 : 0;
    const UINT column = frame % clip.framesPerRow;
    const UINT row = frame / clip.framesPerRow;
    const UINT strideX = sprite.sourceWidth + 2 * border;
    const UINT strideY = sprite.sourceHeight + 2 * border;
    if (clip.sheetX >= sheet.width || clip.sheetY >= sheet.height)
        return false;
    const UINT sx = clip.sheetX + border + column * strideX;
    const UINT sy = clip.sheetY + border + row * strideY;
    const float u0 = static_cast<float>(sx) / sheet.width;
    const float v0 = static_cast<float>(sy) / sheet.height;
    const float u1 = static_cast<float>(sx + sprite.sourceWidth) / sheet.width;
    const float v1 = static_cast<float>(sy + sprite.sourceHeight) / sheet.height;
    if (sheet.split)
    {
        return DrawSplitQuad(device, sheet, sprite.left, sprite.top, sprite.right, sprite.bottom, sprite.alpha,
                             sprite.color, sprite.layoutRotation, sprite.upperLeft, u0, v0, u1, v1,
                             sprite.materialClass == 2);
    }
    if (!sheet.parts[0])
        return false;
    return DrawTextureQuadInternal(device, *sheet.parts[0], sprite.left, sprite.top, sprite.right, sprite.bottom,
                                   sprite.alpha, sprite.color, sprite.layoutRotation, sprite.upperLeft, u0, v0, u1, v1,
                                   sprite.materialClass == 2);
}

bool OberEngine::DrawTextureQuad(IDirect3DDevice9& device, IDirect3DTexture9& texture, int left, int top, int right,
                                 int bottom, int alpha, unsigned int color, float rotation, bool upperLeft)
{
    return DrawTextureQuadInternal(device, texture, left, top, right, bottom, alpha, color, rotation, upperLeft, 0.0f,
                                   0.0f, 1.0f, 1.0f);
}

bool OberEngine::DrawTextureRect(IDirect3DDevice9& device, IDirect3DTexture9& texture, int left, int top, int right,
                                 int bottom, int alpha, unsigned int color, float rotation, bool upperLeft, float u0,
                                 float v0, float u1, float v1, bool additive)
{
    return DrawTextureQuadInternal(device, texture, left, top, right, bottom, alpha, color, rotation, upperLeft, u0, v0,
                                   u1, v1, additive);
}

bool OberEngine::DrawSheetRect(IDirect3DDevice9& device, const SheetTexture& sheet, int left, int top, int right,
                               int bottom, int alpha, unsigned int color, float rotation, bool upperLeft, float u0,
                               float v0, float u1, float v1, bool additive)
{
    if (sheet.split)
        return DrawSplitQuad(device, sheet, left, top, right, bottom, alpha, color, rotation, upperLeft, u0, v0, u1, v1,
                             additive);
    if (!sheet.parts[0])
        return false;
    return DrawTextureQuadInternal(device, *sheet.parts[0], left, top, right, bottom, alpha, color, rotation, upperLeft,
                                   u0, v0, u1, v1, additive);
}

NodeSprite::Animation::Texture::~Texture()
{
    if (sheet)
        sheet->Release();
}

void NodeSprite::Render(unsigned int layer)
{
    if (!visible || g_pRenderManager->suppressSprites)
        return;
    if (renderLayer == layer && alpha && animationIndex >= 0 &&
        static_cast<unsigned int>(animationIndex) < animationCount)
    {
        Animation::Texture* texture = animations[animationIndex].texture;
        if (texture && g_pRenderManager->device)
        {
            IDirect3DDevice9& device = *g_pRenderManager->device;
            if (!texture->sheet && g_pXmlManager)
                texture->sheet = g_pXmlManager->LoadSheet(device, texture->path);
            if (!texture->sheet || !OberEngine::DrawSprite(device, *texture->sheet, *this))
                g_pRenderManager->redraw = true;
        }
    }
    NodeBase::Render(layer);
}
