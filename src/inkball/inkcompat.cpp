#include "inkcompat.h"
#include "inkball.h"

#include <string.h>

namespace
{
const long kComErrorPointer = E_POINTER;
const long kComErrorNoInterface = E_NOINTERFACE;
const long kComErrorFailure = E_FAIL;

const int kMaxInkStrokes = 64;
const int kMaxInkPoints = 8192;
const int kInkUnitsPerPixel = 10;
const int kInkStrokeRadius = 50;
const int kMaxRetainedStrokes = 20;

struct InkPoint
{
    int x;
    int y;
};

struct InkStrokeData
{
    int firstPoint;
    int pointCount;
};

InkPoint g_inkPoints[kMaxInkPoints];
InkStrokeData g_inkStrokes[kMaxInkStrokes];
int g_inkStrokeCount = 0;
int g_inkPointCount = 0;

void ClearInkData()
{
    g_inkStrokeCount = 0;
    g_inkPointCount = 0;
}

void RemoveInkStroke(int index)
{
    if (index < 0 || index >= g_inkStrokeCount)
        return;
    int first = g_inkStrokes[index].firstPoint;
    int count = g_inkStrokes[index].pointCount;
    if (first + count < g_inkPointCount)
        memmove(&g_inkPoints[first], &g_inkPoints[first + count], (g_inkPointCount - first - count) * sizeof(InkPoint));
    g_inkPointCount -= count;
    for (int i = index; i < g_inkStrokeCount - 1; ++i)
    {
        g_inkStrokes[i] = g_inkStrokes[i + 1];
        g_inkStrokes[i].firstPoint -= count;
    }
    --g_inkStrokeCount;
}

void StartInkStroke(int x, int y)
{
    if (g_inkStrokeCount >= kMaxInkStrokes)
        RemoveInkStroke(0);
    if (g_inkPointCount >= kMaxInkPoints)
        return;
    InkStrokeData& stroke = g_inkStrokes[g_inkStrokeCount++];
    stroke.firstPoint = g_inkPointCount;
    stroke.pointCount = 1;
    g_inkPoints[g_inkPointCount].x = x * kInkUnitsPerPixel;
    g_inkPoints[g_inkPointCount].y = y * kInkUnitsPerPixel;
    ++g_inkPointCount;
}

void AppendInkPoint(int x, int y)
{
    if (!g_inkStrokeCount || g_inkPointCount >= kMaxInkPoints)
        return;
    InkPoint point;
    point.x = x * kInkUnitsPerPixel;
    point.y = y * kInkUnitsPerPixel;
    InkPoint& previous = g_inkPoints[g_inkPointCount - 1];
    if (previous.x == point.x && previous.y == point.y)
        return;
    g_inkPoints[g_inkPointCount++] = point;
    ++g_inkStrokes[g_inkStrokeCount - 1].pointCount;
}

double PointDistanceSquared(int px, int py, int ax, int ay, int bx, int by)
{
    double dx = static_cast<double>(bx - ax);
    double dy = static_cast<double>(by - ay);
    double lengthSquared = dx * dx + dy * dy;
    double t = 0.0;
    if (lengthSquared > 0.0)
        t = (static_cast<double>(px - ax) * dx + static_cast<double>(py - ay) * dy) / lengthSquared;
    if (t < 0.0)
        t = 0.0;
    else if (t > 1.0)
        t = 1.0;
    double closestX = static_cast<double>(ax) + t * dx;
    double closestY = static_cast<double>(ay) + t * dy;
    double offsetX = static_cast<double>(px) - closestX;
    double offsetY = static_cast<double>(py) - closestY;
    return offsetX * offsetX + offsetY * offsetY;
}

int FindHitStroke(int px, int py, int radius)
{
    double threshold = static_cast<double>(radius + kInkStrokeRadius);
    threshold *= threshold;
    for (int i = g_inkStrokeCount - 1; i >= 0; --i)
    {
        const InkStrokeData& stroke = g_inkStrokes[i];
        if (stroke.pointCount <= 0)
            continue;
        if (stroke.pointCount == 1)
        {
            const InkPoint& point = g_inkPoints[stroke.firstPoint];
            double dx = static_cast<double>(px - point.x);
            double dy = static_cast<double>(py - point.y);
            if (dx * dx + dy * dy <= threshold)
                return i;
            continue;
        }
        for (int j = 1; j < stroke.pointCount; ++j)
        {
            const InkPoint& a = g_inkPoints[stroke.firstPoint + j - 1];
            const InkPoint& b = g_inkPoints[stroke.firstPoint + j];
            if (PointDistanceSquared(px, py, a.x, a.y, b.x, b.y) <= threshold)
                return i;
        }
    }
    return -1;
}

bool ComputeInkBounds(tagRECT* rect)
{
    if (!rect || !g_inkStrokeCount)
        return false;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = -0x7FFFFFFF;
    int maxY = -0x7FFFFFFF;
    for (int i = 0; i < g_inkPointCount; ++i)
    {
        const InkPoint& point = g_inkPoints[i];
        if (point.x < minX)
            minX = point.x;
        if (point.x > maxX)
            maxX = point.x;
        if (point.y < minY)
            minY = point.y;
        if (point.y > maxY)
            maxY = point.y;
    }
    rect->left = minX;
    rect->top = minY;
    rect->right = maxX;
    rect->bottom = maxY;
    return true;
}

void RenderInkContent(HDC hdc)
{
    if (!hdc || !g_inkStrokeCount)
        return;
    HPEN pen = CreatePen(PS_SOLID, 4, RGB(0, 0, 0));
    HGDIOBJ previous = SelectObject(hdc, pen);
    for (int i = 0; i < g_inkStrokeCount; ++i)
    {
        const InkStrokeData& stroke = g_inkStrokes[i];
        if (stroke.pointCount <= 0)
            continue;
        const InkPoint& first = g_inkPoints[stroke.firstPoint];
        MoveToEx(hdc, first.x / kInkUnitsPerPixel, first.y / kInkUnitsPerPixel, 0);
        for (int j = 1; j < stroke.pointCount; ++j)
        {
            const InkPoint& point = g_inkPoints[stroke.firstPoint + j];
            LineTo(hdc, point.x / kInkUnitsPerPixel, point.y / kInkUnitsPerPixel);
        }
    }
    SelectObject(hdc, previous);
    DeleteObject(pen);
}

bool GuidEquals(const GUID& left, const GUID& right)
{
    return memcmp(&left, &right, sizeof(GUID)) == 0;
}

bool g_softwareInkCapturing = false;

class SoftwareInkStroke : public IInkStroke
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall GetBounds(int, tagRECT* bounds)
    {
        if (!bounds)
            return kComErrorPointer;
        if (!ComputeInkBounds(bounds))
        {
            bounds->left = 0;
            bounds->top = 0;
            bounds->right = 0;
            bounds->bottom = 0;
            return kComErrorFailure;
        }
        return 0;
    }
};

