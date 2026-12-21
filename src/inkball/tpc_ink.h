#pragma once

#include <windows.h>

struct IInkStroke
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall GetBounds(int flags, tagRECT* bounds) = 0;
};

struct IInkCursor;

struct IRenderingContext;

struct IInkHitTestResult
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall GetStrokeIndex(unsigned long firstKey, unsigned long secondKey, unsigned long* index) = 0;
};

struct IInkObject
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall GetStrokeCount(int* count) = 0;
    virtual long __stdcall UnusedVtableSlot5()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot6()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot7()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot8()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot9()
    {
        return 0;
    }
    virtual long __stdcall SetCursor(unsigned long id, IInkCursor* cursor) = 0;
    virtual long __stdcall GetCursor(unsigned long id, IInkCursor** cursor) = 0;
    virtual long __stdcall UnusedVtableSlot12()
    {
        return 0;
    }
    virtual long __stdcall SetInkSpace(tagRECT* rect) = 0;
    virtual long __stdcall UnusedVtableSlot14()
    {
        return 0;
    }
    virtual long __stdcall SetTabletContext(unsigned int id, int* contextData) = 0;
    virtual long __stdcall UnusedVtableSlot16()
    {
        return 0;
    }
    virtual long __stdcall DeleteStrokes(int first, int count) = 0;
    virtual long __stdcall UnusedVtableSlot18()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot19()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot20()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot21()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot22()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot23()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot24()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot25()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot26()
    {
        return 0;
    }
    virtual long __stdcall HitTestCircle(tagPOINT* point, float radius, IInkHitTestResult** result) = 0;
    virtual long __stdcall UnusedVtableSlot28()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot29()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot30()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot31()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot32()
    {
        return 0;
    }
    virtual long __stdcall MapTabletRect(unsigned int id, tagRECT* tabletRect, tagRECT* inkRect) = 0;
    virtual long __stdcall CreateRenderingContext(tagXFORM* transform, unsigned long flags,
                                                  IRenderingContext** context) = 0;
};

struct IInkCursor
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall SetAttribute(const GUID* attribute, int size, void* value) = 0;
};

struct ITabletArea
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot4()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot5()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot6()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot7()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot8()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot9()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot10()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot11()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot12()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot13()
    {
        return 0;
    }
    virtual long __stdcall GetTabletRect(tagRECT* rect) = 0;
};

struct IRenderingContext
{
    virtual long __stdcall UnusedVtableSlot0()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot1()
    {
        return 0;
    }
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot4()
    {
        return 0;
    }
    virtual long __stdcall GetTransform(tagXFORM* xform) = 0;
    virtual long __stdcall SetWindowRects(tagRECT* inkRect, tagRECT* clientRect) = 0;
    virtual long __stdcall UnusedVtableSlot7()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot8()
    {
        return 0;
    }
    virtual long __stdcall RenderStroke(unsigned long id, HDC hdc) = 0;
};

struct IRenderInk
{
    virtual long __stdcall UnusedVtableSlot0()
    {
        return 0;
    }
    virtual long __stdcall UnusedVtableSlot1()
    {
        return 0;
    }
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall RenderInk(HDC hdc, void* inkRect, void* clipRect, int flags) = 0;
};

struct TabletPacketProperties
{
    unsigned long statusWordIndex;
    unsigned long paddingAfterStatusWordIndex;
    unsigned long count;
    const GUID* properties;
};

struct ITablet
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetPacketProperties(TabletPacketProperties** properties) = 0;
    virtual long __stdcall CreateContext(HWND hWnd, unsigned long firstValue, unsigned long secondValue,
                                         unsigned long thirdValue, unsigned long fourthValue, ITabletArea** area,
                                         unsigned int* contextId, int** contextData, IUnknown* sink) = 0;
};

struct ITabletManager
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall UnusedVtableSlot3()
    {
        return 0;
    }
    virtual long __stdcall GetTabletCount(unsigned int* count) = 0;
    virtual long __stdcall GetTablet(unsigned int index, ITablet** tablet) = 0;
};

struct IInkCollect
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall BeginStroke(unsigned long context, unsigned long cursorId, IInkStroke** stroke) = 0;
    virtual long __stdcall AddPackets(unsigned long cursorId, unsigned long count, unsigned char* data) = 0;
    virtual long __stdcall EndStroke(unsigned long cursorId, unsigned long flags, IInkStroke** stroke) = 0;
};

struct IInkManager
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Initialize() = 0;
    virtual long __stdcall UnusedVtableSlot4()
    {
        return 0;
    }
    virtual long __stdcall GetInkObject(IInkObject** object) = 0;
};