class SoftwareInkHitTestResult : public IInkHitTestResult
{
  public:
    SoftwareInkHitTestResult() : m_strokeIndex(0) {}
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall GetStrokeIndex(unsigned long, unsigned long, unsigned long* index)
    {
        if (!index)
            return kComErrorPointer;
        *index = m_strokeIndex;
        return 0;
    }

  public:
    unsigned long m_strokeIndex;
};

SoftwareInkStroke g_softwareStroke;
SoftwareInkHitTestResult g_softwareHitTestResult;

class SoftwareRenderInk : public IRenderInk
{
  public:
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall RenderInk(HDC hdc, void*, void*, int)
    {
        RenderInkContent(hdc);
        return 0;
    }
};

class SoftwareRenderingContext : public IRenderingContext
{
  public:
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall GetTransform(tagXFORM* transform)
    {
        if (!transform)
            return kComErrorPointer;
        transform->eM11 = 0.1f;
        transform->eM12 = 0.0f;
        transform->eM21 = 0.0f;
        transform->eM22 = 0.1f;
        transform->eDx = 0.0f;
        transform->eDy = 0.0f;
        return 0;
    }
    virtual long __stdcall SetWindowRects(tagRECT*, tagRECT*)
    {
        return 0;
    }
    virtual long __stdcall RenderStroke(unsigned long, HDC hdc)
    {
        RenderInkContent(hdc);
        return 0;
    }
};

class SoftwareInkCollect : public IInkCollect
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_IInkCollect) || GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall BeginStroke(unsigned long, unsigned long, IInkStroke** stroke)
    {
        if (stroke)
            *stroke = &g_softwareStroke;
        return 0;
    }
    virtual long __stdcall AddPackets(unsigned long, unsigned long, unsigned char*)
    {
        return 0;
    }
    virtual long __stdcall EndStroke(unsigned long, unsigned long, IInkStroke** stroke)
    {
        if (stroke)
            *stroke = &g_softwareStroke;
        return 0;
    }
};

class SoftwareInkObject : public IInkObject
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_IRenderInk))
        {
            *object = &m_renderInk;
            return 0;
        }
        if (GuidEquals(riid, _IID_IInkCollect))
        {
            *object = &m_collect;
            return 0;
        }
        if (GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall GetStrokeCount(int* count)
    {
        if (!count)
            return kComErrorPointer;
        *count = g_inkStrokeCount;
        return 0;
    }
    virtual long __stdcall SetCursor(unsigned long, IInkCursor*)
    {
        return 0;
    }
    virtual long __stdcall GetCursor(unsigned long, IInkCursor** cursor)
    {
        if (cursor)
            *cursor = 0;
        return kComErrorFailure;
    }
    virtual long __stdcall SetInkSpace(tagRECT*)
    {
        return 0;
    }
    virtual long __stdcall SetTabletContext(unsigned int, int*)
    {
        return 0;
    }
    virtual long __stdcall DeleteStrokes(int first, int count)
    {
        for (int i = 0; i < count && first < g_inkStrokeCount; ++i)
            RemoveInkStroke(first);
        return 0;
    }
    virtual long __stdcall HitTestCircle(tagPOINT* point, float radius, IInkHitTestResult** result)
    {
        if (!point || !result)
            return kComErrorPointer;
        int index = FindHitStroke(point->x, point->y, static_cast<int>(radius));
        if (index < 0)
        {
            *result = 0;
            return kComErrorFailure;
        }
        g_softwareHitTestResult.m_strokeIndex = static_cast<unsigned long>(index);
        *result = &g_softwareHitTestResult;
        return 0;
    }
    virtual long __stdcall MapTabletRect(unsigned int, tagRECT* tabletRect, tagRECT* inkRect)
    {
        if (tabletRect && inkRect)
            *inkRect = *tabletRect;
        return 0;
    }
    virtual long __stdcall CreateRenderingContext(tagXFORM*, unsigned long, IRenderingContext** context)
    {
        if (!context)
            return kComErrorPointer;
        *context = &m_renderingContext;
        return 0;
    }

  private:
    SoftwareRenderInk m_renderInk;
    SoftwareInkCollect m_collect;
    SoftwareRenderingContext m_renderingContext;
};

class SoftwareTabletManager : public ITabletManager
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_ITabletManager) || GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall GetTabletCount(unsigned int* count)
    {
        if (count)
            *count = 0;
        return 0;
    }
    virtual long __stdcall GetTablet(unsigned int, ITablet** tablet)
    {
        if (tablet)
            *tablet = 0;
        return kComErrorFailure;
    }
};

class SoftwareInkManagerImpl : public IInkManager
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return kComErrorPointer;
        if (GuidEquals(riid, _IID_ITabletManager))
        {
            *object = &m_tabletManager;
            return 0;
        }
        if (GuidEquals(riid, _IID_IInkManager) || GuidEquals(riid, _IID_IUnknown))
        {
            *object = this;
            return 0;
        }
        *object = 0;
        return kComErrorNoInterface;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return 1;
    }
    virtual unsigned long __stdcall Release()
    {
        return 1;
    }
    virtual long __stdcall Initialize()
    {
        ClearInkData();
        return 0;
    }
    virtual long __stdcall GetInkObject(IInkObject** object)
    {
        if (!object)
            return kComErrorPointer;
        *object = &m_inkObject;
        return 0;
    }

  private:
    SoftwareInkObject m_inkObject;
    SoftwareTabletManager m_tabletManager;
};

SoftwareInkManagerImpl g_softwareInkManagerImpl;

}

IInkManager* SoftwareInkManager()
{
    return &g_softwareInkManagerImpl;
}

bool SoftwareInkIsCapturing()
{
    return g_softwareInkCapturing;
}

void SoftwareInkCancelCapture()
{
    g_softwareInkCapturing = false;
}

void SoftwareInkReset()
{
    ClearInkData();
    g_softwareInkCapturing = false;
}

void SoftwareInkBeginStroke(int x, int y, HWND hwnd)
{
    if (!g_pCGameBoard || !g_pCGameBoard->m_ink)
        return;
    int strokeCount = 0;
    if (g_pIInkObject && g_pIInkObject->GetStrokeCount(&strokeCount) >= 0 && strokeCount >= kMaxRetainedStrokes)
        g_pIInkObject->DeleteStrokes(0, strokeCount - (kMaxRetainedStrokes - 1));
    StartInkStroke(x, y);
    g_softwareInkCapturing = true;
    SetCapture(hwnd);
    SetCursorStroke(1, &g_softwareStroke);
    g_pCGameBoard->m_ink->SetInkModifiedFlag();
    g_pCGameBoard->m_ink->SetInkRedrawFlag();
}

void SoftwareInkMoveStroke(int x, int y)
{
    if (!g_softwareInkCapturing || !g_pCGameBoard || !g_pCGameBoard->m_ink)
        return;
    AppendInkPoint(x, y);
    g_pCGameBoard->m_ink->SetInkModifiedFlag();
    g_pCGameBoard->m_ink->SetInkRedrawFlag();
}

void SoftwareInkEndStroke(int x, int y)
{
    if (!g_softwareInkCapturing || !g_pCGameBoard || !g_pCGameBoard->m_ink)
        return;
    AppendInkPoint(x, y);
    g_softwareInkCapturing = false;
    if (GetCapture() == g_pCGameBoard->m_hWnd)
        ReleaseCapture();
    g_pCGameBoard->m_ink->SetInkModifiedFlag();
    g_pCGameBoard->m_ink->SetInkRedrawFlag();
}
