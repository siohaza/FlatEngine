#include "inkball.h"
#include "inkcompat.h"
#include "../runtime/oberlib/vista_api.h"
#include <mmsystem.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>

#include <time.h>
#include <wchar.h>

unsigned char g_lastLoadedLevel[0x1000];
int g_lastLoadedLevelSize;
int DrainPoints[16];
int BreakPoints[16];
CGameBoard* g_pCGameBoard;
CGameManager* g_pCGameManager;
CBoardManager g_CBoardManager;
CBitmapRects g_CBitmapRects;
CSurface* g_pScoreManagerSurface;
CSurface* g_pTileManagerSurface;
CSurface* g_pBallManagerSurface;
CSurface* g_pTimeManagerSurface;
CSurface* g_pGamePiecesSurface;
CDisplay* g_pDisplay;
IInkStroke* g_pIStroke;
HWND g_hWnd;
unsigned int g_tcid;
unsigned int g_cid;
extern "C"
{
    const GUID* g_cursorPenStyleWidth = 0;
    const GUID* g_cursorDrawingFlags = 0;
    const GUID* g_cursorPenStyle = 0;
}
tagRECT g_rcTabletInInk;
CMFCArray<CTabletContextInfo, CTabletContextInfo&> g_arrTCI;
int g_inkWidth;
int g_inkHeight;
ITabletManager* g_pTabletManager;
IInkManager* g_pIInkManager;
IInkCollect* g_pIInkCollect;
IInkObject* g_pIInkObject;
IRenderingContext* g_pIRenderingContext;
IRenderInk* g_pIRenderInk;
tagRECT g_rcInkSpace;
tagRECT g_rcClient;

extern "C" const GUID _IID_ITabletEventSink = {
    0x788459c8, 0x4666, 0x26c8, {0xbf, 0x57, 0x04, 0xad, 0x3a, 0x0a, 0x5e, 0xb5}};
extern "C" const GUID _IID_IUnknown = {0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
CRegistryManager g_CRegistryManager;
extern "C"
{
    WPP_TRACE_CONTROL_BLOCK* WPP_GLOBAL_Control = reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control);
    WPP_TRACE_CONTROL_BLOCK WPP_MAIN_CB[2] = {};
    const GUID* WPP_REGISTRATION_GUIDS[2] = {0, 0};
    GUID g_wppGuidLog = {0xdcef3870, 0xd926, 0xe18e, {0xeb, 0x33, 0x7d, 0x8c, 0x78, 0x99, 0x5a, 0xd7}};
    GUID g_wppGuidAlloc = {0x9dc5d457, 0x3ca6, 0x6e19, {0x7b, 0x71, 0xfd, 0x3c, 0x12, 0xc6, 0x0e, 0x37}};
    GUID g_wppGuidCtor = {0x0ac3a02e, 0x4767, 0x5715, {0x37, 0x45, 0xcf, 0xd9, 0x7a, 0xad, 0x50, 0x2b}};
    GUID g_wppGuidBoard = {0xeefcc9b0, 0x494b, 0xb1f0, {0x9c, 0xcf, 0x2b, 0x2b, 0x9f, 0x83, 0x60, 0x1c}};
    GUID g_wppGuidGame = {0xaed5d5a0, 0xccd5, 0xc1a8, {0x04, 0xf0, 0xd3, 0x15, 0x27, 0xb0, 0xe8, 0xa7}};
    GUID g_wppGuidMain = {0x73a6665c, 0x5864, 0xe3ec, {0x3d, 0x22, 0x16, 0x3a, 0x8d, 0xd1, 0x84, 0x2f}};
    GUID g_wppGuidConvert = {0x4abdf98e, 0x0313, 0xa59d, {0x4f, 0x71, 0x8d, 0x41, 0xd4, 0x38, 0x5c, 0x57}};
    GUID WPP_ThisDir_CTLGUID_ControlGuid = {
        0xe886cb56, 0xd8da, 0x4d1a, {0xb9, 0x99, 0x13, 0x90, 0x19, 0x29, 0x5e, 0xb7}};
    GUID WPP_ThisDir_CTLGUID_MobTabPerfTraceProvider = {
        0x8a8b5246, 0x6eb6, 0x4339, {0x8b, 0x59, 0xb0, 0x08, 0x5b, 0x9f, 0x48, 0x90}};
}
extern "C" const GUID _GUID_8cec58e7_07a1_11d9_b15e_000d56bfe6ee = {
    0x8cec58e7, 0x07a1, 0x11d9, {0xb1, 0x5e, 0x00, 0x0d, 0x56, 0xbf, 0xe6, 0xee}};
extern "C" const GUID _GUID_8cec5884_07a1_11d9_b15e_000d56bfe6ee = {
    0x8cec5884, 0x07a1, 0x11d9, {0xb1, 0x5e, 0x00, 0x0d, 0x56, 0xbf, 0xe6, 0xee}};
extern "C" const GUID _IID_IDirectDraw7 = {
    0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};
extern "C" const GUID _CLSID_TpcPlatformManager = {
    0x242025bb, 0x8546, 0x48b6, {0xb9, 0xb0, 0xf4, 0x40, 0x6c, 0x54, 0xac, 0xfc}};
extern "C" const GUID _IID_IInkManager = {0xa5558507, 0x9b96, 0x46ba, {0x94, 0xed, 0x98, 0x2e, 0x68, 0x4a, 0x9a, 0x6b}};
extern "C" const GUID _IID_IRenderInk = {0x538a9c7b, 0x858a, 0x4ff1, {0x97, 0x69, 0x62, 0xb6, 0xd7, 0x49, 0x93, 0xd9}};
extern "C" const GUID _IID_IInkCollect = {0xe0aba4c5, 0x1726, 0x4240, {0x8e, 0x00, 0x5e, 0xe3, 0x17, 0x88, 0xa1, 0x1b}};
extern "C" const GUID _IID_ITabletManager = {
    0x764de8aa, 0x1867, 0x47c1, {0x8f, 0x6a, 0x12, 0x24, 0x45, 0xab, 0xd8, 0x9a}};
static const GUID g_barrelDownGuid = {0xf0720328, 0x663b, 0x418f, {0x85, 0xa6, 0x95, 0x31, 0xae, 0x3e, 0xcd, 0xfa}};
extern "C"
{
    const GUID* _GUID_BARRELDOWN = &g_barrelDownGuid;
}
extern "C" const tagXFORM g_identityTransform = {1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f};
struct _EVENT_DESCRIPTOR
{
    unsigned short Id;
    unsigned char Version;
    unsigned char Channel;
    unsigned char Level;
    unsigned char Opcode;
    unsigned short Task;
    unsigned long long Keyword;
};
extern "C" const _EVENT_DESCRIPTOR SQM_INCREMENT_DWORD = {6, 0, 0, 4, 2, 0, 0x0008000000000000ULL};
int g_fBoardNeedsRedraw;
bool g_softwareInkMode;
extern "C"
{
    GUID g_winSqmGuidDefault = {0x95be1fc8, 0xed36, 0x49c8, {0xb7, 0x4f, 0x93, 0xb1, 0x70, 0xe1, 0xb8, 0x49}};
}
GUID CLSID_ClassicW = {0x3336b8bf, 0x45af, 0x429f, {0x85, 0xcb, 0x8c, 0x43, 0x5f, 0xbf, 0x21, 0xe4}};
GUID CLSID_EnablingKey = {0xb4a2d222, 0x082b, 0x41f0, {0xa7, 0x84, 0x33, 0xd3, 0x3b, 0x89, 0x68, 0xa9}};
extern "C"
{
    GUID g_wppGuidInk = {0xffd1bd2a, 0xc150, 0xbca0, {0xcf, 0xa7, 0x8e, 0x5c, 0x67, 0x54, 0xb8, 0x0a}};
}

int g_menuDifficulty;
int iLastChecked;
wchar_t g_szAppName[] = L"InkBall";
HINSTANCE g_hInst;
unsigned char BoardData[0x1000];
int iBoardSizeBytes;
int g_fMouseInside;
int g_fLastPauseFromMenu;

int g_revealIndex;
int g_revealPass;
tagRECT g_revealRect2;
CBoardTile* g_revealTile2;
tagRECT g_revealRect1;
CBoardTile* g_revealTile1;
tagRECT g_uiPresentRect;
unsigned int g_pauseRevealTime;
unsigned int dwLeftDrawDif;
unsigned int dwTopDrawLoc;
unsigned int dwTimeDigitWidth;
int g_aTimeDigits[3];
unsigned char Src[0x1000];
unsigned int g_dwLastTime;
double dSizeFactor = 1.0;
const char* g_badAllocMessage = "bad allocation";

// FUNCTION: INKBALL 0x01003bf5
extern "C" unsigned long __stdcall WPP_SF_(unsigned __int64 loggerHandle, unsigned short messageNumber,
                                           GUID* messageGuid)
{
    return TraceMessage(loggerHandle, 0x2B, messageGuid, messageNumber, 0);
}

// FUNCTION: INKBALL 0x01003c1b
void CGameObject::UpdateObject(unsigned int) {}

// FUNCTION: INKBALL 0x01003c23
unsigned int CBall::AddRef()
{
    Helpers::CLogBlock block("CBall::AddRef", 0);
    return ++m_refCount;
}

// FUNCTION: INKBALL 0x01003c58
void CBall::Deflect(double x, double y)
{
    Helpers::CLogBlock block("CBall::Deflect", 0);
    double dot = x * m_velocityX + y * m_velocityY;
    m_velocityX = m_velocityX - x * ((2.0 * dot) / (x * x + y * y));
    m_velocityY = m_velocityY - (2.0 * dot) / (x * x + y * y) * y;
}

// FUNCTION: INKBALL 0x01003cbb
int CBall::MovingTowards(CBall* other)
{
    Helpers::CLogBlock block("CBall::MovingTowards", 0);
    return (other->m_y - m_y) * m_velocityY + (other->m_x - m_x) * m_velocityX > 0.0;
}

// FUNCTION: INKBALL 0x01003d0f
int CBall::CheckBoardBounds()
{
    Helpers::CLogBlock block("CBall::CheckBoardBounds", 0);
    tagRECT board;
    GetBoardRect(&board);
    int bounced = 0;
    double left = static_cast<double>(board.left);
    if (!(left > m_x))
    {
        int maxX = board.right - m_width;
        if (static_cast<double>(maxX) < m_x)
        {
            left = static_cast<double>(maxX - 1);
            m_x = left;
            bounced = 1;
            m_velocityX = -m_velocityX;
        }
    }
    else
    {
        m_x = left;
        bounced = 1;
        m_velocityX = -m_velocityX;
    }
    double top = static_cast<double>(board.top);
    if (top > m_y)
    {
        m_y = top;
        bounced = 1;
        m_velocityY = -m_velocityY;
    }
    else
    {
        int maxY = board.bottom - m_height;
        if (static_cast<double>(maxY) < m_y)
        {
            m_y = static_cast<double>(maxY - 1);
            bounced = 1;
            m_velocityY = -m_velocityY;
        }
    }
    return bounced;
}

// FUNCTION: INKBALL 0x01003dc7
int CBall::GetDrainPoints()
{
    Helpers::CLogBlock block("CBall::GetDrainPoints", 0);
    return DrainPoints[m_boardColor];
}

// FUNCTION: INKBALL 0x01003dfc
int CBall::GetBreakWallPoints()
{
    Helpers::CLogBlock block("CBall::GetBreakWallPoints", 0);
    return BreakPoints[m_boardColor];
}

// FUNCTION: INKBALL 0x01003e31
void CBall::InitBallPoints()
{
    Helpers::CLogBlock block("CBall::InitBallPoints", 0);
    int best = 0;
    float bestDot = static_cast<double>(m_ballPoints->m_points[0].y) * m_velocityY +
                    static_cast<double>(m_ballPoints->m_points[0].x) * m_velocityX;
    for (int i = 1; i < 32; ++i)
    {
        float dot = static_cast<double>(m_ballPoints->m_points[i].y) * m_velocityY +
                    static_cast<double>(m_ballPoints->m_points[i].x) * m_velocityX;
        if (bestDot < dot)
        {
            best = i;
            bestDot = dot;
        }
    }
    m_basePointIndex = best - 8;
    if (m_basePointIndex < 0)
        m_basePointIndex += 32;
    m_pointOffset = 0;
}

// FUNCTION: INKBALL 0x01003ec1
BallPoint* CBall::GetNextPoint()
{
    Helpers::CLogBlock block("CBall::GetNextPoint", 0);
    if (m_pointOffset > 16)
    {
        m_pointOffset = 0;
        return 0;
    }
    BallPoint* point = &m_ballPoints->m_points[(m_pointOffset + m_basePointIndex) % 32];
    ++m_pointOffset;
    return point;
}

// FUNCTION: INKBALL 0x01003f30
int CBall::GetCurrBallPoint()
{
    Helpers::CLogBlock block("CBall::GetCurrBallPoint", 0);
    return (m_basePointIndex + m_pointOffset) % 32;
}

// FUNCTION: INKBALL 0x01003f73
int CBall::GetPrevBallPoint()
{
    Helpers::CLogBlock block("CBall::GetPrevBallPoint", 0);
    if (!GetCurrBallPoint())
        return 31;
    return GetCurrBallPoint() - 1;
}

// FUNCTION: INKBALL 0x01003fc7
BallPoint* CBall::GetPoint(int index)
{
    Helpers::CLogBlock block("CBall::GetPoint", 0);
    return &m_ballPoints->m_points[index];
}

// FUNCTION: INKBALL 0x01003fff
int CBall::BallsIntersect(const CBall* other)
{
    Helpers::CLogBlock block("CBall::BallsIntersect", 0);
    double dx = m_x - other->m_x;
    double dy = m_y - other->m_y;
    return sqrt(dx * dx + dy * dy) < static_cast<double>(other->m_width) * 0.5 + 0.5 * static_cast<double>(m_width);
}

// FUNCTION: INKBALL 0x01004068
BallPoints::BallPoints(int diameter)
{
    Helpers::CLogBlock block("BallPoints::BallPoints", 0);
    double radius = static_cast<double>(diameter) * 0.5;
    try
    {
        m_points = new BallPoint[32];
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xC, &g_wppGuidAlloc);
        throw;
    }
    if (m_points)
    {
        int negativeRadius = static_cast<int>(-radius);
        m_points[0].x = negativeRadius;
        m_points[0].y = 0;
        m_points[1].x = static_cast<int>(-(cosd(11.25) * radius));
        m_points[1].y = static_cast<int>(-(sind(11.25) * radius));
        m_points[2].x = static_cast<int>(-(cosd(22.5) * radius));
        m_points[2].y = static_cast<int>(-(sind(22.5) * radius));
        m_points[3].x = static_cast<int>(-(cosd(33.75) * radius));
        m_points[3].y = static_cast<int>(-(sind(33.75) * radius));
        m_points[4].x = static_cast<int>(-(cosd(45.0) * radius));
        m_points[4].y = static_cast<int>(-(sind(45.0) * radius));
        m_points[5].x = static_cast<int>(-(cosd(56.25) * radius));
        m_points[5].y = static_cast<int>(-(sind(56.25) * radius));
        m_points[6].x = static_cast<int>(-(cosd(67.5) * radius));
        m_points[6].y = static_cast<int>(-(sind(67.5) * radius));
        m_points[7].x = static_cast<int>(-(cosd(78.75) * radius));
        m_points[7].y = static_cast<int>(-(sind(78.75) * radius));
        m_points[8].x = 0;
        m_points[8].y = negativeRadius;
        m_points[9].x = -m_points[7].x;
        m_points[9].y = m_points[7].y;
        m_points[10].x = -m_points[6].x;
        m_points[10].y = m_points[6].y;
        m_points[11].x = -m_points[5].x;
        m_points[11].y = m_points[5].y;
        m_points[12].x = -m_points[4].x;
        m_points[12].y = m_points[4].y;
        m_points[13].x = -m_points[3].x;
        m_points[13].y = m_points[3].y;
        m_points[14].x = -m_points[2].x;
        m_points[14].y = m_points[2].y;
        m_points[15].x = -m_points[1].x;
        m_points[15].y = m_points[1].y;
        m_points[16].x = static_cast<int>(radius);
        m_points[16].y = 0;
        m_points[17].x = m_points[15].x;
        m_points[17].y = -m_points[15].y;
        m_points[18].x = m_points[14].x;
        m_points[18].y = -m_points[14].y;
        m_points[19].x = m_points[13].x;
        m_points[19].y = -m_points[13].y;
        m_points[20].x = m_points[12].x;
        m_points[20].y = -m_points[12].y;
        m_points[21].x = m_points[11].x;
        m_points[21].y = -m_points[11].y;
        m_points[22].x = m_points[10].x;
        m_points[22].y = -m_points[10].y;
        m_points[23].x = m_points[9].x;
        m_points[23].y = -m_points[9].y;
        m_points[24].x = 0;
        m_points[24].y = static_cast<int>(radius);
        m_points[25].x = -m_points[23].x;
        m_points[25].y = m_points[23].y;
        m_points[26].x = -m_points[22].x;
        m_points[26].y = m_points[22].y;
        m_points[27].x = -m_points[21].x;
        m_points[27].y = m_points[21].y;
        m_points[28].x = -m_points[20].x;
        m_points[28].y = m_points[20].y;
        m_points[29].x = -m_points[19].x;
        m_points[29].y = m_points[19].y;
        m_points[30].x = -m_points[18].x;
        m_points[30].y = m_points[18].y;
        m_points[31].x = -m_points[17].x;
        m_points[31].y = m_points[17].y;
    }
}

// FUNCTION: INKBALL 0x010044ef
BallPoints::~BallPoints()
{
    Helpers::CLogBlock block("BallPoints::~BallPoints", 0);
    if (m_points)
    {
        delete[] m_points;
        m_points = 0;
    }
}

// FUNCTION: INKBALL 0x01004537
CBoardObject::CBoardObject()
{
    Helpers::CLogBlock block("CBoardObject::CBoardObject", 0);
    m_bitmapRect = 0;
    m_x = 0.0;
    m_y = 0.0;
    m_boardColor = 0;
    m_restitution = 1.0;
    m_mass = 1.0;
    m_width = 0x20;
    m_height = 0x20;
}

// FUNCTION: INKBALL 0x0100458d
CMovingObject::CMovingObject()
{
    Helpers::CLogBlock block("CMovingObject::CMovingObject", 0);
    m_velocityX = 0.0;
    m_velocityY = 0.0;
    m_previousX = 0.0;
    m_previousY = 0.0;
}

// FUNCTION: INKBALL 0x010045d1
CBall::CBall(tagRECT* bitmapRect, BOARD_COLOR color, int addToList, int diameter)
{
    Helpers::CLogBlock block("CBall::CBall", 0);
    m_refCount = 0;
    try
    {
        m_ballPoints = new BallPoints(diameter);
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidAlloc);
        throw;
    }
    m_basePointIndex = -1;
    m_mass = 1.0;
    m_boardColor = color;
    m_bitmapRect = bitmapRect;
    m_pointOffset = 0;
    m_pointCount = 32;
    m_tallness = 0;
    m_width = diameter;
    m_height = diameter;
    m_previousWidth = diameter;
    m_previousHeight = diameter;
    m_active = 0;
    m_needsRedraw = 0;
    for (int i = 0; i < 64; ++i)
        m_collisionResults[i] = 0;
    if (addToList)
        AddBallToUpdateList(this);
}

// FUNCTION: INKBALL 0x01004707
int CBall::Collide(CBall& other)
{
    Helpers::CLogBlock block("CBall::Collide", 0);
    int result = 0;
    if (BallsIntersect(&other))
    {
        if (MovingTowards(&other))
        {
            result = 1;
            double r1 = static_cast<double>(m_width) * 0.5;
            double r2 = 0.5 * static_cast<double>(other.m_width);
            double x1 = m_x + r1;
            double y1 = r1 + m_y;
            double x2 = other.m_x + r2;
            double y2 = r2 + other.m_y;
            double dx = x1 - x2;
            double dy = y1 - y2;
            double dist = sqrt(dy * dy + dx * dx);
            double nx = dx / dist;
            double ny = dy / dist;
            double rel = ny * m_velocityY + nx * m_velocityX - (other.m_velocityY * ny + other.m_velocityX * nx);
            double impulse = (rel * 2.0) / (m_mass + other.m_mass);
            m_velocityX = m_velocityX - other.m_mass * impulse * nx;
            m_velocityY = m_velocityY - other.m_mass * impulse * ny;
            other.m_velocityX = nx * (m_mass * impulse) + other.m_velocityX;
            other.m_velocityY = ny * (impulse * m_mass) + other.m_velocityY;
        }
        else
        {
            result = 1;
            return result;
        }
    }
    m_collisionResults[other.m_ballIndex] = result;
    other.m_collisionResults[m_ballIndex] = result;
    return result;
}

// FUNCTION: INKBALL 0x01004822
int CBall::VerifyCollision(tagRECT& rect, tagPOINT& point)
{
    Helpers::CLogBlock block("CBall::VerifyCollision", 0);
    tagPOINT center;
    GetCenterPoint(&center);
    if (0 < m_pointCount)
    {
        for (int i = 0; i < m_pointCount; ++i)
        {
            BallPoint* p = GetPoint(i);
            point.x = p->x + center.x;
            point.y = p->y + center.y;
            if (PointInRect(point.x, point.y, &rect))
                return 1;
        }
    }
    return 0;
}

// FUNCTION: INKBALL 0x010048ad
int CBall::Collide(int(__stdcall* callback)(const tagRECT&))
{
    Helpers::CLogBlock block("CBall::Collide", 0);
    int result;
    InitBallPoints();
    int end = -1;
    int start = -1;
    int hit = 0;
    tagPOINT center;
    GetCenterPoint(&center);
    BallPoint* next = GetNextPoint();
    while (next)
    {
        tagRECT rect;
        rect.left = center.x + next->x;
        rect.right = center.x + next->x;
        rect.top = center.y + next->y;
        rect.bottom = center.y + next->y;
        if (callback(rect))
        {
            int prev = GetPrevBallPoint();
            if (start == -1)
            {
                start = prev;
                end = prev;
            }
            else
            {
                end = prev;
            }
            hit = 1;
        }
        next = GetNextPoint();
    }
    if (hit)
    {
        int mid = (end + start) / 2;
        if (end < start)
            mid = (mid + 16) % 32;
        BallPoint* point = GetPoint(mid);
        Deflect(static_cast<double>(point->x), static_cast<double>(point->y));
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

// FUNCTION: INKBALL 0x010049ab
int CBall::Collide(int(__stdcall* callback)(const tagPOINT&, const CBall*))
{
    Helpers::CLogBlock block("CBall::Collide", 0);
    int result;
    InitBallPoints();
    int end = -1;
    int start = -1;
    int hit = 0;
    tagPOINT center;
    GetCenterPoint(&center);
    BallPoint* next = GetNextPoint();
    while (next)
    {
        tagPOINT point;
        point.x = center.x + next->x;
        point.y = center.y + next->y;
        if (callback(point, this))
        {
            int prev = GetPrevBallPoint();
            if (start == -1)
            {
                start = prev;
                end = prev;
            }
            else
            {
                end = prev;
            }
            hit = 1;
        }
        next = GetNextPoint();
    }
    if (hit)
    {
        int mid = (end + start) / 2;
        if (end < start)
            mid = (mid + 16) % 32;
        BallPoint* point = GetPoint(mid);
        Deflect(static_cast<double>(point->x), static_cast<double>(point->y));
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

// FUNCTION: INKBALL 0x01004a99
void CBall::SetTallness(int tallness)
{
    Helpers::CLogBlock block("CBall::SetTallness", 0);
    int delta = tallness - m_tallness;
    if (delta != 0)
    {
        double deltaDouble = static_cast<double>(delta);
        int delta2 = 2 * delta;
        double oldX = m_x;
        m_width += delta2;
        m_height += delta2;
        m_x = oldX - deltaDouble;
        m_y = m_y - deltaDouble;
        CheckBoardBounds();
        m_tallness = tallness;
        try
        {
            BallPoints* newPoints = new BallPoints(m_width);
            if (m_ballPoints)
            {
                delete m_ballPoints;
                m_ballPoints = 0;
            }
            m_ballPoints = newPoints;
        }
        catch (...)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xB, &g_wppGuidAlloc);
        }
    }
}

// FUNCTION: INKBALL 0x01004b72
CBall::~CBall()
{
    Helpers::CLogBlock block("CBall::~CBall", 0);
    if (m_ballPoints)
    {
        delete m_ballPoints;
        m_ballPoints = 0;
    }
}

// FUNCTION: INKBALL 0x01004be8
unsigned int CBall::Release()
{
    Helpers::CLogBlock block("CBall::Release", 0);
    unsigned int result = --m_refCount;
    if (result == 0)
        delete this;
    return result;
}

// FUNCTION: INKBALL 0x01004c37
void CBall::UpdateObject(unsigned int time)
{
    Helpers::CLogBlock block("CBall::UpdateObject", 0);
    if (m_active)
    {
        double dt = static_cast<double>(time) / 1000.0;
        m_lastX = m_x;
        m_lastY = m_y;
        m_x = m_velocityX * dt + m_x;
        m_y = dt * m_velocityY + m_y;
        if (!CheckBoardBounds())
        {
            AddRef();
            CheckForBallCollisionWithNonDeflectingTile(this);
            if (static_cast<int>(m_x) != static_cast<int>(m_lastX) ||
                static_cast<int>(m_y) != static_cast<int>(m_lastY))
            {
                CheckForBallCollisionWithBall(this);
                CheckForBallCollisionWithInk(this);
                CheckForBallCollisionWithTile(this);
            }
            Release();
        }
    }
}

// FUNCTION: INKBALL 0x01004d10
IDirectDrawSurface7* CSurface::GetDDrawSurface()
{
    Helpers::CLogBlock block("CSurface::GetDDrawSurface", 0);
    return m_surface;
}

// FUNCTION: INKBALL 0x01004d3d
tagRECT* CBitmapRects::GetBitmapRect(BITMAP_RECT type)
{
    Helpers::CLogBlock block("CBitmapRects::GetBitmapRect", 0);
    return &m_bitmapRects[type];
}

// FUNCTION: INKBALL 0x01004d70
long CBallManager::InitSurface()
{
    long result = 0;
    Helpers::CLogBlock block("CBallManager::InitSurface", &result);
    result = g_pDisplay->CreateSurface(&g_pBallManagerSurface, m_width, m_height);
    return result;
}

// FUNCTION: INKBALL 0x01004dcb
void CBallManager::Restore()
{
    Helpers::CLogBlock block("CBallManager::Restore", 0);
    g_pBallManagerSurface->GetDDrawSurface()->Restore();
    DrawToSurface();
}

// FUNCTION: INKBALL 0x01004e41
void CBallManager::UpdateBallList()
{
    Helpers::CLogBlock block("CBallManager::UpdateBallList", 0);
    int slot = 0;
    CBall* firstBall = m_balls[0];
    CBall** pBall = m_balls;
    for (int i = 5; i != 0; --i)
    {
        *pBall = pBall[1];
        (*pBall)->m_active = 0;
        ++pBall;
    }
    m_balls[5] = firstBall;
    firstBall->m_active = 0;
    int index = m_nextBallIndex;
    if (index < m_nextBallIndex + m_remainingBalls)
    {
        CBall** slotPtr = m_balls;
        do
        {
            CBall* ball = GetBall(index);
            (*slotPtr)->m_boardColor = ball->m_boardColor;
            ++slot;
            (*slotPtr++)->m_active = 1;
            if (slot > 5)
                break;
            ++index;
        } while (index < m_nextBallIndex + m_remainingBalls);
    }
}

// FUNCTION: INKBALL 0x01004ee8
void CBallManager::InitBallPositions()
{
    Helpers::CLogBlock block("CBallManager::InitBallPositions", 0);
    m_balls[0]->m_x = 104.0;
    m_balls[0]->m_y = 14.0;
    for (int i = 1; i < 6; ++i)
    {
        m_balls[i]->m_x = static_cast<double>(m_balls[i - 1]->m_width) + m_balls[i - 1]->m_x + 0.0;
        m_balls[i]->m_y = 14.0;
        m_previewBlinkPhase = 0;
    }
}

// FUNCTION: INKBALL 0x01004f54
void CBallManager::UpdateBallPositions(unsigned int time)
{
    Helpers::CLogBlock block("CBallManager::UpdateBallPositions", 0);
    double delta = static_cast<double>(time) / 1000.0;
    if (m_balls[0]->m_x <= 6.0)
    {
        m_balls[0]->m_velocityX = 0.0;
        m_balls[0]->m_x = 6.0;
    }
    else
    {
        m_balls[0]->m_velocityX -= 6.0;
        m_balls[0]->m_x += m_balls[0]->m_velocityX * delta;
        m_balls[0]->m_y += m_balls[0]->m_velocityY * delta;
    }
    CBall** ballPtr = &m_balls[1];
    for (int i = 5; i > 0; ++ballPtr, --i)
    {
        if (static_cast<double>(ballPtr[-1]->m_width) + ballPtr[-1]->m_x + 0.0 >= (*ballPtr)->m_x)
        {
            (*ballPtr)->m_velocityX = 0.0;
            (*ballPtr)->m_x = static_cast<double>(ballPtr[-1]->m_width) + ballPtr[-1]->m_x + 0.0;
        }
        else
        {
            (*ballPtr)->m_velocityX -= static_cast<double>(i);
            (*ballPtr)->m_x += (*ballPtr)->m_velocityX * delta;
            (*ballPtr)->m_y += (*ballPtr)->m_velocityY * delta;
        }
    }
}

// FUNCTION: INKBALL 0x0100504b
void CBallManager::DrawToSurface()
{
    Helpers::CLogBlock block("CBallManager::DrawToSurface", 0);
    g_pBallManagerSurface->GetDDrawSurface()->Blt(&m_displayRect, g_pGamePiecesSurface->GetDDrawSurface(),
                                                  g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(106)), 0, 0);
    for (int i = 0; i < 6; ++i)
    {
        if (m_balls[i]->m_active && (i != 0 || m_previewBlinkPhase == 0))
        {
            tagRECT rect;
            m_balls[i]->GetBoundingRect(&rect);
            tagRECT* bitmapRect = g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(m_balls[i]->m_boardColor + 12));
            tagRECT srcRect;
            srcRect.left = bitmapRect->left;
            srcRect.top = bitmapRect->top;
            srcRect.right = bitmapRect->right;
            srcRect.bottom = bitmapRect->bottom;
            if (rect.left < 104)
            {
                if (rect.right > 104)
                    srcRect.right += 104 - rect.right;
                g_pBallManagerSurface->GetDDrawSurface()->BltFast(static_cast<unsigned long>(m_balls[i]->m_x),
                                                                  static_cast<unsigned long>(m_balls[i]->m_y),
                                                                  g_pGamePiecesSurface->GetDDrawSurface(), &srcRect, 0);
            }
        }
    }
    AddDisplayUpdateRect(&m_displayRect);
}

// FUNCTION: INKBALL 0x01005187
void CBallManager::AddBallGenerator(CBoardTile* tile)
{
    Helpers::CLogBlock block("CBallManager::AddBallGenerator", 0);
    m_generators[m_generatorCount++] = tile;
}

// FUNCTION: INKBALL 0x010051bf
CBoardTile* CBallManager::GetRandomBallLauncher()
{
    Helpers::CLogBlock block("CBallManager::GetRandomBallLauncher", 0);
    return m_generators[GetRandomNumber(m_generatorCount)];
}

// FUNCTION: INKBALL 0x01005205
void CBallManager::SetBallOnLauncher(CBall* ball, CBoardTile* tile)
{
    Helpers::CLogBlock block("CBallManager::SetBallOnLauncher", 0);
    if (m_generatorCount)
    {
        tagPOINT center;
        tile->GetCenterPoint(&center);
        int radius = ball->m_width / 2;
        ball->m_x = static_cast<double>(center.x - radius);
        ball->m_y = static_cast<double>(center.y - radius);
    }
}

// FUNCTION: INKBALL 0x01005278
void CBallManager::SetBallSpeed(CBall* ball, double angle)
{
    Helpers::CLogBlock block("CBallManager::SetBallSpeed", 0);
    int speed = m_maxSpeed;
    if (speed != m_minSpeed)
        speed = m_minSpeed + GetRandomNumber(speed - m_minSpeed);
    double speedValue = static_cast<double>(speed);
    if (angle == -1.0)
    {
        double vx = static_cast<double>(GetRandomNumber(100)) / 100.0 * speedValue;
        ball->m_velocityX = vx;
        ball->m_velocityY = sqrt(speedValue * speedValue - vx * vx);
        if (GetRandomNumber(2))
            ball->m_velocityX = -ball->m_velocityX;
        if (GetRandomNumber(2))
            ball->m_velocityY = -ball->m_velocityY;
    }
    else
    {
        if (angle == 0.0)
            angle = 360.0;
        if (angle <= 90.0)
        {
            angle = 90.0 - angle;
            ball->m_velocityX = cosd(angle) * speedValue;
            ball->m_velocityY = -(sind(angle) * speedValue);
        }
        else if (angle <= 180.0)
        {
            angle = 180.0 - angle;
            ball->m_velocityX = sind(angle) * speedValue;
            ball->m_velocityY = cosd(angle) * speedValue;
        }
        else if (angle <= 270.0)
        {
            angle = 270.0 - angle;
            ball->m_velocityX = -(cosd(angle) * speedValue);
            ball->m_velocityY = sind(angle) * speedValue;
        }
        else
        {
            angle = 360.0 - angle;
            ball->m_velocityX = -(sind(angle) * speedValue);
            ball->m_velocityY = -(cosd(angle) * speedValue);
        }
    }
}

// FUNCTION: INKBALL 0x01005453
void CBallManager::UpdateObject(unsigned int time)
{
    Helpers::CLogBlock block("CBallManager::UpdateObject", 0);
    if (m_previewDirty)
    {
        UpdateBallList();
        InitBallPositions();
        m_previewDirty = 0;
    }
    if (m_remainingBalls > 0)
    {
        UpdateBallPositions(time);
        m_spawnCountdown -= time;
        int remaining = m_spawnCountdown;
        if (remaining <= 800)
        {
            m_previewBlinkTimer += time;
            if (m_previewBlinkTimer >= 100)
            {
                m_previewBlinkTimer = 0;
                m_previewBlinkPhase = m_previewBlinkPhase == 0;
            }
        }
        if (remaining <= 0 && m_generatorCount > 0)
        {
            CBoardTile* launcher = GetRandomBallLauncher();
            if (!BallOnTile(launcher))
            {
                int index = m_nextBallIndex;
                m_nextBallIndex = index + 1;
                CBall* ball = GetBall(index);
                SetBallOnLauncher(ball, launcher);
                SetBallSpeed(ball, -1.0);
                ball->m_needsRedraw = 1;
                ball->m_active = 1;
                int interval = m_spawnInterval;
                --m_remainingBalls;
                m_previewBlinkPhase = 0;
                m_spawnCountdown = interval;
                UpdateBallList();
                if (!m_timerStartRequested)
                {
                    m_timerStartRequested = 1;
                    StartTimer();
                }
            }
            else
            {
                m_spawnCountdown = 0;
            }
        }
    }
    else
    {
        StartTimer();
    }
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100560f
CBallManager::CBallManager()
{
    long result = 0;
    Helpers::CLogBlock block("CBallManager::CBallManager", &result);
    m_width = 104;
    m_displayRect.right = 104;
    m_screenX = 0;
    m_screenY = 0;
    m_height = 42;
    m_displayRect.left = 0;
    m_displayRect.top = 0;
    m_displayRect.bottom = 42;
    if (InitSurface() < 0)
        throw std::bad_alloc();
    result = g_pBallManagerSurface->GetDDrawSurface()->Blt(&m_displayRect, g_pGamePiecesSurface->GetDDrawSurface(),
                                                           g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(106)),
                                                           0, 0);
    m_nextBallIndex = 0;
    m_remainingBalls = 0;
    m_spawnInterval = 4;
    m_timerStartRequested = 0;
    m_minSpeed = 150;
    m_maxSpeed = 150;
    m_previewBlinkTimer = 0;
    m_previewBlinkPhase = 0;
    int i = 0;
    try
    {
        for (i = 0; i < 6; ++i)
        {
            CBall* ball = new CBall(0, static_cast<BOARD_COLOR>(0), 0, 18);
            m_balls[i] = ball;
            if (ball)
                ball->AddRef();
        }
    }
    catch (...)
    {
        while (i > 0)
        {
            --i;
            if (m_balls[i])
            {
                m_balls[i]->Release();
                m_balls[i] = 0;
            }
        }
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidCtor, -1);
        result = E_FAIL;
        throw;
    }
    m_generatorCount = 0;
    memset(m_generators, 0, sizeof(m_generators));
}

// FUNCTION: INKBALL 0x010057bb
CBallManager::~CBallManager()
{
    Helpers::CLogBlock block("CBallManager::~CBallManager", 0);
    for (int i = 0; i < 6; ++i)
    {
        if (m_balls[i])
        {
            m_balls[i]->Release();
            m_balls[i] = 0;
        }
    }
}

// FUNCTION: INKBALL 0x01005838
int __stdcall fPrevSeen(int value, BOARDHIST* history, int maxCount)
{
    Helpers::CLogBlock block("fPrevSeen", 0);
    for (int i = 0; i < history->count; ++i)
    {
        if (value == history->history[i])
            return 1;
    }
    int count = history->count;
    if (static_cast<unsigned int>(count) < 10 && count + 1 < maxCount)
        history->count = count + 1;
    int newCount = history->count;
    if (newCount > 1)
    {
        while (--newCount > 0)
            history->history[newCount] = history->history[newCount - 1];
    }
    history->history[0] = value;
    return 0;
}

// FUNCTION: INKBALL 0x010058b6
CBoardManager::CBoardManager()
{
    Helpers::CLogBlock block("CBoardManager::CBoardManager", 0);
    HRSRC resource = Helpers::FindResourceW(0, MAKEINTRESOURCEW(ResourceBoardData), L"IKL", 0);
    if (resource)
    {
        void* data = Helpers::LoadResource(0, resource, 0);
        if (data)
        {
            DWORD size = SizeofResource(0, resource);
            void* locked = LockResource(data);
            if (size == sizeof g_BoardData && locked)
                memcpy(g_BoardData, locked, size);
        }
    }
}

// FUNCTION: INKBALL 0x01005943
CBoardManager::~CBoardManager()
{
    Helpers::CLogBlock block("CBoardManager::~CBoardManager", 0);
    g_CRegistryManager.WriteDifficulty(m_difficulty);
}

static unsigned int ReadBoardWord(const unsigned char* data)
{
    return (static_cast<unsigned int>(data[0]) << 8) | data[1];
}

static bool CopyBoard(const BoardCollection& entry, unsigned char* out, int& result)
{
    if (!out || entry.offset > sizeof g_BoardData - 2)
        return false;
    const unsigned char* source = g_BoardData + entry.offset;
    const unsigned int length = ReadBoardWord(source);
    if (length < 9 || length > sizeof g_lastLoadedLevel || length > sizeof g_BoardData - entry.offset - 2)
        return false;
    memcpy(out, source + 2, length);
    memcpy(g_lastLoadedLevel, source + 2, length);
    result = g_lastLoadedLevelSize = length;
    if (!g_pCGameBoard)
        return true;
    WCHAR title[512] = {};
    Helpers::LoadStringW(0, StringAppName, title, 512, 0);
    SetWindowTextW(GetMainWindowHwnd(), title);
    return true;
}

// FUNCTION: INKBALL 0x0100598b
int __stdcall SearchBoardList(const wchar_t* name, unsigned char* out, int count, BoardCollection* boards, int& result)
{
    Helpers::CLogBlock block("SearchBoardList", 0);
    if (!name || !boards)
        return 0;
    for (int i = 0; i < count; ++i)
    {
        if (!_wcsicmp(name, boards[i].name))
            return CopyBoard(boards[i], out, result);
    }
    return 0;
}

// FUNCTION: INKBALL 0x01005aac
int CBoardManager::LoadBoardFromResources(const wchar_t* name, unsigned char* out, int& result)
{
    Helpers::CLogBlock block("CBoardManager::LoadBoardFromResources", 0);
    for (int i = 0; i < iBoardCollectionsCount; ++i)
    {
        if (SearchBoardList(name, out, iBoardCounts[i], pBoardCollections[i], result))
            return 1;
    }
    return 0;
}

// FUNCTION: INKBALL 0x01005b15
void CBoardManager::LoadRandomBoardFromResources(unsigned char* out, int& result)
{
    Helpers::CLogBlock block("CBoardManager::LoadRandomBoardFromResources", 0);
    result = 0;
    if (!paBoardList || iBoardListCount <= 0)
        return;
    int index;
    do
    {
        index = GetRandomNumber(iBoardListCount);
    } while (fPrevSeen(index, &g_bhPrevBoards, iBoardListCount));
    CopyBoard(paBoardList[index], out, result);
}

// FUNCTION: INKBALL 0x01005bf0
void CBoardManager::LoadRandomBonusBoardFromResources(unsigned char* out, int& result)
{
    Helpers::CLogBlock block("CBoardManager::LoadRandomBonusBoardFromResources", 0);
    result = 0;
    if (!paBonusBoardList || iBonusBoardListCount <= 0)
        return;
    int index;
    do
    {
        index = GetRandomNumber(iBonusBoardListCount);
    } while (fPrevSeen(index, &g_bhPrevBonusBoards, iBonusBoardListCount));
    CopyBoard(paBonusBoardList[index], out, result);
}

// FUNCTION: INKBALL 0x01005ccb
void CBoardManager::SetDifficulty(BOARD_DIFFICULTY difficulty)
{
    Helpers::CLogBlock block("CBoardManager::SetDifficulty", 0);
    KillPlayer(DEATH_REASON_RESTART);
    m_difficulty = difficulty;
    memset(&g_bhPrevBoards, 0, sizeof(g_bhPrevBoards));
    memset(&g_bhPrevBonusBoards, 0, sizeof(g_bhPrevBonusBoards));
    if (difficulty == 0)
    {
        iBoardListCount = iBeginnerBoardsCount;
        iBonusBoardListCount = iBeginnerBonusBoardsCount;
        paBoardList = g_aBeginnerBoards;
        paBonusBoardList = g_aBeginnerBonusBoards;
    }
    else if (difficulty == 1)
    {
        iBoardListCount = iNoviceBoardsCount;
        iBonusBoardListCount = iNoviceBonusBoardsCount;
        paBoardList = g_aNoviceBoards;
        paBonusBoardList = g_aNoviceBonusBoards;
    }
    else if (difficulty == 2)
    {
        iBoardListCount = iIntermediateBoardsCount;
        iBonusBoardListCount = iIntermediateBonusBoardsCount;
        paBoardList = g_aIntermediateBoards;
        paBonusBoardList = g_aIntermediateBonusBoards;
    }
    else if (difficulty == 3)
    {
        iBoardListCount = iAdvancedBoardsCount;
        iBonusBoardListCount = iAdvancedBonusBoardsCount;
        paBoardList = g_aAdvancedBoards;
        paBonusBoardList = g_aAdvancedBonusBoards;
    }
    else if (difficulty == 4)
    {
        iBoardListCount = iExpertBoardsCount;
        iBonusBoardListCount = iExpertBonusBoardsCount;
        paBoardList = g_aExpertBoards;
        paBonusBoardList = g_aExpertBonusBoards;
    }
    else
    {
        m_difficulty = 0;
        iBoardListCount = iBeginnerBoardsCount;
        iBonusBoardListCount = iBeginnerBonusBoardsCount;
        paBoardList = g_aBeginnerBoards;
        paBonusBoardList = g_aBeginnerBonusBoards;
    }
}

// FUNCTION: INKBALL 0x01005e13
const unsigned char* CBoardManager::GetLastLoadedBoardData()
{
    Helpers::CLogBlock block("CBoardManager::GetLastLoadedBoardData", 0);
    return g_lastLoadedLevel;
}

// FUNCTION: INKBALL 0x01005efa
int __stdcall CalcUnsqrtDistance(tagPOINT* first, tagPOINT* second)
{
    Helpers::CLogBlock block("CalcUnsqrtDistance", 0);
    int dy = first->y - second->y;
    return dy * dy + (first->x - second->x) * (first->x - second->x);
}

// FUNCTION: INKBALL 0x01005f3f
void CBoardTile::SetClosestSide(tagPOINT* point)
{
    Helpers::CLogBlock block("CBoardTile::SetClosestSide", 0);
    tagRECT rect;
    GetBoundingRect(&rect);
    tagPOINT closest;
    closest.x = point->x;
    closest.y = rect.top;
    CalcUnsqrtDistance(point, &closest);
    closest.x = rect.right;
    closest.y = point->y;
    CalcUnsqrtDistance(point, &closest);
    closest.x = point->x;
    closest.y = rect.bottom;
    CalcUnsqrtDistance(point, &closest);
    closest.x = rect.left;
    closest.y = point->y;
    CalcUnsqrtDistance(point, &closest);
}

// FUNCTION: INKBALL 0x01005fdd
void CBoardTile::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTile::DeflectBall", 0);
    ball.SetTallness(0);
}

// FUNCTION: INKBALL 0x0100601f
TILE_CARE_COLLIDE CBoardTile::CareAboutCollisions(const CBall* ball, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTile::CareAboutCollisions", 0);
    if (ball->m_tallness)
        return static_cast<TILE_CARE_COLLIDE>(1);
    return static_cast<TILE_CARE_COLLIDE>(0);
}

// FUNCTION: INKBALL 0x01006062
void CBoardTileBreakWall::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileBreakWall::DeflectBall", 0);
    PerformStandardWallDeflection(this, &ball);
    if (!m_boardColor || m_boardColor == ball.m_boardColor)
    {
        ConvertTileToFloor(this);
        ScoreBreak(&ball);
    }
}

// FUNCTION: INKBALL 0x010060be
void CBoardTileBumper::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileBumper::DeflectBall", 0);
    PerformStandardWallDeflection(this, &ball);
}

// FUNCTION: INKBALL 0x01006101
TILE_CARE_COLLIDE CBoardTileBumper::CareAboutCollisions(const CBall* ball, const tagPOINT* point)
{
    Helpers::CLogBlock block("CBoardTileBumper::CareAboutCollisions", 0);
    tagPOINT center;
    tagPOINT ballCenter;
    tagRECT rect;
    GetCenterPoint(&center);
    const_cast<CBall*>(ball)->GetCenterPoint(&ballCenter);
    GetBoundingRect(&rect);
    int margin = m_width / 3;
    bool collide = false;
    if (m_direction == 0)
    {
        if (m_boardColor && m_boardColor != ball->m_boardColor)
        {
            if (!point)
                collide = true;
            else
            {
                rect.top += margin;
                rect.bottom -= margin;
                if (PointInRect(point->x, point->y, &rect))
                    collide = true;
            }
        }
    }
    else if (m_direction == 2)
    {
        if (m_boardColor && m_boardColor != ball->m_boardColor)
        {
            if (!point)
                collide = true;
            else
            {
                rect.left += margin;
                rect.right -= margin;
                if (PointInRect(point->x, point->y, &rect))
                    collide = true;
            }
        }
    }
    if (collide)
        return static_cast<TILE_CARE_COLLIDE>(2);
    return static_cast<TILE_CARE_COLLIDE>(0);
}

// FUNCTION: INKBALL 0x010061c3
void CBall::SetXVel(double velocity)
{
    Helpers::CLogBlock block("CBall::SetXVel", 0);
    if (fabs(velocity) <= 400.0)
        m_velocityX = velocity;
    else
        m_velocityX = 400.0 * (m_velocityX / fabs(m_velocityX));
}

// FUNCTION: INKBALL 0x01006218
void CBall::SetYVel(double velocity)
{
    Helpers::CLogBlock block("CBall::SetYVel", 0);
    if (fabs(velocity) <= 400.0)
        m_velocityY = velocity;
    else
        m_velocityY = 400.0 * (m_velocityY / fabs(m_velocityY));
}

// FUNCTION: INKBALL 0x0100626d
void CBoardTileChevron::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileChevron::DeflectBall", 0);
    if (m_direction == 0)
    {
        ball.m_velocityY -= 3.0;
        ball.SetYVel(ball.m_velocityY);
    }
    else if (m_direction == 1)
    {
        ball.m_velocityY += 3.0;
        ball.SetYVel(ball.m_velocityY);
    }
    else if (m_direction == 2)
    {
        ball.m_velocityX -= 3.0;
        ball.SetXVel(ball.m_velocityX);
    }
    else if (m_direction == 3)
    {
        ball.m_velocityX += 3.0;
        ball.SetXVel(ball.m_velocityX);
    }
}

// FUNCTION: INKBALL 0x0100630d
void CBoardTileDrain::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileDrain::DeflectBall", 0);
    tagRECT rect;
    tagPOINT center;
    double dist;
    GetBoundingRect(&rect);
    int side = m_tileType;
    LONG right;
    if (side == 2 || side == 4)
        right = rect.right;
    else
        right = rect.left;
    LONG bottom;
    if (side == 2 || side == 3)
        bottom = rect.bottom;
    else
        bottom = rect.top;
    ball.GetCenterPoint(&center);
    int dx = center.x - right;
    int dy = center.y - bottom;
    dist = sqrt(static_cast<double>(dx * dx + dy * dy));
    int frame = ball.m_boardColor;
    if (dist <= 42.0)
        frame += 7;
    else
        frame += 2;
    ball.m_bitmapRect = g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(frame));
    if (static_cast<double>(ball.m_width) * 0.5 + dist <= 12.0)
    {
        int myColor = m_boardColor;
        int ballColor = ball.m_boardColor;
        if (myColor != ballColor && myColor && ballColor)
        {
            KillPlayer(DEATH_REASON_WRONG_COLOR);
        }
        else
        {
            ScoreBall(&ball, static_cast<BOARD_COLOR>(myColor));
            ball.m_active = 0;
            if (myColor && ballColor)
                ToggleRLWalls(static_cast<BOARD_COLOR>(myColor));
        }
    }
    else if (dist <= 32.0)
    {
        double factor = 1.0 / (dist * dist);
        ball.m_velocityX = ball.m_velocityX * 0.993 - static_cast<double>(dx) * factor * 25.0;
        ball.m_velocityY = 0.993 * ball.m_velocityY - 25.0 * (factor * static_cast<double>(dy));
        ball.SetTallness(Round(0.0 - 3.0 / dist * 8.0));
    }
}

// FUNCTION: INKBALL 0x010064a6
void CBoardTileOWF::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileOWF::DeflectBall", 0);
    PerformStandardWallDeflection(this, &ball);
}

// FUNCTION: INKBALL 0x010064e9
TILE_CARE_COLLIDE CBoardTileOWF::CareAboutCollisions(const CBall* ball, const tagPOINT* point)
{
    Helpers::CLogBlock block("CBoardTileOWF::CareAboutCollisions", 0);
    tagPOINT center;
    tagPOINT ballCenter;
    tagRECT rect;
    GetCenterPoint(&center);
    const_cast<CBall*>(ball)->GetCenterPoint(&ballCenter);
    GetBoundingRect(&rect);
    int margin = static_cast<int>(static_cast<double>(m_width) / 1.6);
    bool valid;
    bool collide;
    if (m_direction == 0)
    {
        rect.bottom -= margin;
        valid = true;
        collide = ballCenter.y < (rect.bottom + rect.top) / 2 && ball->m_velocityY > 0.0;
    }
    else if (m_direction == 1)
    {
        rect.top += margin;
        valid = true;
        collide = ballCenter.y > (rect.top + rect.bottom) / 2 && ball->m_velocityY < 0.0;
    }
    else if (m_direction == 2)
    {
        rect.right -= margin;
        valid = true;
        collide = ballCenter.x < (rect.right + rect.left) / 2 && ball->m_velocityX > 0.0;
    }
    else if (m_direction == 3)
    {
        rect.left += margin;
        valid = true;
        collide = ballCenter.x > (rect.left + rect.right) / 2 && ball->m_velocityX < 0.0;
    }
    else
    {
        valid = false;
        collide = false;
    }
    if (valid && !collide && m_boardColor && m_boardColor != ball->m_boardColor &&
        (!point || PointInRect(point->x, point->y, &rect)))
        collide = true;
    if (collide)
        return static_cast<TILE_CARE_COLLIDE>(2);
    return static_cast<TILE_CARE_COLLIDE>(0);
}

// FUNCTION: INKBALL 0x01006619
void CBoardTileRLColored::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileRLColored::DeflectBall", 0);
    PerformStandardWallDeflection(this, &ball);
}

// FUNCTION: INKBALL 0x0100665c
void CBoardTileRLColored::UpdateObject(unsigned int time)
{
    Helpers::CLogBlock block("CBoardTileRLColored::UpdateObject", 0);
    m_animationElapsed += time;
    int state = m_state;
    int oldFrame = m_frame;
    unsigned int elapsed = m_animationElapsed;
    if (state == 0)
    {
        if (oldFrame > 0 && elapsed > 0x32)
        {
            m_frame = oldFrame - 1;
            m_animationElapsed = 0;
        }
    }
    else if (state == 1)
    {
        if (!BallOnTile(this))
        {
            m_state = 2;
            m_animationElapsed = 0;
        }
    }
    else if (oldFrame < 4 && elapsed > 0x32)
    {
        m_frame = oldFrame + 1;
        m_animationElapsed = 0;
    }
    int newFrame = m_frame;
    if (newFrame != oldFrame)
    {
        m_bitmapRect = ::GetBitmapRect(static_cast<BITMAP_RECT>(5 * newFrame + m_boardColor + 77));
        UpdateBoardTile(this);
        ShadowizeTile(this);
    }
}

// FUNCTION: INKBALL 0x01006706
CBoardTile::CBoardTile()
{
    Helpers::CLogBlock block("CBoardTile::CBoardTile", 0);
    m_frame = 0;
}

// FUNCTION: INKBALL 0x01006740
CBoardTileRLColored::CBoardTileRLColored(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, int frame)
{
    Helpers::CLogBlock block("CBoardTileRLColored::CBoardTileRLColored", 0);
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_boardColor = color;
    m_frame = frame;
    m_tileType = 7;
    m_state = frame != 0 ? 2 : 0;
    m_animationElapsed = 0;
    AddGameObjectToUpdateList(this);
    AddRLColoredWallToList(this);
}

// FUNCTION: INKBALL 0x010067ca
TILE_CARE_COLLIDE CBoardTileRLColored::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileRLColored::CareAboutCollisions", 0);
    if (m_frame > 0)
        return static_cast<TILE_CARE_COLLIDE>(2);
    return static_cast<TILE_CARE_COLLIDE>(0);
}

// FUNCTION: INKBALL 0x0100680f
void CBoardTileRLGray::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileRLGray::DeflectBall", 0);
    PerformStandardWallDeflection(this, &ball);
}

// FUNCTION: INKBALL 0x01006852
void CBoardTileRLGray::UpdateObject(unsigned int time)
{
    Helpers::CLogBlock block("CBoardTileRLGray::UpdateObject", 0);
    m_stateElapsed += time;
    m_frameElapsed += time;
    int state = m_state;
    int oldFrame = m_frame;
    unsigned int elapsed = m_stateElapsed;
    unsigned int elapsed2 = m_frameElapsed;
    if (state == 0)
    {
        if (elapsed < m_idleDuration)
        {
            if (oldFrame > 0 && elapsed2 > 0x32)
            {
                m_frame = oldFrame - 1;
                m_frameElapsed = 0;
            }
        }
        else
        {
            m_state = 1;
            m_stateElapsed = 0;
        }
    }
    else if (state == 1)
    {
        if (elapsed > m_activeDuration)
        {
            m_state = 0;
            m_stateElapsed = 0;
        }
        else if (!BallOnTile(this))
        {
            m_state = 2;
            m_stateElapsed = 0;
            m_frameElapsed = 0;
        }
    }
    else
    {
        if (elapsed >= m_activeDuration)
        {
            m_state = 0;
            m_stateElapsed = 0;
            m_frameElapsed = 0;
        }
        else if (oldFrame < 4 && elapsed2 > 0x32)
        {
            m_frame = oldFrame + 1;
            m_frameElapsed = 0;
        }
    }
    int newFrame = m_frame;
    if (newFrame != oldFrame)
    {
        m_bitmapRect = ::GetBitmapRect(static_cast<BITMAP_RECT>(5 * newFrame + 77));
        UpdateBoardTile(this);
        ShadowizeTile(this);
    }
}

// FUNCTION: INKBALL 0x01006928
CBoardTileRLGray::CBoardTileRLGray(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, int frame,
                                   unsigned long time1, unsigned long time2)
{
    Helpers::CLogBlock block("CBoardTileRLGray::CBoardTileRLGray", 0);
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_boardColor = color;
    m_activeDuration = time1;
    m_idleDuration = time2;
    m_frame = frame;
    m_tileType = 7;
    m_state = frame != 0 ? 2 : 0;
    m_stateElapsed = 0;
    m_frameElapsed = 0;
    AddGameObjectToUpdateList(this);
}

// FUNCTION: INKBALL 0x010069b9
TILE_CARE_COLLIDE CBoardTileRLGray::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileRLGray::CareAboutCollisions", 0);
    if (m_frame > 0)
        return static_cast<TILE_CARE_COLLIDE>(2);
    return static_cast<TILE_CARE_COLLIDE>(0);
}

// FUNCTION: INKBALL 0x010069fe
void CBoardTileWall::DeflectBall(CBall& ball)
{
    Helpers::CLogBlock block("CBoardTileWall::DeflectBall", 0);
    if (m_boardColor)
        SetBallColor(&ball, static_cast<BOARD_COLOR>(m_boardColor));
    PerformStandardWallDeflection(this, &ball);
}

// FUNCTION: INKBALL 0x01006a51
void CMovingObject::PrepareToMove()
{
    Helpers::CLogBlock block("CMovingObject::PrepareToMove", 0);
    m_previousX = m_x;
    m_previousY = m_y;
    m_lastX = m_x;
    m_lastY = m_y;
    m_previousWidth = m_width;
    m_previousHeight = m_height;
}

// FUNCTION: INKBALL 0x01006a9e
void CBoardTileRLColored::ToggleState()
{
    Helpers::CLogBlock block("CBoardTileRLColored::ToggleState", 0);
    m_state = (m_state == 0);
}

// FUNCTION: INKBALL 0x01006ad2
void CInk::SetInkRedrawFlag()
{
    Helpers::CLogBlock block("CInk::SetInkRedrawFlag", 0);
    m_redrawFlag = 1;
}

// FUNCTION: INKBALL 0x01006b02
unsigned int CScoreManager::GetScore()
{
    Helpers::CLogBlock block("CScoreManager::GetScore", 0);
    return m_score;
}

// FUNCTION: INKBALL 0x01006b30
IDirectDraw7* CDisplay::GetDirectDraw()
{
    Helpers::CLogBlock block("CDisplay::GetDirectDraw", 0);
    return m_directDraw;
}

// FUNCTION: INKBALL 0x01006b5e
IDirectDrawSurface7* CDisplay::GetFrontBuffer()
{
    Helpers::CLogBlock block("CDisplay::GetFrontBuffer", 0);
    return m_frontBuffer;
}

// FUNCTION: INKBALL 0x01006b8c
IDirectDrawSurface7* CDisplay::GetBackBuffer()
{
    Helpers::CLogBlock block("CDisplay::GetBackBuffer", 0);
    return m_backBuffer;
}

// FUNCTION: INKBALL 0x01006bba
IDirectDrawSurface7* CDisplay::GetInkBuffer()
{
    Helpers::CLogBlock block("CDisplay::GetInkBuffer", 0);
    return m_inkBuffer;
}

// FUNCTION: INKBALL 0x01006be8
IDirectDrawSurface7* CDisplay::GetBoardBuffer()
{
    Helpers::CLogBlock block("CDisplay::GetBoardBuffer", 0);
    return m_boardBuffer;
}

// FUNCTION: INKBALL 0x01006c16
CBitmapRects::CBitmapRects()
{
    Helpers::CLogBlock block("CBitmapRects::CBitmapRects", 0);
    m_bitmapRects[0].left = 1;
    m_bitmapRects[0].right = 33;
    m_bitmapRects[0].top = 1;
    m_bitmapRects[0].bottom = 33;
    m_bitmapRects[1].left = 1;
    m_bitmapRects[1].right = 33;
    m_bitmapRects[1].top = 34;
    m_bitmapRects[1].bottom = 66;
    m_bitmapRects[2].left = 1;
    m_bitmapRects[2].right = 25;
    m_bitmapRects[2].top = 157;
    m_bitmapRects[2].bottom = 181;
    m_bitmapRects[3].left = 1;
    m_bitmapRects[3].right = 25;
    m_bitmapRects[3].top = 181;
    m_bitmapRects[3].bottom = 205;
    m_bitmapRects[4].left = 1;
    m_bitmapRects[4].right = 25;
    m_bitmapRects[4].top = 205;
    m_bitmapRects[4].bottom = 229;
    m_bitmapRects[5].left = 1;
    m_bitmapRects[5].right = 25;
    m_bitmapRects[5].top = 229;
    m_bitmapRects[5].bottom = 253;
    m_bitmapRects[6].left = 1;
    m_bitmapRects[6].right = 25;
    m_bitmapRects[6].top = 253;
    m_bitmapRects[6].bottom = 277;
    m_bitmapRects[7].left = 1;
    m_bitmapRects[7].right = 25;
    m_bitmapRects[7].top = 375;
    m_bitmapRects[7].bottom = 399;
    m_bitmapRects[8].left = 25;
    m_bitmapRects[8].right = 49;
    m_bitmapRects[8].top = 375;
    m_bitmapRects[8].bottom = 399;
    m_bitmapRects[9].left = 49;
    m_bitmapRects[9].right = 73;
    m_bitmapRects[9].top = 375;
    m_bitmapRects[9].bottom = 399;
    m_bitmapRects[10].left = 73;
    m_bitmapRects[10].right = 97;
    m_bitmapRects[10].top = 375;
    m_bitmapRects[10].bottom = 399;
    m_bitmapRects[11].left = 97;
    m_bitmapRects[11].right = 121;
    m_bitmapRects[11].top = 375;
    m_bitmapRects[11].bottom = 399;
    m_bitmapRects[12].left = 1;
    m_bitmapRects[12].right = 19;
    m_bitmapRects[12].top = 67;
    m_bitmapRects[12].bottom = 85;
    m_bitmapRects[13].left = 1;
    m_bitmapRects[13].right = 19;
    m_bitmapRects[13].top = 85;
    m_bitmapRects[13].bottom = 103;
    m_bitmapRects[14].left = 1;
    m_bitmapRects[14].right = 19;
    m_bitmapRects[14].top = 103;
    m_bitmapRects[14].bottom = 121;
    m_bitmapRects[15].left = 1;
    m_bitmapRects[15].right = 19;
    m_bitmapRects[15].top = 121;
    m_bitmapRects[15].bottom = 139;
    m_bitmapRects[16].left = 1;
    m_bitmapRects[16].right = 19;
    m_bitmapRects[16].top = 139;
    m_bitmapRects[16].bottom = 157;
    m_bitmapRects[17].left = 34;
    m_bitmapRects[17].right = 66;
    m_bitmapRects[17].top = 1;
    m_bitmapRects[17].bottom = 33;
    m_bitmapRects[18].left = 66;
    m_bitmapRects[18].right = 98;
    m_bitmapRects[18].top = 1;
    m_bitmapRects[18].bottom = 33;
    m_bitmapRects[19].left = 34;
    m_bitmapRects[19].right = 66;
    m_bitmapRects[19].top = 33;
    m_bitmapRects[19].bottom = 65;
    m_bitmapRects[20].left = 66;
    m_bitmapRects[20].right = 98;
    m_bitmapRects[20].top = 33;
    m_bitmapRects[20].bottom = 65;
    m_bitmapRects[21].left = 34;
    m_bitmapRects[21].right = 66;
    m_bitmapRects[21].top = 66;
    m_bitmapRects[21].bottom = 98;
    m_bitmapRects[22].left = 66;
    m_bitmapRects[22].right = 98;
    m_bitmapRects[22].top = 66;
    m_bitmapRects[22].bottom = 98;
    m_bitmapRects[23].left = 34;
    m_bitmapRects[23].right = 66;
    m_bitmapRects[23].top = 98;
    m_bitmapRects[23].bottom = 130;
    m_bitmapRects[24].left = 66;
    m_bitmapRects[24].right = 98;
    m_bitmapRects[24].top = 98;
    m_bitmapRects[24].bottom = 130;
    m_bitmapRects[25].left = 34;
    m_bitmapRects[25].right = 66;
    m_bitmapRects[25].top = 131;
    m_bitmapRects[25].bottom = 163;
    m_bitmapRects[26].left = 66;
    m_bitmapRects[26].right = 98;
    m_bitmapRects[26].top = 131;
    m_bitmapRects[26].bottom = 163;
    m_bitmapRects[27].left = 34;
    m_bitmapRects[27].right = 66;
    m_bitmapRects[27].top = 163;
    m_bitmapRects[27].bottom = 195;
    m_bitmapRects[28].left = 66;
    m_bitmapRects[28].right = 98;
    m_bitmapRects[28].top = 163;
    m_bitmapRects[28].bottom = 195;
    m_bitmapRects[29].left = 34;
    m_bitmapRects[29].right = 66;
    m_bitmapRects[29].top = 196;
    m_bitmapRects[29].bottom = 228;
    m_bitmapRects[30].left = 66;
    m_bitmapRects[30].right = 98;
    m_bitmapRects[30].top = 196;
    m_bitmapRects[30].bottom = 228;
    m_bitmapRects[31].left = 34;
    m_bitmapRects[31].right = 66;
    m_bitmapRects[31].top = 228;
    m_bitmapRects[31].bottom = 260;
    m_bitmapRects[32].left = 66;
    m_bitmapRects[32].right = 98;
    m_bitmapRects[32].top = 228;
    m_bitmapRects[32].bottom = 260;
    m_bitmapRects[33].left = 34;
    m_bitmapRects[33].right = 66;
    m_bitmapRects[33].top = 261;
    m_bitmapRects[33].bottom = 293;
    m_bitmapRects[34].left = 66;
    m_bitmapRects[34].right = 98;
    m_bitmapRects[34].top = 261;
    m_bitmapRects[34].bottom = 293;
    m_bitmapRects[35].left = 34;
    m_bitmapRects[35].right = 66;
    m_bitmapRects[35].top = 293;
    m_bitmapRects[35].bottom = 325;
    m_bitmapRects[36].left = 66;
    m_bitmapRects[36].right = 98;
    m_bitmapRects[36].top = 293;
    m_bitmapRects[36].bottom = 325;
    m_bitmapRects[37].left = 99;
    m_bitmapRects[37].right = 131;
    m_bitmapRects[37].top = 1;
    m_bitmapRects[37].bottom = 33;
    m_bitmapRects[38].left = 99;
    m_bitmapRects[38].right = 131;
    m_bitmapRects[38].top = 34;
    m_bitmapRects[38].bottom = 66;
    m_bitmapRects[39].left = 99;
    m_bitmapRects[39].right = 131;
    m_bitmapRects[39].top = 67;
    m_bitmapRects[39].bottom = 99;
    m_bitmapRects[40].left = 99;
    m_bitmapRects[40].right = 131;
    m_bitmapRects[40].top = 100;
    m_bitmapRects[40].bottom = 132;
    m_bitmapRects[41].left = 99;
    m_bitmapRects[41].right = 131;
    m_bitmapRects[41].top = 133;
    m_bitmapRects[41].bottom = 165;
    m_bitmapRects[42].left = 99;
    m_bitmapRects[42].right = 131;
    m_bitmapRects[42].top = 166;
    m_bitmapRects[42].bottom = 198;
    m_bitmapRects[43].left = 99;
    m_bitmapRects[43].right = 131;
    m_bitmapRects[43].top = 199;
    m_bitmapRects[43].bottom = 231;
    m_bitmapRects[44].left = 99;
    m_bitmapRects[44].right = 131;
    m_bitmapRects[44].top = 232;
    m_bitmapRects[44].bottom = 264;
    m_bitmapRects[45].left = 99;
    m_bitmapRects[45].right = 131;
    m_bitmapRects[45].top = 265;
    m_bitmapRects[45].bottom = 297;
    m_bitmapRects[46].left = 99;
    m_bitmapRects[46].right = 131;
    m_bitmapRects[46].top = 298;
    m_bitmapRects[46].bottom = 330;
    m_bitmapRects[47].left = 132;
    m_bitmapRects[47].right = 164;
    m_bitmapRects[47].top = 166;
    m_bitmapRects[47].bottom = 198;
    m_bitmapRects[48].left = 132;
    m_bitmapRects[48].right = 164;
    m_bitmapRects[48].top = 199;
    m_bitmapRects[48].bottom = 231;
    m_bitmapRects[49].left = 132;
    m_bitmapRects[49].right = 164;
    m_bitmapRects[49].top = 232;
    m_bitmapRects[49].bottom = 264;
    m_bitmapRects[50].left = 132;
    m_bitmapRects[50].right = 164;
    m_bitmapRects[50].top = 265;
    m_bitmapRects[50].bottom = 297;
    m_bitmapRects[51].left = 132;
    m_bitmapRects[51].right = 164;
    m_bitmapRects[51].top = 298;
    m_bitmapRects[51].bottom = 330;
    m_bitmapRects[52].left = 165;
    m_bitmapRects[52].right = 197;
    m_bitmapRects[52].top = 1;
    m_bitmapRects[52].bottom = 33;
    m_bitmapRects[53].left = 165;
    m_bitmapRects[53].right = 197;
    m_bitmapRects[53].top = 34;
    m_bitmapRects[53].bottom = 66;
    m_bitmapRects[54].left = 165;
    m_bitmapRects[54].right = 197;
    m_bitmapRects[54].top = 67;
    m_bitmapRects[54].bottom = 99;
    m_bitmapRects[55].left = 165;
    m_bitmapRects[55].right = 197;
    m_bitmapRects[55].top = 100;
    m_bitmapRects[55].bottom = 132;
    m_bitmapRects[56].left = 165;
    m_bitmapRects[56].right = 197;
    m_bitmapRects[56].top = 133;
    m_bitmapRects[56].bottom = 165;
    m_bitmapRects[57].left = 165;
    m_bitmapRects[57].right = 197;
    m_bitmapRects[57].top = 166;
    m_bitmapRects[57].bottom = 198;
    m_bitmapRects[58].left = 165;
    m_bitmapRects[58].right = 197;
    m_bitmapRects[58].top = 199;
    m_bitmapRects[58].bottom = 231;
    m_bitmapRects[59].left = 165;
    m_bitmapRects[59].right = 197;
    m_bitmapRects[59].top = 232;
    m_bitmapRects[59].bottom = 264;
    m_bitmapRects[60].left = 165;
    m_bitmapRects[60].right = 197;
    m_bitmapRects[60].top = 265;
    m_bitmapRects[60].bottom = 297;
    m_bitmapRects[61].left = 165;
    m_bitmapRects[61].right = 197;
    m_bitmapRects[61].top = 298;
    m_bitmapRects[61].bottom = 330;
    m_bitmapRects[62].left = 132;
    m_bitmapRects[62].right = 164;
    m_bitmapRects[62].top = 1;
    m_bitmapRects[62].bottom = 33;
    m_bitmapRects[63].left = 132;
    m_bitmapRects[63].right = 164;
    m_bitmapRects[63].top = 34;
    m_bitmapRects[63].bottom = 66;
    m_bitmapRects[64].left = 132;
    m_bitmapRects[64].right = 164;
    m_bitmapRects[64].top = 67;
    m_bitmapRects[64].bottom = 99;
    m_bitmapRects[65].left = 132;
    m_bitmapRects[65].right = 164;
    m_bitmapRects[65].top = 100;
    m_bitmapRects[65].bottom = 132;
    m_bitmapRects[66].left = 132;
    m_bitmapRects[66].right = 164;
    m_bitmapRects[66].top = 133;
    m_bitmapRects[66].bottom = 165;
    m_bitmapRects[68].left = 231;
    m_bitmapRects[68].right = 263;
    m_bitmapRects[68].top = 199;
    m_bitmapRects[68].bottom = 231;
    m_bitmapRects[69].left = 231;
    m_bitmapRects[69].right = 263;
    m_bitmapRects[69].top = 232;
    m_bitmapRects[69].bottom = 264;
    m_bitmapRects[70].left = 231;
    m_bitmapRects[70].right = 263;
    m_bitmapRects[70].top = 265;
    m_bitmapRects[70].bottom = 297;
    m_bitmapRects[71].left = 231;
    m_bitmapRects[71].right = 263;
    m_bitmapRects[71].top = 298;
    m_bitmapRects[71].bottom = 330;
    m_bitmapRects[73].left = 198;
    m_bitmapRects[73].right = 230;
    m_bitmapRects[73].top = 199;
    m_bitmapRects[73].bottom = 231;
    m_bitmapRects[74].left = 198;
    m_bitmapRects[74].right = 230;
    m_bitmapRects[74].top = 232;
    m_bitmapRects[74].bottom = 264;
    m_bitmapRects[75].left = 198;
    m_bitmapRects[75].right = 230;
    m_bitmapRects[75].top = 265;
    m_bitmapRects[75].bottom = 297;
    m_bitmapRects[76].left = 198;
    m_bitmapRects[76].right = 230;
    m_bitmapRects[76].top = 298;
    m_bitmapRects[76].bottom = 330;
    m_bitmapRects[77].left = 198;
    m_bitmapRects[77].right = 230;
    m_bitmapRects[77].top = 1;
    m_bitmapRects[77].bottom = 33;
    m_bitmapRects[78].left = 198;
    m_bitmapRects[78].right = 230;
    m_bitmapRects[78].top = 34;
    m_bitmapRects[78].bottom = 66;
    m_bitmapRects[79].left = 198;
    m_bitmapRects[79].right = 230;
    m_bitmapRects[79].top = 67;
    m_bitmapRects[79].bottom = 99;
    m_bitmapRects[80].left = 198;
    m_bitmapRects[80].right = 230;
    m_bitmapRects[80].top = 100;
    m_bitmapRects[80].bottom = 132;
    m_bitmapRects[81].left = 198;
    m_bitmapRects[81].right = 230;
    m_bitmapRects[81].top = 133;
    m_bitmapRects[81].bottom = 165;
    m_bitmapRects[82].left = 231;
    m_bitmapRects[82].right = 263;
    m_bitmapRects[82].top = 1;
    m_bitmapRects[82].bottom = 33;
    m_bitmapRects[83].left = 231;
    m_bitmapRects[83].right = 263;
    m_bitmapRects[83].top = 34;
    m_bitmapRects[83].bottom = 66;
    m_bitmapRects[84].left = 231;
    m_bitmapRects[84].right = 263;
    m_bitmapRects[84].top = 67;
    m_bitmapRects[84].bottom = 99;
    m_bitmapRects[85].left = 231;
    m_bitmapRects[85].right = 263;
    m_bitmapRects[85].top = 100;
    m_bitmapRects[85].bottom = 132;
    m_bitmapRects[86].left = 231;
    m_bitmapRects[86].right = 263;
    m_bitmapRects[86].top = 133;
    m_bitmapRects[86].bottom = 165;
    m_bitmapRects[87].left = 264;
    m_bitmapRects[87].right = 296;
    m_bitmapRects[87].top = 1;
    m_bitmapRects[87].bottom = 33;
    m_bitmapRects[88].left = 264;
    m_bitmapRects[88].right = 296;
    m_bitmapRects[88].top = 34;
    m_bitmapRects[88].bottom = 66;
    m_bitmapRects[89].left = 264;
    m_bitmapRects[89].right = 296;
    m_bitmapRects[89].top = 67;
    m_bitmapRects[89].bottom = 99;
    m_bitmapRects[90].left = 264;
    m_bitmapRects[90].right = 296;
    m_bitmapRects[90].top = 100;
    m_bitmapRects[90].bottom = 132;
    m_bitmapRects[91].left = 264;
    m_bitmapRects[91].right = 296;
    m_bitmapRects[91].top = 133;
    m_bitmapRects[91].bottom = 165;
    m_bitmapRects[92].left = 297;
    m_bitmapRects[92].right = 329;
    m_bitmapRects[92].top = 1;
    m_bitmapRects[92].bottom = 33;
    m_bitmapRects[93].left = 297;
    m_bitmapRects[93].right = 329;
    m_bitmapRects[93].top = 34;
    m_bitmapRects[93].bottom = 66;
    m_bitmapRects[94].left = 297;
    m_bitmapRects[94].right = 329;
    m_bitmapRects[94].top = 67;
    m_bitmapRects[94].bottom = 99;
    m_bitmapRects[95].left = 297;
    m_bitmapRects[95].right = 329;
    m_bitmapRects[95].top = 100;
    m_bitmapRects[95].bottom = 132;
    m_bitmapRects[96].left = 297;
    m_bitmapRects[96].right = 329;
    m_bitmapRects[96].top = 133;
    m_bitmapRects[96].bottom = 165;
    m_bitmapRects[97].left = 330;
    m_bitmapRects[97].right = 362;
    m_bitmapRects[97].top = 1;
    m_bitmapRects[97].bottom = 33;
    m_bitmapRects[98].left = 330;
    m_bitmapRects[98].right = 362;
    m_bitmapRects[98].top = 34;
    m_bitmapRects[98].bottom = 66;
    m_bitmapRects[99].left = 330;
    m_bitmapRects[99].right = 362;
    m_bitmapRects[99].top = 67;
    m_bitmapRects[99].bottom = 99;
    m_bitmapRects[100].left = 330;
    m_bitmapRects[100].right = 362;
    m_bitmapRects[100].top = 100;
    m_bitmapRects[100].bottom = 132;
    m_bitmapRects[101].left = 330;
    m_bitmapRects[101].right = 362;
    m_bitmapRects[101].top = 133;
    m_bitmapRects[101].bottom = 165;
    m_bitmapRects[102].left = 198;
    m_bitmapRects[102].right = 230;
    m_bitmapRects[102].top = 166;
    m_bitmapRects[102].bottom = 198;
    m_bitmapRects[103].left = 231;
    m_bitmapRects[103].right = 263;
    m_bitmapRects[103].top = 166;
    m_bitmapRects[103].bottom = 198;
    m_bitmapRects[104].left = 348;
    m_bitmapRects[104].right = 380;
    m_bitmapRects[104].top = 355;
    m_bitmapRects[104].bottom = 387;
    m_bitmapRects[105].left = 348;
    m_bitmapRects[105].right = 380;
    m_bitmapRects[105].top = 322;
    m_bitmapRects[105].bottom = 354;
    m_bitmapRects[106].left = 264;
    m_bitmapRects[106].right = 368;
    m_bitmapRects[106].top = 236;
    m_bitmapRects[106].bottom = 278;
    m_bitmapRects[107].left = 1;
    m_bitmapRects[107].right = 342;
    m_bitmapRects[107].top = 332;
    m_bitmapRects[107].bottom = 374;
    m_bitmapRects[108].left = 264;
    m_bitmapRects[108].right = 306;
    m_bitmapRects[108].top = 279;
    m_bitmapRects[108].bottom = 321;
    m_bitmapRects[109].left = 306;
    m_bitmapRects[109].right = 364;
    m_bitmapRects[109].top = 279;
    m_bitmapRects[109].bottom = 321;
    m_bitmapRects[110].left = 264;
    m_bitmapRects[110].right = 273;
    m_bitmapRects[110].top = 176;
    m_bitmapRects[110].bottom = 195;
    m_bitmapRects[111].left = 273;
    m_bitmapRects[111].right = 282;
    m_bitmapRects[111].top = 176;
    m_bitmapRects[111].bottom = 195;
    m_bitmapRects[112].left = 282;
    m_bitmapRects[112].right = 291;
    m_bitmapRects[112].top = 176;
    m_bitmapRects[112].bottom = 195;
    m_bitmapRects[113].left = 291;
    m_bitmapRects[113].right = 300;
    m_bitmapRects[113].top = 176;
    m_bitmapRects[113].bottom = 195;
    m_bitmapRects[114].left = 300;
    m_bitmapRects[114].right = 309;
    m_bitmapRects[114].top = 176;
    m_bitmapRects[114].bottom = 195;
    m_bitmapRects[115].left = 309;
    m_bitmapRects[115].right = 318;
    m_bitmapRects[115].top = 176;
    m_bitmapRects[115].bottom = 195;
    m_bitmapRects[116].left = 318;
    m_bitmapRects[116].right = 327;
    m_bitmapRects[116].top = 176;
    m_bitmapRects[116].bottom = 195;
    m_bitmapRects[117].left = 327;
    m_bitmapRects[117].right = 336;
    m_bitmapRects[117].top = 176;
    m_bitmapRects[117].bottom = 195;
    m_bitmapRects[118].left = 336;
    m_bitmapRects[118].right = 345;
    m_bitmapRects[118].top = 176;
    m_bitmapRects[118].bottom = 195;
    m_bitmapRects[119].left = 345;
    m_bitmapRects[119].right = 354;
    m_bitmapRects[119].top = 176;
    m_bitmapRects[119].bottom = 195;
    m_bitmapRects[120].left = 354;
    m_bitmapRects[120].right = 363;
    m_bitmapRects[120].top = 176;
    m_bitmapRects[120].bottom = 195;
    m_bitmapRects[121].left = 363;
    m_bitmapRects[121].right = 372;
    m_bitmapRects[121].top = 176;
    m_bitmapRects[121].bottom = 195;
    m_bitmapRects[122].left = 264;
    m_bitmapRects[122].right = 273;
    m_bitmapRects[122].top = 196;
    m_bitmapRects[122].bottom = 215;
    m_bitmapRects[123].left = 273;
    m_bitmapRects[123].right = 282;
    m_bitmapRects[123].top = 196;
    m_bitmapRects[123].bottom = 215;
    m_bitmapRects[124].left = 282;
    m_bitmapRects[124].right = 291;
    m_bitmapRects[124].top = 196;
    m_bitmapRects[124].bottom = 215;
    m_bitmapRects[125].left = 291;
    m_bitmapRects[125].right = 300;
    m_bitmapRects[125].top = 196;
    m_bitmapRects[125].bottom = 215;
    m_bitmapRects[126].left = 300;
    m_bitmapRects[126].right = 309;
    m_bitmapRects[126].top = 196;
    m_bitmapRects[126].bottom = 215;
    m_bitmapRects[127].left = 309;
    m_bitmapRects[127].right = 318;
    m_bitmapRects[127].top = 196;
    m_bitmapRects[127].bottom = 215;
    m_bitmapRects[128].left = 318;
    m_bitmapRects[128].right = 327;
    m_bitmapRects[128].top = 196;
    m_bitmapRects[128].bottom = 215;
    m_bitmapRects[129].left = 327;
    m_bitmapRects[129].right = 336;
    m_bitmapRects[129].top = 196;
    m_bitmapRects[129].bottom = 215;
    m_bitmapRects[130].left = 336;
    m_bitmapRects[130].right = 345;
    m_bitmapRects[130].top = 196;
    m_bitmapRects[130].bottom = 215;
    m_bitmapRects[131].left = 345;
    m_bitmapRects[131].right = 354;
    m_bitmapRects[131].top = 196;
    m_bitmapRects[131].bottom = 215;
    m_bitmapRects[132].left = 354;
    m_bitmapRects[132].right = 363;
    m_bitmapRects[132].top = 196;
    m_bitmapRects[132].bottom = 215;
    m_bitmapRects[133].left = 363;
    m_bitmapRects[133].right = 372;
    m_bitmapRects[133].top = 196;
    m_bitmapRects[133].bottom = 215;
    m_bitmapRects[134].left = 273;
    m_bitmapRects[134].right = 282;
    m_bitmapRects[134].top = 166;
    m_bitmapRects[134].bottom = 175;
    m_bitmapRects[135].left = 282;
    m_bitmapRects[135].right = 291;
    m_bitmapRects[135].top = 166;
    m_bitmapRects[135].bottom = 175;
    m_bitmapRects[136].left = 291;
    m_bitmapRects[136].right = 300;
    m_bitmapRects[136].top = 166;
    m_bitmapRects[136].bottom = 175;
    m_bitmapRects[137].left = 300;
    m_bitmapRects[137].right = 309;
    m_bitmapRects[137].top = 166;
    m_bitmapRects[137].bottom = 175;
    m_bitmapRects[138].left = 309;
    m_bitmapRects[138].right = 318;
    m_bitmapRects[138].top = 166;
    m_bitmapRects[138].bottom = 175;
    m_bitmapRects[139].left = 318;
    m_bitmapRects[139].right = 327;
    m_bitmapRects[139].top = 166;
    m_bitmapRects[139].bottom = 175;
    m_bitmapRects[140].left = 327;
    m_bitmapRects[140].right = 336;
    m_bitmapRects[140].top = 166;
    m_bitmapRects[140].bottom = 175;
    m_bitmapRects[141].left = 336;
    m_bitmapRects[141].right = 345;
    m_bitmapRects[141].top = 166;
    m_bitmapRects[141].bottom = 175;
    m_bitmapRects[142].left = 345;
    m_bitmapRects[142].right = 354;
    m_bitmapRects[142].top = 166;
    m_bitmapRects[142].bottom = 175;
    m_bitmapRects[143].left = 354;
    m_bitmapRects[143].right = 363;
    m_bitmapRects[143].top = 166;
    m_bitmapRects[143].bottom = 175;
    m_bitmapRects[144].left = 363;
    m_bitmapRects[144].right = 372;
    m_bitmapRects[144].top = 166;
    m_bitmapRects[144].bottom = 175;
    m_bitmapRects[145].left = 264;
    m_bitmapRects[145].right = 273;
    m_bitmapRects[145].top = 216;
    m_bitmapRects[145].bottom = 235;
    m_bitmapRects[146].left = 273;
    m_bitmapRects[146].right = 282;
    m_bitmapRects[146].top = 216;
    m_bitmapRects[146].bottom = 235;
    m_bitmapRects[147].left = 282;
    m_bitmapRects[147].right = 291;
    m_bitmapRects[147].top = 216;
    m_bitmapRects[147].bottom = 235;
    m_bitmapRects[148].left = 291;
    m_bitmapRects[148].right = 300;
    m_bitmapRects[148].top = 216;
    m_bitmapRects[148].bottom = 235;
    m_bitmapRects[149].left = 300;
    m_bitmapRects[149].right = 309;
    m_bitmapRects[149].top = 216;
    m_bitmapRects[149].bottom = 235;
    m_bitmapRects[150].left = 309;
    m_bitmapRects[150].right = 318;
    m_bitmapRects[150].top = 216;
    m_bitmapRects[150].bottom = 235;
    m_bitmapRects[151].left = 318;
    m_bitmapRects[151].right = 327;
    m_bitmapRects[151].top = 216;
    m_bitmapRects[151].bottom = 235;
    m_bitmapRects[152].left = 327;
    m_bitmapRects[152].right = 336;
    m_bitmapRects[152].top = 216;
    m_bitmapRects[152].bottom = 235;
    m_bitmapRects[153].left = 336;
    m_bitmapRects[153].right = 345;
    m_bitmapRects[153].top = 216;
    m_bitmapRects[153].bottom = 235;
    m_bitmapRects[154].left = 345;
    m_bitmapRects[154].right = 354;
    m_bitmapRects[154].top = 216;
    m_bitmapRects[154].bottom = 235;
    m_bitmapRects[155].left = 354;
    m_bitmapRects[155].right = 363;
    m_bitmapRects[155].top = 216;
    m_bitmapRects[155].bottom = 235;
    m_bitmapRects[156].left = 363;
    m_bitmapRects[156].right = 372;
    m_bitmapRects[156].top = 216;
    m_bitmapRects[156].bottom = 235;
    m_bitmapRects[157].left = 370;
    m_bitmapRects[157].right = 379;
    m_bitmapRects[157].top = 216;
    m_bitmapRects[157].bottom = 235;
    m_bitmapRects[158].left = 372;
    m_bitmapRects[158].right = 381;
    m_bitmapRects[158].top = 216;
    m_bitmapRects[158].bottom = 235;
}

// FUNCTION: INKBALL 0x01007fd7
CBoardTile* CGameBoard::GetTileByIndices(int column, int row)
{
    Helpers::CLogBlock block("CGameBoard::GetTileByIndices", 0);
    return m_tiles[column + row * m_gridColumns];
}

// FUNCTION: INKBALL 0x01008018
tagRECT* CGameBoard::GetPlayingAreaRect()
{
    Helpers::CLogBlock block("CGameBoard::GetPlayingAreaRect", 0);
    return &m_playingAreaRect;
}

// FUNCTION: INKBALL 0x010080b9
long CGameBoard::Init()
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::Init", &result);
    result = m_ink->Init();
    return result;
}

// FUNCTION: INKBALL 0x01008109
void CGameBoard::AddDisplayUpdateRect(tagRECT* rect)
{
    Helpers::CLogBlock block("CGameBoard::AddDisplayUpdateRect", 0);
    if (static_cast<unsigned int>(m_updateRectCount) < 289)
    {
        m_updateRects[m_updateRectCount].left = rect->left;
        m_updateRects[m_updateRectCount].right = rect->right;
        m_updateRects[m_updateRectCount].top = rect->top;
        m_updateRects[m_updateRectCount].bottom = rect->bottom;
        ++m_updateRectCount;
    }
}

// FUNCTION: INKBALL 0x01008192
void CGameBoard::AddGameObjectToUpdateList(CGameObject* object)
{
    Helpers::CLogBlock block("CGameBoard::AddGameObjectToUpdateList", 0);
    if (m_updateObjectCount < 300)
        m_updateObjects[m_updateObjectCount++] = object;
}

// FUNCTION: INKBALL 0x010081cf
void CGameBoard::AddBallToUpdateList(CBall* ball)
{
    Helpers::CLogBlock block("CGameBoard::AddBallToUpdateList", 0);
    if (m_updateBallCount < 64)
    {
        m_updateBalls[m_updateBallCount] = ball;
        ++m_updateBallCount;
    }
}

// FUNCTION: INKBALL 0x01008213
void CGameBoard::AddRLColoredWallToList(CBoardTileRLColored* wall)
{
    Helpers::CLogBlock block("CGameBoard::AddRLColoredWallToList", 0);
    if (m_rlColoredWallCount < 289)
    {
        m_rlColoredWalls[m_rlColoredWallCount] = wall;
        ++m_rlColoredWallCount;
    }
}

// FUNCTION: INKBALL 0x0100825a
void CGameBoard::SetTile(CBoardTile* tile)
{
    Helpers::CLogBlock block("CGameBoard::SetTile", 0);
    int index = tile->m_column + tile->m_row * m_gridColumns;
    if (index < 289)
        m_tiles[index] = tile;
    if (m_boardSize == 1)
    {
        g_pDisplay->BltToBoard(static_cast<unsigned long>(tile->m_x), static_cast<unsigned long>(tile->m_y),
                               g_pGamePiecesSurface, tile->m_bitmapRect);
    }
    else
    {
        tagRECT rect;
        tile->GetBoundingRect(&rect);
        g_pDisplay->GetBoardBuffer()->Blt(&rect, g_pGamePiecesSurface->GetDDrawSurface(), tile->m_bitmapRect, 0, 0);
    }
}

// FUNCTION: INKBALL 0x0100831a
CBoardTile* CGameBoard::GetTile(int x, int y)
{
    Helpers::CLogBlock block("CGameBoard::GetTile", 0);
    int index = (x - m_tileOriginX) / m_tileSize + m_gridColumns * ((y - m_tileOriginY) / m_tileSize);
    return m_tiles[index];
}

// FUNCTION: INKBALL 0x01008379
long CGameBoard::BltBall(CBall* ball, IDirectDrawSurface7* surface)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::BltBall", &result);
    tagRECT rect;
    ball->GetBoundingRect(&rect);
    result = surface->Blt(&rect, g_pGamePiecesSurface->GetDDrawSurface(), ball->m_bitmapRect, kDdbltKeySrc, 0);
    return result;
}

// FUNCTION: INKBALL 0x010083ef
long CGameBoard::Shadowize(int colStart, int colEnd, int rowStart, int rowEnd)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::Shadowize", &result);
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    if (rowStart < rowEnd)
    {
        int row = rowStart;
        while (colStart >= colEnd)
        {
            ++row;
            if (row >= rowEnd)
                return 0;
        }
        CBoardTile* tile = m_tiles[colStart + row * m_gridColumns];
        tagRECT rect;
        tile->GetBoundingRect(&rect);
        if (m_boardSize == 1)
        {
            result =
                g_pDisplay->BltToBoard(static_cast<unsigned long>(tile->m_x), static_cast<unsigned long>(tile->m_y),
                                       g_pGamePiecesSurface, tile->m_bitmapRect);
            if (result < 0)
                return result;
        }
        else
        {
            tagRECT rect2;
            tile->GetBoundingRect(&rect2);
            result = g_pDisplay->GetBoardBuffer()->Blt(&rect2, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       tile->m_bitmapRect, 0, 0);
            if (result < 0)
                return result;
        }
    }
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x01008507
void CGameBoard::ToggleRLWalls(BOARD_COLOR color)
{
    Helpers::CLogBlock block("CGameBoard::ToggleRLWalls", 0);
    for (int i = 0; i < m_rlColoredWallCount; ++i)
    {
        CBoardTileRLColored* wall = m_rlColoredWalls[i];
        if (wall->m_boardColor == color)
            wall->ToggleState();
    }
}

// FUNCTION: INKBALL 0x0100856c
void CGameBoard::AddBall(CBall* ball)
{
    Helpers::CLogBlock block("CGameBoard::AddBall", 0);
    if (m_numBalls < 64)
    {
        ball->m_ballIndex = m_numBalls;
        m_balls[m_numBalls] = ball;
        ++m_numBalls;
        ++m_ballsRemaining;
    }
}

// FUNCTION: INKBALL 0x010085be
int CGameBoard::NumBallsOnBoard()
{
    Helpers::CLogBlock block("CGameBoard::NumBallsOnBoard", 0);
    return m_numBalls;
}

// FUNCTION: INKBALL 0x010085ef
CBall* CGameBoard::GetBall(int index)
{
    Helpers::CLogBlock block("CGameBoard::GetBall", 0);
    return m_balls[index];
}

// FUNCTION: INKBALL 0x01008626
tagRECT* CGameBoard::GetBitmapRect(BITMAP_RECT type)
{
    Helpers::CLogBlock block("CGameBoard::GetBitmapRect", 0);
    return g_CBitmapRects.GetBitmapRect(type);
}

// FUNCTION: INKBALL 0x0100866f
int CGameBoard::BallOnTile(CBoardTile* tile)
{
    Helpers::CLogBlock block("CGameBoard::BallOnTile", 0);
    tagRECT tileRect;
    tile->GetBoundingRect(&tileRect);
    tagRECT ballRect;
    if (0 < m_numBalls)
    {
        for (int i = 0; i < m_numBalls; ++i)
        {
            CBall* ball = m_balls[i];
            if (ball->m_active)
            {
                ball->GetBoundingRect(&ballRect);
                if (RectIntersectsRect(&ballRect, &tileRect))
                    return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: INKBALL 0x010086fd
BOOL CGameBoard::PointIntersectsWithTile(const tagPOINT& point, const CBall* ball, int deflect)
{
    Helpers::CLogBlock block("CGameBoard::PointIntersectsWithTile", 0);
    CBoardTile* tile = GetTile(point.x, point.y);
    if (!tile->CareAboutCollisions(ball, &point))
        return 0;
    TILE_CARE_COLLIDE care = tile->CareAboutCollisions(ball, &point);
    BOOL result = 1;
    if (care == static_cast<TILE_CARE_COLLIDE>(1))
    {
        if (deflect != 0)
            result = 0;
    }
    return result;
}

// FUNCTION: INKBALL 0x01008783
int CGameBoard::GetRandomNumber(int max)
{
    Helpers::CLogBlock block("CGameBoard::GetRandomNumber", 0);
    return rand() % max;
}

// FUNCTION: INKBALL 0x010087ba
long CGameBoard::DisplayFrame(int fullFrame, int forceDraw)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::DisplayFrame", &result);
    int i;
    if (BoardIsActive() || forceDraw)
    {
        g_pDisplay->Blt(m_ballManager->m_screenX, m_ballManager->m_screenY, g_pBallManagerSurface, 0);
        g_pDisplay->Blt(m_scoreManager->m_screenX, m_scoreManager->m_screenY, g_pScoreManagerSurface, 0);
        g_pDisplay->Blt(m_tileManager->m_screenX, m_tileManager->m_screenY, g_pTileManagerSurface, 0);
        g_pDisplay->Blt(m_timeManager->m_screenX, m_timeManager->m_screenY, g_pTimeManagerSurface, 0);
        tagRECT rect;
        if (m_ink->GetInkUpdateRect(&rect))
            AddDisplayUpdateRect(&rect);
        result = g_pDisplay->BltInk(GetPlayingAreaRect());
        if (result < 0)
            return result;
        tagRECT ballRect;
        for (i = 0; i < m_numBalls; ++i)
        {
            CBall* ball = m_balls[i];
            if (ball->m_active)
            {
                result = BltBall(ball, g_pDisplay->GetBackBuffer());
                if (result < 0)
                    return result;
                if (!fullFrame)
                {
                    ball->GetMovementRect(&ballRect);
                    AddDisplayUpdateRect(&ballRect);
                }
            }
            else if (ball->m_needsRedraw)
            {
                ball->GetMovementRect(&ballRect);
                ball->m_needsRedraw = 0;
                AddDisplayUpdateRect(&ballRect);
            }
        }
        if (!fullFrame)
        {
            for (i = 0; i < m_updateRectCount; ++i)
            {
                result = g_pDisplay->Present(&m_updateRects[i]);
                if (result < 0)
                    return result;
            }
        }
        else
        {
            result = g_pDisplay->Present(0);
            if (result < 0)
                return result;
        }
    }
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x010089cd
int CGameBoard::IsRemoteSession()
{
    return GetSystemMetrics(SM_REMOTESESSION);
}

// FUNCTION: INKBALL 0x010089de
long CGameBoard::InitDirectDraw()
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::InitDirectDraw", &result);
    DDCOLORKEY key;
    try
    {
        g_pDisplay = new CDisplay();
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xF, &g_wppGuidBoard);
        result = E_OUTOFMEMORY;
    }
    if (!g_pDisplay)
        result = E_OUTOFMEMORY;
    if (result >= 0)
    {
        result = g_pDisplay->CreateWindowedDisplay(m_hWnd, m_boardRight, m_boardBottom);
        if (result < 0)
        {
            if (g_pDisplay)
            {
                delete g_pDisplay;
                g_pDisplay = 0;
            }
        }
    }
    if (result < 0)
    {
        WCHAR caption[64] = {0};
        WCHAR text[256] = {0};
        Helpers::LoadStringW(0, StringErrorCaption, caption, 0x40, 0);
        if (IsRemoteSession() == 1)
            Helpers::LoadStringW(0, StringTerminalServicesError, text, 0x100, 0);
        else
            Helpers::LoadStringW(0, StringDirectDrawError, text, 0x100, 0);
        MessageBoxW(m_hWnd, text, caption, MB_OK | MB_ICONERROR);
        return result;
    }
    key.dwColorSpaceLowValue = g_pDisplay->ConvertGDIColor(0x10101);
    key.dwColorSpaceHighValue = g_pDisplay->ConvertGDIColor(0xFFFFFF);
    g_pDisplay->GetInkBuffer()->SetColorKey(kDdckeyDestBlt, &key);
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x01008be4
long CGameBoard::BltBoardToInk(tagRECT* rect, int flags)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::BltBoardToInk", &result);
    g_pDisplay->ClearInk(rect, flags);
    return result;
}

// FUNCTION: INKBALL 0x01008c38
long CGameBoard::CreateNewSurfaces()
{
    long result = E_OUTOFMEMORY;
    Helpers::CLogBlock block("CGameBoard::CreateNewSurfaces", &result);
    CDisplay* display = 0;
    try
    {
        display = new CDisplay();
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x10, &g_wppGuidBoard);
        display = 0;
        result = E_OUTOFMEMORY;
    }
    if (display)
    {
        result = display->CreateWindowedDisplay(m_hWnd, m_boardRight, m_boardBottom);
        if (result >= 0)
        {
            if (g_pDisplay)
                delete g_pDisplay;
            g_pDisplay = display;
        }
        else
        {
            delete display;
        }
    }
    if (result >= 0)
    {
        CSurface* oldBallSurface = g_pBallManagerSurface;
        result = m_ballManager->InitSurface();
        if (result >= 0)
        {
            if (oldBallSurface)
                delete oldBallSurface;
        }
        else
        {
            g_pBallManagerSurface = oldBallSurface;
        }
    }
    if (result >= 0)
    {
        CSurface* oldScoreSurface = g_pScoreManagerSurface;
        result = m_scoreManager->InitSurface();
        if (result >= 0)
        {
            if (oldScoreSurface)
                delete oldScoreSurface;
        }
        else
        {
            g_pScoreManagerSurface = oldScoreSurface;
        }
    }
    if (result >= 0)
    {
        CSurface* oldTileSurface = g_pTileManagerSurface;
        result = m_tileManager->InitSurface();
        if (result >= 0)
        {
            if (oldTileSurface)
                delete oldTileSurface;
        }
        else
        {
            g_pTileManagerSurface = oldTileSurface;
        }
    }
    if (result >= 0)
    {
        CSurface* oldTimeSurface = g_pTimeManagerSurface;
        result = m_timeManager->InitSurface();
        if (result >= 0)
        {
            if (oldTimeSurface)
                delete oldTimeSurface;
        }
        else
        {
            g_pTimeManagerSurface = oldTimeSurface;
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x01008dfe
void CGameBoard::QueryNewPallete()
{
    Helpers::CLogBlock block("CGameBoard::QueryNewPallete", 0);
    IDirectDrawPalette* palette = 0;
    g_pDisplay->GetFrontBuffer()->GetPalette(&palette);
    g_pDisplay->GetFrontBuffer()->SetPalette(palette);
    if (palette)
    {
        palette->Release();
        palette = 0;
    }
}

// FUNCTION: INKBALL 0x01008e72
void CGameBoard::UpdateBounds()
{
    Helpers::CLogBlock block("CGameBoard::UpdateBounds", 0);
    g_pDisplay->UpdateBounds();
}

// FUNCTION: INKBALL 0x01008eb3
long CGameBoard::RedrawBoardBuffer()
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::RedrawBoardBuffer", &result);
    for (int row = 0; row < m_gridRows; ++row)
    {
        for (int col = 0; col < m_gridColumns; ++col)
        {
            CBoardTile* tile = GetTileByIndices(col, row);
            SetTile(tile);
        }
    }
    result = Shadowize(0, 17, 0, 17);
    if (result < 0)
        return result;
    result = BltBoardToInk(0, 0);
    if (result < 0)
        return result;
    m_ink->DrawInkToSurface(0);
    result = g_pDisplay->BltInk(0);
    if (result < 0)
        return result;
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x01008f80
CGameBoard::CGameBoard(HWND hWnd, BOARD_SIZE boardSize)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::CGameBoard", &result);
    m_hWnd = hWnd;
    m_boardSize = boardSize;
    dSizeFactor = m_boardSize == BOARD_SIZE_LARGE ? 1.0 : 2.0;
    m_boardRight = 544;
    m_tileOriginY = 42;
    m_topBarRect.right = 544;
    m_topBarRect.bottom = 42;
    m_boardBottom = 586;
    m_tileOriginX = 0;
    m_topBarRect.left = 0;
    m_topBarRect.top = 0;
    m_playingAreaRect.left = static_cast<int>(0.0 / dSizeFactor);
    m_playingAreaRect.right = static_cast<int>(544.0 / dSizeFactor);
    m_playingAreaRect.top = static_cast<int>(42.0 / dSizeFactor);
    m_playingAreaRect.bottom = static_cast<int>(586.0 / dSizeFactor);
    m_gridColumns = 17;
    m_gridRows = 17;
    m_ballDiameter = 24;
    m_tileSize = 32;
    m_ballsRemaining = 0;
    m_updateObjectCount = 0;
    memset(m_updateObjects, 0, sizeof(m_updateObjects));
    m_updateBallCount = 0;
    memset(m_updateBalls, 0, sizeof(m_updateBalls));
    m_rlColoredWallCount = 0;
    memset(m_rlColoredWalls, 0, sizeof(m_rlColoredWalls));
    m_numBalls = 0;
    memset(m_balls, 0, sizeof(m_balls));
    memset(m_tiles, 0, sizeof(m_tiles));
    m_updateRectCount = 0;
    srand(static_cast<unsigned int>(time(0)));
    result = InitDirectDraw();
    if (result < 0)
        throw std::bad_alloc();
    result = g_pDisplay->CreateSurfaceFromBitmap(&g_pGamePiecesSurface, MAKEINTRESOURCEW(BitmapGamePieces),
                                                 kGamePiecesWidth, kGamePiecesHeight);
    if (result < 0)
        throw std::bad_alloc();
    result = g_pGamePiecesSurface->SetColorKey(0xFF00FFu);
    m_ink = 0;
    m_ballManager = 0;
    m_scoreManager = 0;
    m_tileManager = 0;
    m_timeManager = 0;
    try
    {
        m_ink = new CInk(hWnd);
        m_ballManager = new CBallManager();
        m_scoreManager = new CScoreManager();
        m_tileManager = new CTileManager();
        m_timeManager = new CTimeManager();
    }
    catch (...)
    {
        if (!m_ink)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidBoard);
        }
        else
        {
            delete m_ink;
            m_ink = 0;
        }
        if (!m_ballManager)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xB, &g_wppGuidBoard);
        }
        else
        {
            delete m_ballManager;
            m_ballManager = 0;
        }
        if (!m_scoreManager)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xC, &g_wppGuidBoard);
        }
        else
        {
            delete m_scoreManager;
            m_scoreManager = 0;
        }
        if (!m_tileManager)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xD, &g_wppGuidBoard);
        }
        else
        {
            ::operator delete(m_tileManager);
            m_tileManager = 0;
        }
        if (!m_timeManager)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xE, &g_wppGuidBoard);
        }
        else
        {
            ::operator delete(m_timeManager);
            m_timeManager = 0;
        }
        result = E_FAIL;
        throw;
    }
}

// FUNCTION: INKBALL 0x010093cd
void CGameBoard::ResetBoard()
{
    Helpers::CLogBlock block("CGameBoard::ResetBoard", 0);
    m_updateObjectCount = 0;
    memset(m_updateObjects, 0, sizeof(m_updateObjects));
    m_updateBallCount = 0;
    memset(m_updateBalls, 0, sizeof(m_updateBalls));
    m_rlColoredWallCount = 0;
    memset(m_rlColoredWalls, 0, sizeof(m_rlColoredWalls));
    m_numBalls = 0;
    for (int i = 0; i < 64; ++i)
    {
        if (m_balls[i])
        {
            m_balls[i]->Release();
            m_balls[i] = 0;
        }
    }
    m_ballsRemaining = 0;
    for (int i = 0; i < 289; ++i)
    {
        if (m_tiles[i])
        {
            ::operator delete(m_tiles[i]);
            m_tiles[i] = 0;
        }
    }
    m_ink->ClearInk();
    g_pDisplay->ClearInk(0, 0);
    g_pDisplay->Clear(0);
}

// FUNCTION: INKBALL 0x010094bf
long CGameBoard::ShadowizeTile(CBoardTile* tile, int)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::ShadowizeTile", &result);
    tagRECT rect;
    tile->GetBoundingRect(&rect);
    result = BltBoardToInk(&rect, 1);
    if (result < 0)
        return result;
    AddDisplayUpdateRect(&rect);
    m_ink->SetInkRedrawFlag();
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x0100953e
void CGameBoard::RandomizeBallOrder()
{
    Helpers::CLogBlock block("CGameBoard::RandomizeBallOrder", 0);
    for (int i = 0; i < m_numBalls; ++i)
    {
        int j = GetRandomNumber(m_numBalls);
        CBall* temp = m_balls[i];
        m_balls[i] = m_balls[j];
        m_balls[j] = temp;
    }
    for (int i = 0; i < m_numBalls; ++i)
        m_balls[i]->m_ballIndex = i;
}

// FUNCTION: INKBALL 0x010095cf
long CGameBoard::RestoreSurfaces()
{
    long result = E_FAIL;
    Helpers::CLogBlock block("CGameBoard::RestoreSurfaces", &result);
    IDirectDrawPalette* palette = 0;
    result = g_pDisplay->GetDirectDraw()->RestoreAllSurfaces();
    if (result < 0)
        return result;
    g_pDisplay->GetBoardBuffer()->Restore();
    g_pDisplay->GetInkBuffer()->Restore();
    g_pDisplay->GetBackBuffer()->Restore();
    g_pDisplay->GetFrontBuffer()->Restore();
    result = g_pDisplay->CreatePaletteFromBitmap(&palette, MAKEINTRESOURCEW(BitmapGamePieces));
    if (result < 0)
        return result;
    g_pDisplay->SetPalette(palette);
    if (palette)
    {
        palette->Release();
        palette = 0;
    }
    CSurface* surface;
    result = g_pDisplay->CreateSurfaceFromBitmap(&surface, MAKEINTRESOURCEW(BitmapGamePieces), kGamePiecesWidth,
                                                 kGamePiecesHeight);
    if (result < 0)
        return result;
    if (g_pGamePiecesSurface)
        delete g_pGamePiecesSurface;
    g_pGamePiecesSurface = surface;
    result = g_pGamePiecesSurface->SetColorKey(0xFF00FFu);
    if (result < 0)
        return result;
    m_scoreManager->Restore();
    m_tileManager->Restore();
    m_ballManager->Restore();
    m_timeManager->Restore();
    RedrawBoardBuffer();
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x01009749
void CGameBoard::FreeDirectDraw()
{
    Helpers::CLogBlock block("CGameBoard::FreeDirectDraw", 0);
    if (g_pTimeManagerSurface)
    {
        delete g_pTimeManagerSurface;
        g_pTimeManagerSurface = 0;
    }
    if (g_pBallManagerSurface)
    {
        delete g_pBallManagerSurface;
        g_pBallManagerSurface = 0;
    }
    if (g_pTileManagerSurface)
    {
        delete g_pTileManagerSurface;
        g_pTileManagerSurface = 0;
    }
    if (g_pScoreManagerSurface)
    {
        delete g_pScoreManagerSurface;
        g_pScoreManagerSurface = 0;
    }
    if (g_pDisplay)
    {
        delete g_pDisplay;
        g_pDisplay = 0;
    }
}

// FUNCTION: INKBALL 0x010097f2
long CGameBoard::PerformUpdate(unsigned long time, int fullFrame)
{
    long result = 0;
    Helpers::CLogBlock block("CGameBoard::PerformUpdate", &result);
    unsigned int remaining = time;
    if (g_fBoardNeedsRedraw)
    {
        m_scoreManager->DrawToSurface();
        m_tileManager->DrawToSurface();
        m_timeManager->DrawToSurface();
        g_fBoardNeedsRedraw = 0;
    }
    for (int i = 0; i < m_updateObjectCount; ++i)
        m_updateObjects[i]->UpdateObject(time);
    for (int i = 0; i < m_updateBallCount; ++i)
        m_updateBalls[i]->PrepareToMove();
    while (remaining > 0)
    {
        unsigned int step = 4;
        if (remaining <= 4)
            step = remaining;
        for (int i = 0; i < m_updateBallCount; ++i)
            m_updateBalls[i]->UpdateObject(step);
        if (remaining <= 4)
            remaining = 0;
        else
            remaining -= 4;
    }
    m_tileManager->SetTiles(m_scoreManager->GetScore());
    result = g_pDisplay->GetDirectDraw()->TestCooperativeLevel();
    if (result < 0)
    {
        if (result == kDderrExclusiveModeAlreadySet)
        {
            Sleep(10);
            result = 0;
        }
        else if (result == kDderrWrongMode)
        {
            result = CreateNewSurfaces();
        }
        return result;
    }
    (void)fullFrame;

    result = DisplayFrame(1, 0);
    if (result < 0)
    {
        if (result != kDderrSurfaceLost)
            return result;
        RestoreSurfaces();
        DisplayFrame(1, 1);
    }
    m_updateRectCount = 0;
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x0100998b
void CGameBoard::Paint()
{
    Helpers::CLogBlock block("CGameBoard::Paint", 0);
    if (g_pDisplay->GetDirectDraw()->TestCooperativeLevel() == kDderrWrongMode)
    {
        CreateNewSurfaces();
        RestoreSurfaces();
    }
    if (DisplayFrame(1, 1) == kDderrSurfaceLost)
    {
        RestoreSurfaces();
        DisplayFrame(1, 1);
    }
}

// FUNCTION: INKBALL 0x01009a0d
CGameBoard::~CGameBoard()
{
    Helpers::CLogBlock block("CGameBoard::~CGameBoard", 0);
    if (m_ballManager)
    {
        delete m_ballManager;
        m_ballManager = 0;
    }
    if (m_scoreManager)
    {
        delete m_scoreManager;
        m_scoreManager = 0;
    }
    if (m_tileManager)
    {
        ::operator delete(m_tileManager);
        m_tileManager = 0;
    }
    if (m_timeManager)
    {
        ::operator delete(m_timeManager);
        m_timeManager = 0;
    }
    if (g_pGamePiecesSurface)
    {
        delete g_pGamePiecesSurface;
        g_pGamePiecesSurface = 0;
    }
    FreeDirectDraw();
    if (m_ink)
    {
        delete m_ink;
        m_ink = 0;
    }
}

// FUNCTION: INKBALL 0x01009acc
void CUIBarObject::GetBoundingRect(tagRECT* rect)
{
    Helpers::CLogBlock block("CUIBarObject::GetBoundingRect", 0);
    rect->left = m_rect.left;
    rect->right = m_rect.right;
    rect->top = m_rect.top;
    rect->bottom = m_rect.bottom;
}

// FUNCTION: INKBALL 0x01009b11
void CBallManager::Init(int nextBallIndex, int remainingBalls, unsigned int spawnInterval, int minSpeed, int maxSpeed)
{
    Helpers::CLogBlock block("CBallManager::Init", 0);
    m_generatorCount = 0;
    m_nextBallIndex = nextBallIndex;
    m_remainingBalls = remainingBalls;
    m_spawnInterval = spawnInterval;
    m_minSpeed = minSpeed;
    m_maxSpeed = maxSpeed;
    memset(m_generators, 0, sizeof(m_generators));
    m_timerStartRequested = 0;
    m_previewDirty = 1;
    m_spawnCountdown = 4000;
}

// FUNCTION: INKBALL 0x01009b92
void CTimeManager::InitTime(unsigned int value)
{
    Helpers::CLogBlock block("CTimeManager::InitTime", 0);
    m_time = value;
    if (value != 0xFFFFFFFFu && value > 999000)
        m_time = 999000;
    m_timeExpired = 0;
    m_blinkElapsed = 0;
    m_timerRunning = 0;
    m_showDigits = 1;
}

// FUNCTION: INKBALL 0x01009c0d
long CGameManager::Init()
{
    long result = 0;
    Helpers::CLogBlock block("CGameManager::Init", &result);
    result = g_pCGameBoard->Init();
    return result;
}

// FUNCTION: INKBALL 0x01009c5b
CGameManager::~CGameManager()
{
    Helpers::CLogBlock block("CGameManager::~CGameManager", 0);
    if (g_pCGameBoard)
    {
        delete g_pCGameBoard;
        g_pCGameBoard = 0;
    }
}

// FUNCTION: INKBALL 0x01009d1f
int __stdcall AddBallToBoard(int color)
{
    long result = 0;
    Helpers::CLogBlock block("AddBallToBoard", &result);
    CBall* ball = 0;
    try
    {
        ball = new CBall(g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(color + 2)),
                         static_cast<BOARD_COLOR>(color), 1, g_pCGameBoard->m_ballDiameter);
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xB, &g_wppGuidGame);
        result = E_OUTOFMEMORY;
        return E_OUTOFMEMORY;
    }
    if (!ball)
    {
        result = E_OUTOFMEMORY;
        return E_OUTOFMEMORY;
    }
    ball->AddRef();
    ball->m_width = g_pCGameBoard->m_ballDiameter;
    ball->m_height = g_pCGameBoard->m_ballDiameter;
    ball->m_active = 0;
    ball->m_needsRedraw = 0;
    g_pCGameBoard->AddBall(ball);
    result = 0;
    return 0;
}

// FUNCTION: INKBALL 0x01009e4d
int __stdcall AddAliveBallToBoard(int color, CBoardTile* tile, double angle)
{
    long result = 0;
    Helpers::CLogBlock block("AddAliveBallToBoard", &result);
    if (g_pCGameBoard->NumBallsOnBoard() >= 64)
        DisplayBoardLoadMsg();
    tagPOINT point;
    tile->GetCenterPoint(&point);
    CBall* ball = 0;
    try
    {
        ball = new CBall(g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(color + 2)),
                         static_cast<BOARD_COLOR>(color), 1, g_pCGameBoard->m_ballDiameter);
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xC, &g_wppGuidGame);
        result = E_OUTOFMEMORY;
        return E_OUTOFMEMORY;
    }
    if (!ball)
    {
        result = E_OUTOFMEMORY;
        return E_OUTOFMEMORY;
    }
    ball->AddRef();
    ball->m_width = g_pCGameBoard->m_ballDiameter;
    ball->m_height = g_pCGameBoard->m_ballDiameter;
    ball->m_x = static_cast<double>(point.x) - static_cast<double>(g_pCGameBoard->m_ballDiameter) * 0.5;
    ball->m_y = static_cast<double>(point.y) - static_cast<double>(g_pCGameBoard->m_ballDiameter) * 0.5;
    g_pCGameBoard->m_ballManager->SetBallSpeed(ball, angle);
    ball->m_active = 1;
    ball->m_needsRedraw = 1;
    g_pCGameBoard->AddBall(ball);
    result = 0;
    return 0;
}

// FUNCTION: INKBALL 0x01009fe8
BITMAP_RECT __stdcall GetGoldVersionOfTile(BITMAP_RECT tile)
{
    Helpers::CLogBlock block("GetGoldVersionOfTile", 0);
    switch (tile)
    {
    case 17:
    case 21:
    case 25:
    case 29:
    case 33:
        return static_cast<BITMAP_RECT>(33);
    case 18:
    case 22:
    case 26:
    case 30:
    case 34:
        return static_cast<BITMAP_RECT>(34);
    case 19:
    case 23:
    case 27:
    case 31:
    case 35:
        return static_cast<BITMAP_RECT>(35);
    case 20:
    case 24:
    case 28:
    case 32:
    case 36:
        return static_cast<BITMAP_RECT>(36);
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
        return static_cast<BITMAP_RECT>(46);
    default:
        return static_cast<BITMAP_RECT>(41);
    }
}

// FUNCTION: INKBALL 0x0100a087
void CGameManager::UpdateTime()
{
    m_time = timeGetTime();
}

// FUNCTION: INKBALL 0x0100a09b
CBoardTile::CBoardTile(TILE_TYPE tileType, int column, int row, tagRECT* bitmapRect)
{
    Helpers::CLogBlock block("CBoardTile::CBoardTile", 0);
    m_frame = 0;
    m_tileType = tileType;
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
}

// FUNCTION: INKBALL 0x0100a0f3
CBoardTileBreakWall::CBoardTileBreakWall(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color)
{
    Helpers::CLogBlock block("CBoardTileBreakWall::CBoardTileBreakWall", 0);
    m_floorTile = 0;
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_tileType = 9;
    m_frame = 4;
    m_boardColor = color;
}

// FUNCTION: INKBALL 0x0100a159
TILE_CARE_COLLIDE CBoardTileBreakWall::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileBreakWall::CareAboutCollisions", 0);
    return static_cast<TILE_CARE_COLLIDE>(2);
}

// FUNCTION: INKBALL 0x0100a183
CBoardTileDrain::CBoardTileDrain(TILE_TYPE tileType, int column, int row, tagRECT* bitmapRect, BOARD_COLOR color)
{
    Helpers::CLogBlock block("CBoardTileDrain::CBoardTileDrain", 0);
    m_frame = 0;
    m_tileType = tileType;
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_boardColor = color;
}

// FUNCTION: INKBALL 0x0100a1e1
TILE_CARE_COLLIDE CBoardTileDrain::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileDrain::CareAboutCollisions", 0);
    return static_cast<TILE_CARE_COLLIDE>(1);
}

// FUNCTION: INKBALL 0x0100a20b
CBoardTileOWF::CBoardTileOWF(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color, TILE_DIRECTION direction)
{
    Helpers::CLogBlock block("CBoardTileOWF::CBoardTileOWF", 0);
    m_frame = 0;
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_boardColor = color;
    m_tileType = 10;
    m_direction = direction;
}

// FUNCTION: INKBALL 0x0100a270
CBoardTileBumper::CBoardTileBumper(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color,
                                   TILE_DIRECTION direction)
{
    Helpers::CLogBlock block("CBoardTileBumper::CBoardTileBumper", 0);
    m_frame = 0;
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_boardColor = color;
    m_tileType = 11;
    m_direction = direction;
}

// FUNCTION: INKBALL 0x0100a2d5
CBoardTileWall::CBoardTileWall(int column, int row, tagRECT* bitmapRect, BOARD_COLOR color)
{
    Helpers::CLogBlock block("CBoardTileWall::CBoardTileWall", 0);
    m_column = column;
    m_row = row;
    m_bitmapRect = bitmapRect;
    m_tileType = 6;
    m_frame = 4;
    m_boardColor = color;
}

// FUNCTION: INKBALL 0x0100a337
TILE_CARE_COLLIDE CBoardTileWall::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileWall::CareAboutCollisions", 0);
    return static_cast<TILE_CARE_COLLIDE>(2);
}

// FUNCTION: INKBALL 0x0100a361
CBoardTileChevron::CBoardTileChevron(int column, int row, tagRECT* bitmapRect, TILE_DIRECTION direction)
{
    Helpers::CLogBlock block("CBoardTileChevron::CBoardTileChevron", 0);
    m_frame = 0;
    m_column = column;
    m_row = row;
    m_direction = direction;
    m_bitmapRect = bitmapRect;
}

// FUNCTION: INKBALL 0x0100a3b9
TILE_CARE_COLLIDE CBoardTileChevron::CareAboutCollisions(const CBall*, const tagPOINT*)
{
    Helpers::CLogBlock block("CBoardTileChevron::CareAboutCollisions", 0);
    return static_cast<TILE_CARE_COLLIDE>(1);
}

// FUNCTION: INKBALL 0x0100a3e3
CGameManager::CGameManager(HWND hWnd)
{
    Helpers::CLogBlock block("CGameManager::CGameManager", 0);
    g_pCGameBoard = 0;
    try
    {
        g_pCGameBoard = new CGameBoard(hWnd, BOARD_SIZE_LARGE);
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidGame);
        if (g_pCGameBoard)
        {
            delete g_pCGameBoard;
            g_pCGameBoard = 0;
        }
        throw;
    }
    m_gameState = 0;
    m_boardActive = 0;
    m_menuPaused = 0;
    m_completedLevels = 0;
    UpdateTime();
}

// FUNCTION: INKBALL 0x0100a4ac
CBoardTile* __stdcall BuildTileObject(int tileData, int column, int row)
{
    Helpers::CLogBlock block("BuildTileObject", 0);
    unsigned int tileType = (tileData >> 12) & 0xF;
    if (tileType <= 0xA)
    {
        if (tileType == 0 || tileType == 9)
        {
            CBoardTile* tile = 0;
            try
            {
                tile = new CBoardTile(TILE_TYPE_EMPTY, column, row,
                                      g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(0)));
            }
            catch (...)
            {
                if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                    (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xD, &g_wppGuidGame);
                return 0;
            }
            tile->m_bitmapIndex = 0;
            tile->m_width = g_pCGameBoard->m_tileSize;
            tile->m_height = g_pCGameBoard->m_tileSize;
            tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
            tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
            if (tileType == 9)
            {
                unsigned int color = tileData & 0xF;
                if (color > 4)
                {
                    DisplayBoardLoadMsg();
                    return 0;
                }
                double angleValue = static_cast<double>(((tileData >> 4) & 0xF) + 16 * ((tileData >> 8) & 0xF));
                double angle;
                if (angleValue == 255.0)
                {
                    angle = -1.0;
                }
                else
                {
                    if (angleValue < 0.0 || angleValue > 31.0)
                    {
                        DisplayBoardLoadMsg();
                        return 0;
                    }
                    angle = angleValue * 11.25;
                }
                AddAliveBallToBoard(color, tile, angle);
            }
            return tile;
        }
        else if (tileType == 1)
        {
            CBoardTile* tile = 0;
            try
            {
                tile = new CBoardTile(static_cast<TILE_TYPE>(1), column, row,
                                      g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(1)));
            }
            catch (...)
            {
                if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                    (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xE, &g_wppGuidGame);
                return 0;
            }
            tile->m_bitmapIndex = 1;
            tile->m_width = g_pCGameBoard->m_tileSize;
            tile->m_height = g_pCGameBoard->m_tileSize;
            tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
            tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
            g_pCGameBoard->m_ballManager->AddBallGenerator(tile);
            return tile;
        }
        else if (tileType == 2)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                unsigned int frame = (tileData >> 4) & 0xF;
                if (frame <= 3)
                {
                    CBoardTile* tile = 0;
                    try
                    {
                        tile = new CBoardTileDrain(
                            static_cast<TILE_TYPE>(frame + 2), column, row,
                            g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(frame + 4 * color + 17)),
                            static_cast<BOARD_COLOR>(color));
                    }
                    catch (...)
                    {
                        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xF, &g_wppGuidGame);
                        return 0;
                    }
                    tile->m_bitmapIndex = frame + 4 * color + 17;
                    tile->m_width = g_pCGameBoard->m_tileSize;
                    tile->m_height = g_pCGameBoard->m_tileSize;
                    tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                    tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                    return tile;
                }
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 3)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                CBoardTile* tile = 0;
                try
                {
                    tile = new CBoardTileWall(column, row,
                                              g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(color + 37)),
                                              static_cast<BOARD_COLOR>(color));
                }
                catch (...)
                {
                    if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x10, &g_wppGuidGame);
                    return 0;
                }
                tile->m_bitmapIndex = color + 37;
                tile->m_width = g_pCGameBoard->m_tileSize;
                tile->m_height = g_pCGameBoard->m_tileSize;
                tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                return tile;
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 4)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                CBoardTile* tile = 0;
                try
                {
                    tile = new CBoardTileBreakWall(column, row,
                                                   g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(color + 42)),
                                                   static_cast<BOARD_COLOR>(color));
                }
                catch (...)
                {
                    if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x11, &g_wppGuidGame);
                    return 0;
                }
                tile->m_bitmapIndex = color + 42;
                tile->m_width = g_pCGameBoard->m_tileSize;
                tile->m_height = g_pCGameBoard->m_tileSize;
                tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                return tile;
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 5)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                unsigned int direction = (tileData >> 4) & 0xF;
                if (direction <= 3)
                {
                    CBoardTile* tile = 0;
                    try
                    {
                        tile = new CBoardTileOWF(
                            column, row,
                            g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(5 * direction + color + 47)),
                            static_cast<BOARD_COLOR>(color), static_cast<TILE_DIRECTION>(direction));
                    }
                    catch (...)
                    {
                        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x12, &g_wppGuidGame);
                        return 0;
                    }
                    tile->m_bitmapIndex = 5 * direction + color + 47;
                    tile->m_width = g_pCGameBoard->m_tileSize;
                    tile->m_height = g_pCGameBoard->m_tileSize;
                    tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                    tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                    return tile;
                }
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 6)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                int frame = (tileData >> 8) & 0xF;
                int speed = (tileData >> 4) & 0xF;
                if (frame <= 15 && speed <= 15)
                {
                    tagRECT* bitmapRect = g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(5 * color + 77));
                    CBoardTile* tile = 0;
                    try
                    {
                        tile = new CBoardTileRLGray(column, row, bitmapRect, static_cast<BOARD_COLOR>(0), color,
                                                    1000 * (frame + 1) / 2, 1000 * (speed + 1) / 2);
                    }
                    catch (...)
                    {
                        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x13, &g_wppGuidGame);
                        return 0;
                    }
                    tile->m_bitmapIndex = 5 * color + 77;
                    tile->m_width = g_pCGameBoard->m_tileSize;
                    tile->m_height = g_pCGameBoard->m_tileSize;
                    tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                    tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                    return tile;
                }
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 7)
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                unsigned int frame = (tileData >> 4) & 0xF;
                if (frame <= 4)
                {
                    tagRECT* bitmapRect =
                        g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(5 * frame + color + 77));
                    CBoardTile* tile = 0;
                    try
                    {
                        tile = new CBoardTileRLColored(column, row, bitmapRect, static_cast<BOARD_COLOR>(color), frame);
                    }
                    catch (...)
                    {
                        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x14, &g_wppGuidGame);
                        return 0;
                    }
                    tile->m_bitmapIndex = 5 * frame + color + 77;
                    tile->m_width = g_pCGameBoard->m_tileSize;
                    tile->m_height = g_pCGameBoard->m_tileSize;
                    tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                    tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                    return tile;
                }
            }
            DisplayBoardLoadMsg();
        }
        else if (tileType == 8)
        {
            unsigned int direction = (tileData >> 4) & 0xF;
            if (direction <= 3)
            {
                CBoardTile* tile = 0;
                try
                {
                    tile = new CBoardTileChevron(
                        column, row, g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(direction + 102)),
                        static_cast<TILE_DIRECTION>(direction));
                }
                catch (...)
                {
                    if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x15, &g_wppGuidGame);
                    return 0;
                }
                tile->m_bitmapIndex = direction + 102;
                tile->m_width = g_pCGameBoard->m_tileSize;
                tile->m_height = g_pCGameBoard->m_tileSize;
                tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                return tile;
            }
            DisplayBoardLoadMsg();
        }
        else
        {
            unsigned int color = tileData & 0xF;
            if (color <= 4)
            {
                unsigned int direction = (tileData >> 4) & 0xF;
                if (direction <= 1)
                {
                    CBoardTile* tile = 0;
                    try
                    {
                        tile = new CBoardTileBumper(
                            column, row,
                            g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(5 * direction + color + 67)),
                            static_cast<BOARD_COLOR>(color), static_cast<TILE_DIRECTION>(2 * direction));
                    }
                    catch (...)
                    {
                        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x16, &g_wppGuidGame);
                        return 0;
                    }
                    tile->m_bitmapIndex = 5 * direction + color + 67;
                    tile->m_width = g_pCGameBoard->m_tileSize;
                    tile->m_height = g_pCGameBoard->m_tileSize;
                    tile->m_x = static_cast<double>(g_pCGameBoard->m_tileOriginX + column * g_pCGameBoard->m_tileSize);
                    tile->m_y = static_cast<double>(g_pCGameBoard->m_tileOriginY + row * g_pCGameBoard->m_tileSize);
                    return tile;
                }
            }
            DisplayBoardLoadMsg();
        }
    }
    else
    {
        DisplayBoardLoadMsg();
    }
}
// FUNCTION: INKBALL 0x0100aecb
void CGameManager::LoadBoard(const unsigned char* data, int size)
{
    Helpers::CLogBlock block("CGameManager::LoadBoard", 0);
    if (!data || size < 9)
    {
        DisplayBoardLoadMsg();
        return;
    }
    const unsigned char* end = data + size;
    const unsigned int seconds = ReadBoardWord(data);
    const unsigned int spawnInterval = 1000 * data[2];
    const unsigned int minSpeed = ReadBoardWord(data + 3);
    const unsigned int maxSpeed = ReadBoardWord(data + 5);
    const bool randomizeBalls = data[7] != 0;
    const unsigned int ballCount = data[8];
    data += 9;
    if (seconds > 999 || spawnInterval > 60000 || minSpeed < 50 || maxSpeed > 300 || minSpeed > maxSpeed ||
        ballCount > 64 || static_cast<unsigned int>(end - data) < ballCount)
    {
        DisplayBoardLoadMsg();
        return;
    }

    g_pCGameBoard->ResetBoard();
    g_pCGameBoard->m_timeManager->InitTime(seconds ? 1000 * seconds : 0xFFFFFFFF);
    g_pCGameBoard->AddGameObjectToUpdateList(g_pCGameBoard->m_timeManager);
    g_pCGameBoard->m_ballManager->Init(0, ballCount, spawnInterval, minSpeed, maxSpeed);
    g_pCGameBoard->AddGameObjectToUpdateList(g_pCGameBoard->m_ballManager);
    for (unsigned int i = 0; i < ballCount; ++i)
    {
        if (AddBallToBoard(*data++) < 0)
        {
            DisplayBoardLoadMsg();
            return;
        }
    }
    if (randomizeBalls)
        g_pCGameBoard->RandomizeBallOrder();
    for (int row = 0; row < g_pCGameBoard->m_gridRows; ++row)
    {
        for (int col = 0; col < g_pCGameBoard->m_gridColumns; ++col)
        {
            if (end - data < 2)
            {
                DisplayBoardLoadMsg();
                return;
            }
            const unsigned int code = ReadBoardWord(data);
            data += 2;
            const bool breakable = (code & 0xF000) == 0x4000;
            if (breakable && end - data < 2)
            {
                DisplayBoardLoadMsg();
                return;
            }
            CBoardTile* tile = BuildTileObject(code, col, row);
            if (!tile)
            {
                DisplayBoardLoadMsg();
                return;
            }
            if (breakable)
            {
                CBoardTile* floor = BuildTileObject(ReadBoardWord(data), col, row);
                data += 2;
                if (!floor)
                {
                    delete tile;
                    DisplayBoardLoadMsg();
                    return;
                }
                static_cast<CBoardTileBreakWall*>(tile)->m_floorTile = floor;
            }
            g_pCGameBoard->SetTile(tile);
        }
    }
    long hr = g_pCGameBoard->BltBoardToInk(0, 0);
    if (hr < 0 && hr == kDderrSurfaceLost)
        g_pCGameBoard->RestoreSurfaces();
    hr = g_pDisplay->BltInk(0);
    if (hr < 0 && hr == kDderrSurfaceLost)
        g_pCGameBoard->RestoreSurfaces();
    g_pCGameBoard->m_timeManager->DrawToSurface();
    g_pCGameBoard->PerformUpdate(0, 1);
}

// FUNCTION: INKBALL 0x0100b1cb
void CGameManager::DropWallTile(unsigned long x, unsigned long y)
{
    Helpers::CLogBlock block("CGameManager::DropWallTile", 0);
    if (x > static_cast<unsigned long>(g_pCGameBoard->m_tileOriginX) &&
        x < static_cast<unsigned long>(g_pCGameBoard->m_boardRight) &&
        y > static_cast<unsigned long>(g_pCGameBoard->m_tileOriginY) &&
        y < static_cast<unsigned long>(g_pCGameBoard->m_boardBottom))
    {
        CBoardTile* tile = g_pCGameBoard->GetTile(x, y);
        if (!tile->m_tileType && !g_pCGameBoard->BallOnTile(tile) && g_pCGameBoard->m_tileManager->GetTileCount())
        {
            CBoardTileWall* wall = 0;
            try
            {
                wall = new CBoardTileWall(tile->m_column, tile->m_row,
                                          g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(37)),
                                          static_cast<BOARD_COLOR>(0));
            }
            catch (...)
            {
                if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                    (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x17, &g_wppGuidGame);
                return;
            }
            wall->m_width = tile->m_width;
            wall->m_height = tile->m_height;
            wall->m_x = tile->m_x;
            wall->m_y = tile->m_y;
            g_pCGameBoard->SetTile(wall);
            g_pCGameBoard->ShadowizeTile(wall, 1);
        }
    }
}

// FUNCTION: INKBALL 0x0100b312
void CGameManager::PerformGameUpdate()
{
    long presentResult;
    if (m_boardActive)
    {
        DWORD now = timeGetTime();
        unsigned int delta = (now - m_time) % 0x42;
        if (delta)
        {
            int value = m_gameState;
            if (value == 0)
            {
                g_pCGameBoard->PerformUpdate(delta, 0);
            }
            else if (value == 2)
            {
                g_pauseRevealTime += delta;
                if (g_pauseRevealTime > 0x14)
                {
                    unsigned int time = g_pCGameBoard->m_timeManager->GetTime();
                    if (time <= 0 || time == 0xFFFFFFFF)
                    {
                        ++m_completedLevels;
                        g_revealTile1 = 0;
                        g_revealTile2 = 0;
                        g_revealIndex = 0;
                        g_revealPass = 0;
                        Sleep(0x5DC);
                        UpdateTime();
                        LoadNextLevel();
                        m_gameState = 0;
                    }
                    else
                    {
                        if (time > 1000)
                            g_pCGameBoard->m_timeManager->SetTime(time - 1000);
                        else
                            g_pCGameBoard->m_timeManager->SetTime(0);
                        g_pDisplay->Blt(g_pCGameBoard->m_timeManager->m_screenX,
                                        g_pCGameBoard->m_timeManager->m_screenY, g_pTimeManagerSurface, 0);
                        (reinterpret_cast<CUIBarObject*>(g_pCGameBoard->m_timeManager))
                            ->GetBoundingRect(&g_uiPresentRect);
                        presentResult = g_pDisplay->Present(&g_uiPresentRect);
                        if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                            g_pCGameBoard->RestoreSurfaces();
                        g_pCGameBoard->m_scoreManager->IncrementScore(1);
                        g_pDisplay->Blt(g_pCGameBoard->m_scoreManager->m_screenX,
                                        g_pCGameBoard->m_scoreManager->m_screenY, g_pScoreManagerSurface, 0);
                        (reinterpret_cast<CUIBarObject*>(g_pCGameBoard->m_scoreManager))
                            ->GetBoundingRect(&g_uiPresentRect);
                        presentResult = g_pDisplay->Present(&g_uiPresentRect);
                        if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                            g_pCGameBoard->RestoreSurfaces();
                        unsigned int score = g_pCGameBoard->m_scoreManager->GetScore();
                        g_pCGameBoard->m_tileManager->SetTiles(score);
                        g_pDisplay->Blt(g_pCGameBoard->m_tileManager->m_screenX,
                                        g_pCGameBoard->m_tileManager->m_screenY, g_pTileManagerSurface, 0);
                        (reinterpret_cast<CUIBarObject*>(g_pCGameBoard->m_tileManager))
                            ->GetBoundingRect(&g_uiPresentRect);
                        presentResult = g_pDisplay->Present(&g_uiPresentRect);
                        if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                            g_pCGameBoard->RestoreSurfaces();
                        if (g_revealTile1)
                        {
                            g_pDisplay->BltInk(&g_revealRect1);
                            presentResult = g_pDisplay->Present(&g_revealRect1);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                        }
                        if (g_revealTile2)
                        {
                            g_pDisplay->BltInk(&g_revealRect2);
                            presentResult = g_pDisplay->Present(&g_revealRect2);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                        }
                        if (g_revealPass == 0)
                        {
                            g_revealTile1 = g_pCGameBoard->GetTileByIndices(g_revealIndex, 0);
                            g_revealTile2 = g_pCGameBoard->GetTileByIndices(
                                g_pCGameBoard->m_gridColumns - g_revealIndex - 1, g_pCGameBoard->m_gridRows - 1);
                            g_revealTile1->GetBoundingRect(&g_revealRect1);
                            g_revealTile2->GetBoundingRect(&g_revealRect2);
                            BITMAP_RECT bitmap =
                                GetGoldVersionOfTile(static_cast<BITMAP_RECT>(g_revealTile1->m_bitmapIndex));
                            g_pDisplay->Blt(static_cast<unsigned long>(g_revealTile1->m_x),
                                            static_cast<unsigned long>(g_revealTile1->m_y), g_pGamePiecesSurface,
                                            GetBitmapRect(bitmap));
                            presentResult = g_pDisplay->Present(&g_revealRect1);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                            bitmap = GetGoldVersionOfTile(static_cast<BITMAP_RECT>(g_revealTile2->m_bitmapIndex));
                            g_pDisplay->Blt(static_cast<unsigned long>(g_revealTile2->m_x),
                                            static_cast<unsigned long>(g_revealTile2->m_y), g_pGamePiecesSurface,
                                            GetBitmapRect(bitmap));
                            presentResult = g_pDisplay->Present(&g_revealRect2);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                            ++g_revealIndex;
                            if (g_revealIndex >= g_pCGameBoard->m_gridColumns)
                            {
                                g_revealIndex = 0;
                                g_revealPass = 1;
                            }
                        }
                        else if (g_revealPass == 1)
                        {
                            g_revealTile1 =
                                g_pCGameBoard->GetTileByIndices(g_pCGameBoard->m_gridColumns - 1, g_revealIndex);
                            g_revealTile2 =
                                g_pCGameBoard->GetTileByIndices(0, g_pCGameBoard->m_gridRows - g_revealIndex - 1);
                            g_revealTile1->GetBoundingRect(&g_revealRect1);
                            g_revealTile2->GetBoundingRect(&g_revealRect2);
                            BITMAP_RECT bitmap =
                                GetGoldVersionOfTile(static_cast<BITMAP_RECT>(g_revealTile1->m_bitmapIndex));
                            g_pDisplay->Blt(static_cast<unsigned long>(g_revealTile1->m_x),
                                            static_cast<unsigned long>(g_revealTile1->m_y), g_pGamePiecesSurface,
                                            GetBitmapRect(bitmap));
                            presentResult = g_pDisplay->Present(&g_revealRect1);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                            bitmap = GetGoldVersionOfTile(static_cast<BITMAP_RECT>(g_revealTile2->m_bitmapIndex));
                            g_pDisplay->Blt(static_cast<unsigned long>(g_revealTile2->m_x),
                                            static_cast<unsigned long>(g_revealTile2->m_y), g_pGamePiecesSurface,
                                            GetBitmapRect(bitmap));
                            presentResult = g_pDisplay->Present(&g_revealRect2);
                            if (presentResult < 0 && presentResult == kDderrSurfaceLost)
                                g_pCGameBoard->RestoreSurfaces();
                            ++g_revealIndex;
                            if (g_revealIndex >= g_pCGameBoard->m_gridRows)
                            {
                                g_revealIndex = 0;
                                g_revealPass = 0;
                            }
                        }
                    }
                    g_pauseRevealTime = 0;
                }
            }
            m_time = now;
        }
    }
    else
    {
        UpdateTime();
    }
}

// FUNCTION: INKBALL 0x0100b85e
extern "C" unsigned long __stdcall WPP_SF_d(unsigned __int64 loggerHandle, unsigned short messageNumber,
                                            GUID* messageGuid, long value)
{
    return TraceMessage(loggerHandle, 0x2B, messageGuid, messageNumber, &value, 4, 0);
}

// FUNCTION: INKBALL 0x0100b88a
void CInk::SetInkModifiedFlag()
{
    Helpers::CLogBlock block("CInk::SetInkModifiedFlag", 0);
    m_modifiedFlag = 1;
}

// FUNCTION: INKBALL 0x0100b8ba
int __stdcall SetCursorAttributes(unsigned long id)
{
    long result = 0;
    Helpers::CLogBlock block("SetCursorAttributes", &result);
    IInkCursor* cursor = 0;
    result = g_pIInkObject->GetCursor(id, &cursor);
    if (result < 0)
        return -1;
    float width = 100.0f;
    result = cursor->SetAttribute(g_cursorPenStyleWidth, 4, &width);
    int flags = 20;
    result = cursor->SetAttribute(g_cursorDrawingFlags, 4, &flags);
    int style = 0;
    result = cursor->SetAttribute(g_cursorPenStyle, 4, &style);
    result = g_pIInkObject->SetCursor(id, cursor);
    cursor->Release();
    return 0;
}

// FUNCTION: INKBALL 0x0100b996
int __stdcall SetCursorStroke(unsigned int id, IInkStroke* stroke)
{
    Helpers::CLogBlock block("SetCursorStroke", 0);
    if (g_pIStroke)
        g_pIStroke->Release();
    g_pIStroke = stroke;
    return 0;
}

// FUNCTION: INKBALL 0x0100b9e7
int __stdcall FreeCursorStroke()
{
    Helpers::CLogBlock block("FreeCursorStroke", 0);
    if (g_pIStroke)
        g_pIStroke->Release();
    g_pIStroke = 0;
    return 0;
}

// FUNCTION: INKBALL 0x0100ba35
void __stdcall ConvertInkRectToDisplayRect(tagRECT* rect, tagXFORM* xform)
{
    Helpers::CLogBlock block("ConvertInkRectToDisplayRect", 0);
    double right = static_cast<double>(rect->right);
    rect->left = static_cast<int>(static_cast<double>(rect->left) * xform->eM11);
    long scaledRight = static_cast<int>(right * xform->eM11);
    double top = static_cast<double>(rect->top);
    rect->right = scaledRight;
    long scaledTop = static_cast<int>(top * xform->eM22);
    double bottom = static_cast<double>(rect->bottom);
    rect->top = scaledTop;
    rect->bottom = static_cast<int>(bottom * xform->eM22);
}

// FUNCTION: INKBALL 0x0100ba9a
void CInk::DrawInkToSurface(tagRECT* rect)
{
    long hr = 0;
    Helpers::CLogBlock block("CInk::DrawInkToSurface", &hr);
    int inkRect[4];
    if (rect)
    {
        inkRect[0] = rect->left * 10;
        inkRect[2] = rect->right * 10;
        inkRect[1] = rect->top * 10;
        inkRect[3] = rect->bottom * 10;
    }
    HDC hdc;
    GetInkBufferHDC(&hdc);
    if (rect)
        hr = g_pIRenderInk->RenderInk(hdc, inkRect, rect, 0);
    else
        hr = g_pIRenderInk->RenderInk(hdc, &g_rcInkSpace, &g_rcClient, 0);
    ReleaseInkBufferHDC(hdc);
}

// FUNCTION: INKBALL 0x0100bb3b
int CInk::GetInkUpdateRect(tagRECT* rect)
{
    long hr = 0;
    Helpers::CLogBlock block("CInk::GetInkUpdateRect", &hr);
    int result = 0;
    if (m_redrawFlag)
    {
        m_redrawFlag = 0;
        DrawInkToSurface(0);
    }
    if (m_modifiedFlag)
    {
        m_modifiedFlag = 0;
        tagXFORM xform;
        hr = g_pIRenderingContext->GetTransform(&xform);
        if (hr >= 0)
        {
            if (g_pIStroke)
            {
                hr = g_pIStroke->GetBounds(0, rect);
                if (hr >= 0)
                {
                    ExpandRect(rect, 200);
                    ConvertInkRectToDisplayRect(rect, &xform);
                    result = 1;
                }
            }
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100bbe1
void CInk::ClearInk()
{
    long hr = 0;
    Helpers::CLogBlock block("CInk::ClearInk", &hr);
    int count;
    hr = g_pIInkObject->GetStrokeCount(&count);
    if (hr >= 0)
        hr = g_pIInkObject->DeleteStrokes(0, count);
}

// FUNCTION: INKBALL 0x0100bc46
CInk::CInk(HWND hWnd)
{
    Helpers::CLogBlock block("CInk::CInk", 0);
    Helpers::GetClientRect(hWnd, &g_rcClient, 0);
    g_inkWidth = (g_rcClient.right - g_rcClient.left) * 10;
    g_hWnd = hWnd;
    g_inkHeight = (g_rcClient.bottom - g_rcClient.top) * 10;
    m_acceptInput = 0;
    m_modifiedFlag = 0;
    m_redrawFlag = 0;
}

// FUNCTION: INKBALL 0x0100bcc8
long __stdcall CSink::QueryInterface(const GUID& riid, void** object) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::QueryInterface", &result);
    do
    {
        if (!memcmp(&riid, &_IID_ITabletEventSink, 0x10))
            break;
        if (!memcmp(&riid, &_IID_IUnknown, 0x10))
            break;
        *object = 0;
        return E_NOINTERFACE;
    } while (0);
    *object = this;
    AddRef();
    return result;
}

// FUNCTION: INKBALL 0x0100bd44
long __stdcall CSink::CursorMove(unsigned long, unsigned long, HWND, long, long) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::CursorMove", &result);
    return result;
}

// FUNCTION: INKBALL 0x0100bd79
long __stdcall CSink::CursorUp(unsigned long context, unsigned long cursorId, unsigned long reservedFlags,
                               unsigned long packetCount, unsigned char* packets) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::CursorUp", &result);
    if (AcceptInkInput() && static_cast<unsigned long>(g_tcid) == context &&
        static_cast<unsigned long>(g_cid) == cursorId)
    {
        if (m_capturingStroke)
        {
            m_capturingStroke = 0;
            result = g_pIInkCollect->AddPackets(cursorId, packetCount, packets);
            if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x18, &g_wppGuidInk, result);
            HDC hdc = 0;
            GetInkBufferHDC(&hdc);
            if (hdc)
            {
                result = g_pIRenderingContext->RenderStroke(cursorId, hdc);
                if (result < 0 &&
                    WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                    (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x19, &g_wppGuidInk, result);
                ReleaseInkBufferHDC(hdc);
            }
            IInkStroke* stroke;
            result = g_pIInkCollect->EndStroke(cursorId, 0, &stroke);
            if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x1A, &g_wppGuidInk, result);
            g_pCGameBoard->m_ink->SetInkModifiedFlag();
            g_tcid = 0;
            g_cid = 0xFFFFFFFF;
        }
    }
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x0100bed8
long __stdcall CSink::Packets(unsigned long context, unsigned long reservedFlags, unsigned long packetCount,
                              unsigned char* packets, unsigned long* outputCount, unsigned long cursorId) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::Packets", &result);
    if (AcceptInkInput() && static_cast<unsigned long>(g_tcid) == context && g_cid == cursorId && m_capturingStroke)
    {
        g_pCGameBoard->m_ink->SetInkModifiedFlag();
        result = g_pIInkCollect->AddPackets(cursorId, packetCount, packets);
        if (result < 0)
        {
            result = E_FAIL;
            return result;
        }
        HDC hdc;
        GetInkBufferHDC(&hdc);
        result = g_pIRenderingContext->RenderStroke(cursorId, hdc);
        ReleaseInkBufferHDC(hdc);
    }
    result = 0;
    return result;
}

// FUNCTION: INKBALL 0x0100bf93
template <class T> void __stdcall ConstructElements(T* elements, int count)
{
    unsigned __int64 size = static_cast<unsigned __int64>(count) * sizeof(T);
    if (size < 0xFFFFFFFFu)
    {
        memset(elements, 0, static_cast<unsigned int>(size));
        while (count)
        {
            --count;
            if (elements)
                elements->Clear();
            ++elements;
        }
    }
}

template void __stdcall ConstructElements<CTabletContextInfo>(CTabletContextInfo*, int);

// FUNCTION: INKBALL 0x0100bff1
unsigned long __stdcall CSink::AddRef() throw()
{
    Helpers::CLogBlock block("CSink::AddRef", 0);
    return static_cast<unsigned long>(InterlockedIncrement(reinterpret_cast<LONG*>(&m_refCount)));
}

// FUNCTION: INKBALL 0x0100c02b
unsigned long __stdcall CSink::Release() throw()
{
    Helpers::CLogBlock block("CSink::Release", 0);
    unsigned long result = static_cast<unsigned long>(InterlockedDecrement(reinterpret_cast<LONG*>(&m_refCount)));
    if (result == 0)
        ::operator delete(this);
    return result;
}

// FUNCTION: INKBALL 0x0100c072
long __stdcall CSink::ContextCreate(unsigned long)
{
    return E_NOTIMPL;
}

long __stdcall CSink::ContextDestroy(unsigned long)
{
    return E_NOTIMPL;
}

// FUNCTION: INKBALL 0x0100c07f
long __stdcall CSink::CursorInRange(unsigned long, unsigned long)
{
    return E_NOTIMPL;
}

long __stdcall CSink::CursorNew(unsigned long, unsigned long)
{
    return E_NOTIMPL;
}

long __stdcall CSink::CursorOutOfRange(unsigned long, unsigned long)
{
    return E_NOTIMPL;
}

// FUNCTION: INKBALL 0x0100c08c
CTabletContextInfo* __stdcall GetTabletContextInfo(unsigned int id)
{
    Helpers::CLogBlock block("GetTabletContextInfo", 0);
    CTabletContextInfo* result = 0;
    for (int i = 0; i < g_arrTCI.m_nSize; ++i)
    {
        if (g_arrTCI.m_pData[i].m_tabletId == id)
        {
            result = &g_arrTCI.m_pData[i];
            break;
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100c0e9
int CInk::HitCircleTest(tagPOINT* point, int radiusParam, int flags)
{
    long result = 0;
    Helpers::CLogBlock block("CInk::HitCircleTest", &result);
    int success;
    int strokeOk;
    int strokeCount;
    unsigned long strokeIndex;
    tagPOINT pt;
    IInkHitTestResult* hit = 0;
    pt.x = 10 * point->x;
    pt.y = 10 * point->y;
    int radius;
    if (radiusParam != 1)
        radius = 10 * radiusParam;
    else
        radius = 1;
    float radiusFloat = static_cast<float>(radius);
    result = g_pIInkObject->HitTestCircle(&pt, radiusFloat, &hit);
    if (result == 0)
    {
        success = 1;
        if (flags)
        {
            SetBoardActiveState(0);
            g_pIInkObject->GetStrokeCount(&strokeCount);
            result = hit->GetStrokeIndex(0, 1, &strokeIndex);
            if (result < 0 || strokeIndex != static_cast<unsigned long>(strokeCount - 1))
                strokeOk = 0;
            else
                strokeOk = 1;
        }
        if (hit)
        {
            hit->Release();
            hit = 0;
        }
        if (flags)
        {
            if (strokeOk)
            {
                CTabletContextInfo* info = GetTabletContextInfo(g_tcid);
                if (info)
                {
                    info->m_eventSink->CursorUp(g_tcid, g_cid, 0, 0, 0);
                    m_acceptInput = 0;
                }
            }
            result = g_pIInkObject->HitTestCircle(&pt, radiusFloat, &hit);
            if (result == 0)
            {
                if (hit->GetStrokeIndex(0, 1, &strokeIndex) >= 0)
                    g_pIInkObject->DeleteStrokes(static_cast<int>(strokeIndex), 1);
                if (hit)
                {
                    hit->Release();
                    hit = 0;
                }
            }
            BltBoardToInk(0);
            m_acceptInput = 1;
            DrawInkToSurface(0);
            SetBoardActiveState(1);
        }
    }
    else
    {
        success = 0;
    }
    return success;
}

// FUNCTION: INKBALL 0x0100c27b
void CInk::OnDisplayChange()
{
    int i = 0;
    long result = 0;
    Helpers::CLogBlock block("CInk::OnDisplayChange", &result);
    tagRECT rect;
    if (g_arrTCI.m_nSize > 0)
    {
        int count = g_arrTCI.m_nSize;
        do
        {
            result = g_arrTCI.m_pData[i].m_tabletArea->GetTabletRect(&rect);
            if (result >= 0)
            {
                CTabletContextInfo* info = &g_arrTCI.m_pData[i];
                result = g_pIInkObject->MapTabletRect(info->m_tabletId, &rect, &g_rcTabletInInk);
            }
            ++i;
        } while (--count);
    }
}

// FUNCTION: INKBALL 0x0100c307
long __stdcall CSink::CursorDown(unsigned long context, unsigned long cursorId, unsigned long reservedFlags,
                                 unsigned long packetCount, unsigned char* packets) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::CursorDown", &result);
    CTabletContextInfo* info = GetTabletContextInfo(context);
    if (info)
    {
        unsigned int index = info->m_packetStatusIndex;
        if (index < packetCount / 4)
        {
            unsigned int value = 0;
            memcpy(&value, packets + index * 4, sizeof value);
            if ((value & info->m_barrelDownMask) != 0)
                return result;
        }
    }
    if (!AcceptInkInput() || g_tcid)
    {
        result = 0;
        return result;
    }
    m_capturingStroke = 1;
    SetCursorAttributes(cursorId);
    g_tcid = context;
    g_cid = cursorId;
    {
        int strokeCount;
        if (g_pIInkObject->GetStrokeCount(&strokeCount) >= 0 && static_cast<unsigned int>(strokeCount) >= 20)
        {
            g_pIInkObject->DeleteStrokes(0, strokeCount - 19);
            BltBoardToInk(0);
            g_pCGameBoard->m_ink->SetInkRedrawFlag();
            AddDisplayUpdateRect(g_pCGameBoard->GetPlayingAreaRect());
        }
        IInkStroke* stroke = 0;
        result = g_pIInkCollect->BeginStroke(context, cursorId, &stroke);
        if (result < 0)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x17, &g_wppGuidInk, result);
            result = E_FAIL;
        }
        else
        {
            SetCursorStroke(cursorId, stroke);
            g_pIInkCollect->AddPackets(cursorId, packetCount, packets);
            result = 0;
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100c466
long __stdcall CSink::SystemEvent(unsigned long context, unsigned long cursorId, unsigned short eventCode,
                                  tagSYSTEM_EVENT_DATA data) throw()
{
    long result = 0;
    Helpers::CLogBlock block("CSink::SystemEvent", &result);
    if (eventCode == 0x15 && g_tcid == context && g_cid == cursorId)
    {
        CTabletContextInfo* info = GetTabletContextInfo(g_tcid);
        if (info)
            info->m_eventSink->CursorUp(g_tcid, g_cid, 0, 0, 0);
        int strokeCount;
        if (g_pIInkObject->GetStrokeCount(&strokeCount) >= 0 && strokeCount > 0)
        {
            g_pIInkObject->DeleteStrokes(strokeCount - 1, 1);
            BltBoardToInk(0);
            g_pCGameBoard->m_ink->SetInkRedrawFlag();
            AddDisplayUpdateRect(g_pCGameBoard->GetPlayingAreaRect());
        }
    }
    result = 0;
    return 0;
}

// FUNCTION: INKBALL 0x0100c6a8
void __stdcall CleanupTabletContexts()
{
    Helpers::CLogBlock block("CleanupTabletContexts", 0);
    for (int i = 0; i < g_arrTCI.m_nSize; ++i)
    {
        ITabletArea* area = g_arrTCI.m_pData[i].m_tabletArea;
        if (area)
        {
            area->Release();
            g_arrTCI.m_pData[i].m_tabletArea = 0;
        }
        CSink* object = g_arrTCI.m_pData[i].m_eventSink;
        if (object)
        {
            object->Release();
            g_arrTCI.m_pData[i].m_eventSink = 0;
        }
    }
    g_arrTCI.SetSize(0, -1);
}

// FUNCTION: INKBALL 0x0100c739
void CInk::Cleanup()
{
    Helpers::CLogBlock block("CInk::Cleanup", 0);
    if (g_softwareInkMode)
    {
        SoftwareInkReset();
        g_softwareInkMode = false;
    }
    if (g_pTabletManager)
        g_pTabletManager->Release();
    g_pTabletManager = 0;
    CleanupTabletContexts();
    if (g_pIInkObject)
        g_pIInkObject->Release();
    g_pIInkObject = 0;
    if (g_pIInkCollect)
        g_pIInkCollect->Release();
    g_pIInkCollect = 0;
    if (g_pIRenderInk)
        g_pIRenderInk->Release();
    g_pIRenderInk = 0;
    if (g_pIRenderingContext)
        g_pIRenderingContext->Release();
    g_pIRenderingContext = 0;
    if (g_pIInkManager)
        g_pIInkManager->Release();
    g_pIInkManager = 0;
    FreeCursorStroke();
}

// FUNCTION: INKBALL 0x0100c7f7
long CInk::Init()
{
    long result = 0;
    Helpers::CLogBlock block("CInk::Init", &result);
    m_acceptInput = 1;
    CleanupTabletContexts();
    result = CoCreateInstance(_CLSID_TpcPlatformManager, 0, CLSCTX_INPROC_SERVER, _IID_IInkManager,
                              reinterpret_cast<void**>(&g_pIInkManager));
    if (result < 0)
    {
        g_pIInkManager = SoftwareInkManager();
        g_softwareInkMode = true;
        result = 0;
    }
    if (result >= 0)
    {
        result = g_pIInkManager->Initialize();
        if (result >= 0)
        {
            result = g_pIInkManager->GetInkObject(&g_pIInkObject);
            if (result >= 0)
            {
                result = g_pIInkObject->QueryInterface(_IID_IRenderInk, reinterpret_cast<void**>(&g_pIRenderInk));
                if (result >= 0)
                {
                    result = g_pIInkObject->QueryInterface(_IID_IInkCollect, reinterpret_cast<void**>(&g_pIInkCollect));
                    if (result >= 0)
                    {
                        result = g_pIInkObject->SetInkSpace(&g_rcInkSpace);
                        result = g_pIInkObject->CreateRenderingContext(const_cast<tagXFORM*>(&g_identityTransform), 0,
                                                                       &g_pIRenderingContext);
                        if (result >= 0)
                        {
                            result = g_pIRenderingContext->SetWindowRects(&g_rcInkSpace, &g_rcClient);
                            result = g_pIInkManager->QueryInterface(_IID_ITabletManager,
                                                                    reinterpret_cast<void**>(&g_pTabletManager));
                            if (result >= 0)
                            {
                                unsigned int tabletCount = 0;
                                result = g_pTabletManager->GetTabletCount(&tabletCount);
                                if (result >= 0)
                                {
                                    for (unsigned int i = 0; i < tabletCount && result >= 0; ++i)
                                    {
                                        ITablet* tablet = 0;
                                        result = g_pTabletManager->GetTablet(i, &tablet);
                                        if (result >= 0)
                                        {
                                            CTabletContextInfo info;
                                            info.Clear();
                                            IUnknown* eventSink = 0;
                                            try
                                            {
                                                info.m_eventSink = new CSink();
                                            }
                                            catch (...)
                                            {
                                                if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(
                                                                              &WPP_GLOBAL_Control) &&
                                                    (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                                    WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidInk);
                                                result = E_OUTOFMEMORY;
                                            }
                                            if (info.m_eventSink)
                                            {
                                                info.m_eventSink->AddRef();
                                                result = info.m_eventSink->QueryInterface(
                                                    _IID_ITabletEventSink, reinterpret_cast<void**>(&eventSink));
                                                if (result >= 0)
                                                {
                                                    int* contextData = 0;
                                                    result = tablet->CreateContext(g_hWnd, 0, 0, 0, 1,
                                                                                   &info.m_tabletArea, &info.m_tabletId,
                                                                                   &contextData, eventSink);
                                                    if (result >= 0)
                                                    {
                                                        TabletPacketProperties* properties = 0;
                                                        result = tablet->GetPacketProperties(&properties);
                                                        if (result >= 0)
                                                        {
                                                            info.m_packetStatusIndex =
                                                                static_cast<int>(properties->statusWordIndex);
                                                            if (properties->count)
                                                            {
                                                                unsigned int idx = 0;
                                                                do
                                                                {
                                                                    if (!memcmp(_GUID_BARRELDOWN,
                                                                                &properties->properties[idx],
                                                                                sizeof(GUID)))
                                                                        info.m_barrelDownMask = 1 << idx;
                                                                    ++idx;
                                                                } while (idx < properties->count);
                                                            }
                                                            CoTaskMemFree(properties);
                                                        }
                                                        info.m_contextData = *contextData;
                                                        result = g_pIInkObject->SetTabletContext(info.m_tabletId,
                                                                                                 contextData);
                                                        CoTaskMemFree(contextData);
                                                        tagRECT tabletRect;
                                                        info.m_tabletArea->GetTabletRect(&tabletRect);
                                                        result = g_pIInkObject->MapTabletRect(
                                                            info.m_tabletId, &tabletRect, &g_rcTabletInInk);
                                                        m_redrawFlag = 0;
                                                        m_modifiedFlag = 0;
                                                        result = g_arrTCI.SetAtGrow(g_arrTCI.m_nSize, info);
                                                        if (result < 0)
                                                        {
                                                            if (WPP_GLOBAL_Control !=
                                                                    reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(
                                                                        &WPP_GLOBAL_Control) &&
                                                                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                                                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xC,
                                                                         &g_wppGuidInk, result);
                                                        }
                                                    }
                                                    else if (WPP_GLOBAL_Control !=
                                                                 reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(
                                                                     &WPP_GLOBAL_Control) &&
                                                             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                                    {
                                                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xD, &g_wppGuidInk,
                                                                 result);
                                                    }
                                                    if (eventSink)
                                                    {
                                                        eventSink->Release();
                                                        eventSink = 0;
                                                    }
                                                }
                                                else
                                                {
                                                    if (WPP_GLOBAL_Control !=
                                                            reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(
                                                                &WPP_GLOBAL_Control) &&
                                                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xB, &g_wppGuidInk,
                                                                 result);
                                                    info.m_eventSink->Release();
                                                }
                                            }
                                            tablet->Release();
                                        }
                                        else if (WPP_GLOBAL_Control !=
                                                     reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                        {
                                            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xE, &g_wppGuidInk, result);
                                        }
                                    }
                                }
                                else if (WPP_GLOBAL_Control !=
                                             reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                         (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                {
                                    WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xF, &g_wppGuidInk, result);
                                }
                            }
                            else if (WPP_GLOBAL_Control !=
                                         reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                     (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            {
                                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x10, &g_wppGuidInk, result);
                            }
                        }
                        else if (WPP_GLOBAL_Control !=
                                     reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        {
                            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x11, &g_wppGuidInk, result);
                        }
                    }
                    else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    {
                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x12, &g_wppGuidInk, result);
                    }
                }
                else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                         (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                {
                    WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x13, &g_wppGuidInk, result);
                }
            }
            else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                     (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            {
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x14, &g_wppGuidInk, result);
            }
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x15, &g_wppGuidInk, result);
        }
    }
    else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
    {
        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x16, &g_wppGuidInk, result);
    }
    return result;
}

// FUNCTION: INKBALL 0x0100cd1b
CInk::~CInk()
{
    Helpers::CLogBlock block("CInk::~CInk", 0);
    Cleanup();
}

// FUNCTION: INKBALL 0x0100cd60
void CMovingObject::GetMovementRect(tagRECT* rect)
{
    Helpers::CLogBlock block("CMovingObject::GetMovementRect", 0);
    int width = m_width;
    if (width <= m_previousWidth)
        width = m_previousWidth;
    int rightWidth = width + 2;
    int height = m_height;
    if (height <= m_previousHeight)
        height = m_previousHeight;
    int bottomHeight = height + 2;
    if (m_x < m_previousX)
    {
        rect->left = static_cast<int>(m_x);
        rect->right = rightWidth + static_cast<int>(m_previousX);
    }
    else
    {
        rect->left = static_cast<int>(m_previousX);
        rect->right = rightWidth + static_cast<int>(m_x);
    }
    if (m_y < m_previousY)
    {
        rect->top = static_cast<int>(m_y);
        rect->bottom = bottomHeight + static_cast<int>(m_previousY);
    }
    else
    {
        rect->top = static_cast<int>(m_previousY);
        rect->bottom = bottomHeight + static_cast<int>(m_y);
    }
}

// FUNCTION: INKBALL 0x0100ce20
BOOL __stdcall ReadRegValueDWORD(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, DWORD& data)
{
    Helpers::CLogBlock block("ReadRegValueDWORD", 0);
    HKEY resultKey;
    DWORD type;
    BOOL success = 0;
    DWORD size = 4;
    long openResult = Helpers::RegOpenKeyExW(hKey, subKey, 0, KEY_READ, &resultKey, 0);
    if (openResult == 0)
    {
        long queryResult =
            Helpers::RegQueryValueExW(resultKey, valueName, 0, &type, reinterpret_cast<BYTE*>(&data), &size, 0);
        if (queryResult == 0)
            success = 1;
        Helpers::RegCloseKey(resultKey, 0);
    }
    return success;
}

// FUNCTION: INKBALL 0x0100cea3
BOOL __stdcall WriteRegValueDWORD(HKEY hKey, const wchar_t* subKey, const wchar_t* valueName, DWORD data)
{
    Helpers::CLogBlock block("WriteRegValueDWORD", 0);
    HKEY resultKey;
    BOOL success = 0;
    long openResult = Helpers::RegOpenKeyExW(hKey, subKey, 0, KEY_READ | KEY_WRITE, &resultKey, 0);
    if (openResult == 0)
    {
        long setResult = Helpers::RegSetValueExW(resultKey, valueName, 0, 4, reinterpret_cast<BYTE*>(&data), 4, 0);
        if (setResult == 0)
            success = 1;
        Helpers::RegCloseKey(resultKey, 0);
    }
    return success;
}

// FUNCTION: INKBALL 0x0100cf1c
int __stdcall CreateInkballKey()
{
    Helpers::CLogBlock block("CreateInkballKey", 0);
    HKEY resultKey;
    int success = 0;
    long createResult = Helpers::RegCreateKeyExW(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", 0, 0, 0,
                                                 KEY_READ | KEY_WRITE, 0, &resultKey, 0, 0);
    if (createResult == 0)
    {
        success = 1;
        Helpers::RegCloseKey(resultKey, 0);
    }
    return success;
}

// FUNCTION: INKBALL 0x0100cf82
void CRegistryManager::WriteHiScore(unsigned long data)
{
    Helpers::CLogBlock block("CRegistryManager::WriteHiScore", 0);
    if (!WriteRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"HiScore", data))
    {
        CreateInkballKey();
        WriteRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"HiScore", data);
    }
}

// FUNCTION: INKBALL 0x0100cfe8
void CRegistryManager::WriteDifficulty(unsigned long data)
{
    Helpers::CLogBlock block("CRegistryManager::WriteDifficulty", 0);
    if (!WriteRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"Difficulty", data))
    {
        CreateInkballKey();
        WriteRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"Difficulty", data);
    }
}

// FUNCTION: INKBALL 0x0100d04e
unsigned long CRegistryManager::ReadHiScore()
{
    Helpers::CLogBlock block("CRegistryManager::ReadHiScore", 0);
    DWORD data;
    if (!ReadRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"HiScore", data))
    {
        CreateInkballKey();
        WriteHiScore(0x1388);
        data = 0x1388;
    }
    return data;
}

// FUNCTION: INKBALL 0x0100d0bc
unsigned long CRegistryManager::ReadDifficulty()
{
    Helpers::CLogBlock block("CRegistryManager::ReadDifficulty", 0);
    DWORD data;
    if (!ReadRegValueDWORD(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Inkball", L"Difficulty", data))
    {
        CreateInkballKey();
        WriteDifficulty(0);
        data = 0;
    }
    return data;
}

// FUNCTION: INKBALL 0x0100d125
long CScoreManager::InitSurface()
{
    long result = 0;
    Helpers::CLogBlock block("CScoreManager::InitSurface", &result);
    result = g_pDisplay->CreateSurface(&g_pScoreManagerSurface, m_width, m_height);
    return result;
}

// FUNCTION: INKBALL 0x0100d180
CScoreManager::~CScoreManager()
{
    Helpers::CLogBlock block("CScoreManager::~CScoreManager", 0);
    g_CRegistryManager.WriteHiScore(m_highScore);
}

// FUNCTION: INKBALL 0x0100d1cb
void CScoreManager::Restore()
{
    Helpers::CLogBlock block("CScoreManager::Restore", 0);
    g_pScoreManagerSurface->GetDDrawSurface()->Restore();
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100d21b
void CScoreManager::DrawToSurface()
{
    Helpers::CLogBlock block("CScoreManager::DrawToSurface", 0);
    g_pScoreManagerSurface->GetDDrawSurface()->BltFast(0, 0, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(107)), 0);
    unsigned int value = m_highScore;
    int x = m_width - 12;
    g_pScoreManagerSurface->GetDDrawSurface()->BltFast(x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(133)), 0);
    do
    {
        x -= 9;
        unsigned int digit = value % 10;
        value /= 10;
        g_pScoreManagerSurface->GetDDrawSurface()->BltFast(
            x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
            g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(digit + 123)), 0);
    } while (value > 0);
    x -= 9;
    g_pScoreManagerSurface->GetDDrawSurface()->BltFast(x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(122)), 0);
    x -= 20;
    value = m_score;
    g_pScoreManagerSurface->GetDDrawSurface()->BltFast(x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(121)), 0);
    do
    {
        x -= 9;
        unsigned int digit = value % 10;
        value /= 10;
        g_pScoreManagerSurface->GetDDrawSurface()->BltFast(
            x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
            g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(digit + 111)), 0);
    } while (value > 0);
    x -= 9;
    g_pScoreManagerSurface->GetDDrawSurface()->BltFast(x, 13, g_pGamePiecesSurface->GetDDrawSurface(),
                                                       g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(110)), 0);
    AddDisplayUpdateRect(&m_displayRect);
}

// FUNCTION: INKBALL 0x0100d429
void CScoreManager::IncrementScore(int amount)
{
    Helpers::CLogBlock block("CScoreManager::IncrementScore", 0);
    m_score += amount;
    if (m_score >= m_highScore)
        m_highScore = m_score;
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100d47b
void CScoreManager::ResetScore()
{
    Helpers::CLogBlock block("CScoreManager::ResetScore", 0);
    m_score = 0;
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100d4be
CScoreManager::CScoreManager()
{
    Helpers::CLogBlock block("CScoreManager::CScoreManager", 0);
    m_screenX = 104;
    m_screenY = 0;
    m_width = 341;
    m_height = 42;
    m_displayRect.left = 104;
    m_displayRect.top = 0;
    m_displayRect.right = 445;
    m_displayRect.bottom = 42;
    if (InitSurface() < 0)
        throw std::bad_alloc();
    g_pScoreManagerSurface->Clear(0);
    m_score = 0;
    m_highScore = g_CRegistryManager.ReadHiScore();
}

// FUNCTION: INKBALL 0x0100d561
long CTileManager::InitSurface()
{
    long result = 0;
    Helpers::CLogBlock block("CTileManager::InitSurface", &result);
    result = g_pDisplay->CreateSurface(&g_pTileManagerSurface, m_width, m_height);
    return result;
}

// FUNCTION: INKBALL 0x0100d5bc
void CTileManager::Restore()
{
    Helpers::CLogBlock block("CTileManager::Restore", 0);
    g_pTileManagerSurface->GetDDrawSurface()->Restore();
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100d60c
void CTileManager::DrawToSurface()
{
    Helpers::CLogBlock block("CTileManager::DrawToSurface", 0);
    g_pTileManagerSurface->GetDDrawSurface()->BltFast(0, 0, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(108)), 0);
    if (m_tileCount > 0x63u)
    {
        g_pTileManagerSurface->GetDDrawSurface()->BltFast(14, 18, g_pGamePiecesSurface->GetDDrawSurface(),
                                                          g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(144)),
                                                          0);
    }
    else
    {
        unsigned int value = m_tileCount;
        int x = 14;
        do
        {
            unsigned int remainder = value % 10;
            value /= 10;
            unsigned int digit = remainder + 134;
            g_pTileManagerSurface->GetDDrawSurface()->BltFast(
                x, 18, g_pGamePiecesSurface->GetDDrawSurface(),
                g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(digit)), 0);
            x -= 9;
        } while (value > 0);
    }
    AddDisplayUpdateRect(&m_displayRect);
}

// FUNCTION: INKBALL 0x0100d727
void CTileManager::SetTiles(unsigned int value)
{
    Helpers::CLogBlock block("CTileManager::SetTiles", 0);
    if (!value)
    {
        m_awardedScore = 0;
    }
    else
    {
        unsigned int diff = value - m_awardedScore;
        unsigned int divisor = m_pointsPerTile;
        if (diff >= divisor)
        {
            m_tileCount += diff / divisor;
            m_awardedScore = divisor * (value / divisor);
            DrawToSurface();
        }
    }
}

// FUNCTION: INKBALL 0x0100d795
void CTileManager::ResetTileCount()
{
    Helpers::CLogBlock block("CTileManager::ResetTileCount", 0);
    m_tileCount = 0;
    m_awardedScore = 0;
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100d7dc
int CTileManager::GetTileCount()
{
    Helpers::CLogBlock block("CTileManager::GetTileCount", 0);
    unsigned int count = m_tileCount;
    if (count > 0)
    {
        m_tileCount = count - 1;
        DrawToSurface();
        return 1;
    }
    return 0;
}

// FUNCTION: INKBALL 0x0100d82f
CTileManager::CTileManager()
{
    Helpers::CLogBlock block("CTileManager::CTileManager", 0);
    m_screenX = 445;
    m_screenY = 0;
    m_width = 42;
    m_height = 42;
    m_displayRect.left = 445;
    m_displayRect.top = 0;
    m_displayRect.right = 487;
    m_displayRect.bottom = 42;
    if (InitSurface() < 0)
        throw std::bad_alloc();
    m_tileCount = 0;
    m_awardedScore = 0;
    m_pointsPerTile = 1600;
}

// FUNCTION: INKBALL 0x0100d8c1
long CTimeManager::InitSurface()
{
    long result = 0;
    Helpers::CLogBlock block("CTimeManager::InitSurface", &result);
    result = g_pDisplay->CreateSurface(&g_pTimeManagerSurface, m_width, m_height);
    return result;
}

// FUNCTION: INKBALL 0x0100d91c
void CTimeManager::Restore()
{
    Helpers::CLogBlock block("CTimeManager::Restore", 0);
    g_pTimeManagerSurface->GetDDrawSurface()->Restore();
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(0, 0, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(109)), 0);
    unsigned int x = static_cast<unsigned int>(m_width) - dwLeftDrawDif - 9;
    unsigned int timeValue = m_time / 1000;
    unsigned int y = dwTopDrawLoc;
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(158)), 0);
    if (timeValue <= 999)
    {
        unsigned int value = timeValue;
        for (int i = 0; i < 3; ++i)
        {
            unsigned int digit = value % 10;
            value /= 10;
            x -= dwTimeDigitWidth;
            if (m_showDigits == 0)
            {
                g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                    x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                    g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157)), 0);
            }
            else
            {
                g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                    x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                    g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(digit + 146)), 0);
            }
        }
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            x -= 9;
            g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156)), 0);
        }
    }
    x -= 9;
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(145)), 0);
}

// FUNCTION: INKBALL 0x0100db28
void CTimeManager::SetTime(unsigned int value)
{
    Helpers::CLogBlock block("CTimeManager::SetTime", 0);
    m_timeExpired = 0;
    m_time = value;
    DrawToSurface();
}

// FUNCTION: INKBALL 0x0100db73
unsigned int CTimeManager::GetTime()
{
    Helpers::CLogBlock block("CTimeManager::GetTime", 0);
    return m_time;
}

// FUNCTION: INKBALL 0x0100dba1
void CTimeManager::DrawToSurface()
{
    Helpers::CLogBlock block("CTimeManager::DrawToSurface", 0);
    tagRECT rect;
    unsigned int time = m_time / 1000;
    unsigned int x = static_cast<unsigned int>(m_width) - dwLeftDrawDif - 9;
    unsigned int y = dwTopDrawLoc;
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(158)), 0);
    if (time <= 999)
    {
        unsigned int value = time;
        for (int i = 0; i < 3; ++i)
        {
            unsigned int digit = value % 10;
            value /= 10;
            x -= dwTimeDigitWidth;
            if (m_showDigits == 0)
            {
                if (g_aTimeDigits[i] != 157)
                {
                    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                        x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                        g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157)), 0);
                    g_aTimeDigits[i] = 157;
                    rect.left = x + m_screenX;
                    rect.right = rect.left + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157))->right -
                                 g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157))->left;
                    rect.top = y + m_screenY;
                    rect.bottom = rect.top + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157))->bottom -
                                  g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(157))->top;
                    AddDisplayUpdateRect(&rect);
                }
            }
            else
            {
                unsigned int bitmap = digit + 146;
                if (g_aTimeDigits[i] != bitmap)
                {
                    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                        x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                        g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(bitmap)), 0);
                    rect.left = m_screenX + x;
                    g_aTimeDigits[i] = bitmap;
                    rect.right = rect.left + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(bitmap))->right -
                                 g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(bitmap))->left;
                    rect.top = y + m_screenY;
                    rect.bottom = rect.top + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(bitmap))->bottom -
                                  g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(bitmap))->top;
                    AddDisplayUpdateRect(&rect);
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < 3; ++i)
        {
            x -= 9;
            if (g_aTimeDigits[i] != 156)
            {
                g_pTimeManagerSurface->GetDDrawSurface()->BltFast(
                    x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                    g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156)), 0);
                g_aTimeDigits[i] = 156;
                rect.left = x + m_screenX;
                rect.right = rect.left + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156))->right -
                             g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156))->left;
                rect.top = y + m_screenY;
                rect.bottom = rect.top + g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156))->bottom -
                              g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(156))->top;
                AddDisplayUpdateRect(&rect);
            }
        }
    }
    x -= 9;
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(x, y, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(145)), 0);
}

// FUNCTION: INKBALL 0x0100def3
void CTimeManager::UpdateObject(unsigned int time)
{
    Helpers::CLogBlock block("CTimeManager::UpdateObject", 0);
    int changed = 0;
    if (m_timerRunning)
    {
        if (m_timeExpired)
        {
            KillPlayer(DEATH_REASON_TIME_EXPIRED);
        }
        else if (m_time != static_cast<unsigned int>(-1))
        {
            if (m_time <= time)
            {
                m_time = 0;
                m_showDigits = 1;
            }
            else
            {
                m_time -= time;
                if (m_time < 0x2af8)
                {
                    m_blinkElapsed += time;
                    m_secondElapsed += time;
                    if (m_blinkElapsed >= 0x14d)
                    {
                        m_showDigits = m_showDigits == 0;
                        m_blinkElapsed = 0;
                        changed = 1;
                    }
                    if (m_secondElapsed >= 0x3e8)
                        m_secondElapsed = 0;
                }
            }
        }
        if (m_time >= 1000 || m_timeExpired)
        {
            m_timeExpired = 0;
            if (changed == 1 || m_time / 1000 != g_dwLastTime / 1000)
                DrawToSurface();
        }
        else
        {
            m_showDigits = 1;
            m_timeExpired = 1;
            DrawToSurface();
        }
        g_dwLastTime = m_time;
    }
}

// FUNCTION: INKBALL 0x0100dfe2
CTimeManager::CTimeManager()
{
    long result = 0;
    Helpers::CLogBlock block("CTimeManager::CTimeManager", &result);
    m_screenX = 486;
    m_screenY = 0;
    m_width = 58;
    m_height = 42;
    m_displayRect.left = 486;
    m_displayRect.top = 0;
    m_displayRect.right = 544;
    m_displayRect.bottom = 42;
    dwTimeDigitWidth = 9;
    dwTopDrawLoc = 13;
    dwLeftDrawDif = 3;
    if (InitSurface() < 0)
        throw std::bad_alloc();
    g_pTimeManagerSurface->GetDDrawSurface()->BltFast(0, 0, g_pGamePiecesSurface->GetDDrawSurface(),
                                                      g_CBitmapRects.GetBitmapRect(static_cast<BITMAP_RECT>(109)), 0);
    m_time = static_cast<unsigned int>(-1);
    m_blinkElapsed = 0;
    m_secondElapsed = 0;
    m_showDigits = 1;
    m_timerRunning = 0;
}

// FUNCTION: INKBALL 0x0100e0d7
int CSurface::IsColorKeyed()
{
    Helpers::CLogBlock block("CSurface::IsColorKeyed", 0);
    return m_colorKeyed;
}

// FUNCTION: INKBALL 0x0100e108
BOOL __stdcall fPortraitMode()
{
    Helpers::CLogBlock block("fPortraitMode", 0);
    BOOL result = 0;
    DEVMODEW devMode = {0};
    devMode.dmSize = sizeof(devMode);
    if (EnumDisplaySettingsExW(0, ENUM_CURRENT_SETTINGS, &devMode, 6) && (devMode.dmFields & DM_DISPLAYORIENTATION))
    {
        if (devMode.dmDisplayOrientation == DMDO_90 || devMode.dmDisplayOrientation == DMDO_270)
            result = 1;
    }
    else
    {
        int height = Helpers::GetSystemMetrics(SM_CYSCREEN, 0);
        result = Helpers::GetSystemMetrics(SM_CXSCREEN, 0) < height;
    }
    return result;
}

// FUNCTION: INKBALL 0x0100e1cd
CDisplay::CDisplay()
{
    Helpers::CLogBlock block("CDisplay::CDisplay", 0);
    m_directDraw = 0;
    m_frontBuffer = 0;
    m_backBuffer = 0;
    m_extraBuffer = 0;
    m_inkBuffer = 0;
    m_boardBuffer = 0;
}

// FUNCTION: INKBALL 0x0100e213
long CDisplay::DestroyObjects()
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::DestroyObjects", &result);
    if (m_boardBuffer)
    {
        m_boardBuffer->Release();
        m_boardBuffer = 0;
    }
    if (m_inkBuffer)
    {
        m_inkBuffer->Release();
        m_inkBuffer = 0;
    }
    if (m_extraBuffer)
    {
        m_extraBuffer->Release();
        m_extraBuffer = 0;
    }
    if (m_backBuffer)
    {
        m_backBuffer->Release();
        m_backBuffer = 0;
    }
    if (m_frontBuffer)
    {
        m_frontBuffer->Release();
        m_frontBuffer = 0;
    }
    if (m_directDraw)
    {
        result = m_directDraw->SetCooperativeLevel(m_hWnd, 8);
        if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidLog, result);
        if (m_directDraw)
        {
            m_directDraw->Release();
            m_directDraw = 0;
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100e2f6
long CDisplay::Present(tagRECT* lprcSrc)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::Present", &result);
    tagRECT rcSrc;
    tagRECT rcDst;
    tagRECT rcDest;
    if (!m_frontBuffer || !m_backBuffer)
    {
        result = E_POINTER;
        return result;
    }
    if (lprcSrc)
    {
        if (!m_windowed)
        {
            result = E_NOTIMPL;
            return result;
        }
        CopyRect(&rcDst, lprcSrc);
        OffsetRect(&rcDst, m_windowRect.left, m_windowRect.top);
        IntersectRect(&rcSrc, &rcDst, &m_windowRect);
        CopyRect(&rcDst, &rcSrc);
        OffsetRect(&rcDst, -m_windowRect.left, -m_windowRect.top);
        rcDest.left = m_windowRect.left + static_cast<unsigned int>(static_cast<double>(rcDst.left) / dSizeFactor);
        rcDest.top = m_windowRect.top + static_cast<unsigned int>(static_cast<double>(rcDst.top) / dSizeFactor);
        rcDest.right =
            rcDest.left + static_cast<unsigned int>(static_cast<double>(rcSrc.right - rcSrc.left) / dSizeFactor);
        rcDest.bottom =
            rcDest.top + static_cast<unsigned int>(static_cast<double>(rcSrc.bottom - rcSrc.top) / dSizeFactor);
        result = m_frontBuffer->Blt(&rcDest, m_backBuffer, &rcDst, kDdbltWait, 0);
        return result;
    }
    while (true)
    {
        if (m_windowed)
        {
            rcDest.left = m_windowRect.left;
            rcDest.top = m_windowRect.top;
            rcDest.right =
                m_windowRect.left +
                static_cast<unsigned int>(static_cast<double>(m_windowRect.right - m_windowRect.left) / dSizeFactor);
            rcDest.bottom =
                m_windowRect.top +
                static_cast<unsigned int>(static_cast<double>(m_windowRect.bottom - m_windowRect.top) / dSizeFactor);
            result = m_frontBuffer->Blt(&rcDest, m_backBuffer, 0, kDdbltWait, 0);

            if (result == kDderrInvalidRect && dSizeFactor == 1.0)
            {
                DDSURFACEDESC2 surface = {};
                surface.dwSize = sizeof(surface);
                if (m_frontBuffer->GetSurfaceDesc(&surface) < 0)
                    return result;

                RECT screen = {0, 0, static_cast<LONG>(surface.dwWidth), static_cast<LONG>(surface.dwHeight)};
                RECT visible;
                if (!IntersectRect(&visible, &rcDest, &screen))
                    return S_OK;
                RECT source = visible;
                OffsetRect(&source, -rcDest.left, -rcDest.top);
                result = m_frontBuffer->Blt(&visible, m_backBuffer, &source, kDdbltWait, 0);
            }
        }
        else
        {
            result = m_frontBuffer->Flip(0, 0);
        }
        if (result == kDderrSurfaceLost)
            return result;
        if (result != kDderrWasStillDrawing)
            return result;
    }
}

// FUNCTION: INKBALL 0x0100e4c4
long CDisplay::Blt(unsigned long x, unsigned long y, IDirectDrawSurface7* surface, tagRECT* rect, unsigned long flags)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::Blt", &result);
    if (!m_backBuffer)
    {
        result = E_POINTER;
        return result;
    }
    result = m_backBuffer->BltFast(x, y, surface, rect, flags);
    return result;
}

// FUNCTION: INKBALL 0x0100e530
long CDisplay::Blt(unsigned long x, unsigned long y, CSurface* surface, tagRECT* rect)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::Blt", &result);
    CSurface* pSurface = surface;
    if (!pSurface)
        result = E_INVALIDARG;
    if (pSurface->IsColorKeyed())
        result = Blt(x, y, pSurface->GetDDrawSurface(), rect, 1);
    else
        result = Blt(x, y, pSurface->GetDDrawSurface(), rect, 0);
    return result;
}

// FUNCTION: INKBALL 0x0100e5ae
long CDisplay::BltToBoard(unsigned long x, unsigned long y, CSurface* surface, tagRECT* rect)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::BltToBoard", &result);
    CSurface* pSurface = surface;
    if (!pSurface)
        result = E_INVALIDARG;
    if (pSurface->IsColorKeyed())
        result = m_boardBuffer->BltFast(x, y, pSurface->GetDDrawSurface(), rect, 1);
    else
        result = m_boardBuffer->BltFast(x, y, pSurface->GetDDrawSurface(), rect, 0);
    return result;
}

// FUNCTION: INKBALL 0x0100e630
long CDisplay::Clear(unsigned long color)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::Clear", &result);
    if (!m_boardBuffer)
    {
        result = E_POINTER;
        return result;
    }
    DDBLTFX fx;
    memset(&fx, 0, sizeof(fx));
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = color;
    result = m_backBuffer->Blt(0, 0, 0, kDdbltColorFill, &fx);
    return result;
}

// FUNCTION: INKBALL 0x0100e6b4
long CDisplay::ClearInk(tagRECT* rect, int)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::ClearInk", &result);
    if (!m_inkBuffer)
    {
        result = E_POINTER;
        return result;
    }
    result = m_inkBuffer->Blt(rect, m_boardBuffer, rect, kDdbltWait, 0);
    return result;
}

// FUNCTION: INKBALL 0x0100e721
long CDisplay::BltInk(tagRECT* rect)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::BltInk", &result);
    if (!m_backBuffer || !m_inkBuffer)
    {
        result = E_POINTER;
        return result;
    }
    result = m_backBuffer->Blt(rect, m_inkBuffer, rect, kDdbltWait, 0);
    return result;
}

// FUNCTION: INKBALL 0x0100e796
int CDisplay::SetPalette(IDirectDrawPalette* palette)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::SetPalette", &result);
    if (!m_frontBuffer)
    {
        result = E_POINTER;
        return result;
    }
    result = m_frontBuffer->SetPalette(palette);
    return result;
}

// FUNCTION: INKBALL 0x0100e7f6
long CDisplay::CreatePaletteFromBitmap(IDirectDrawPalette** palette, const wchar_t* name)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::CreatePaletteFromBitmap", &result);
    if (!m_directDraw || !name || !palette)
    {
        result = E_INVALIDARG;
        return result;
    }
    *palette = 0;
    PALETTEENTRY entries[256];
    HRSRC resource = Helpers::FindResourceW(0, name, MAKEINTRESOURCEW(2), 0);
    if (resource)
    {
        void* loaded = Helpers::LoadResource(0, resource, 0);
        void* locked = LockResource(loaded);
        if (!locked)
        {
            result = E_FAIL;
            return result;
        }
        BITMAPINFOHEADER* header = static_cast<BITMAPINFOHEADER*>(locked);
        unsigned char* src = static_cast<unsigned char*>(locked) + header->biSize;
        unsigned int count;
        if (header->biSize < 0x28 || header->biBitCount > 8)
        {
            count = 0;
        }
        else
        {
            count = header->biClrUsed;
            if (!count)
                count = 1u << header->biBitCount;
        }
        for (unsigned int i = 0; i < count && i < 256; ++i)
        {
            entries[i].peRed = src[4 * i + 2];
            entries[i].peGreen = src[4 * i + 1];
            entries[i].peBlue = src[4 * i];
            entries[i].peFlags = 0;
        }
        result = m_directDraw->CreatePalette(4, entries, palette, 0);
        if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x1C, &g_wppGuidLog, result);
        return result;
    }
    HANDLE file = CreateFileW(name, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
    if (file == reinterpret_cast<HANDLE>(-1))
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            long error = GetLastError();
            if (error > 0)
                error = (error & 0xFFFF) | 0x80070000;
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x1D, &g_wppGuidLog, error);
        }
        result = E_FAIL;
        return result;
    }
    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;
    DWORD bytesRead;
    if (!ReadFile(file, &fileHeader, 0xE, &bytesRead, 0) || bytesRead != 0xE)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            long error = GetLastError();
            if (error > 0)
                error = (error & 0xFFFF) | 0x80070000;
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x1E, &g_wppGuidLog, error);
        }
        Helpers::CloseHandle(file, 0);
        result = E_FAIL;
        return result;
    }
    if (!ReadFile(file, &infoHeader, 0x28, &bytesRead, 0) || bytesRead != 0x28)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            long error = GetLastError();
            if (error > 0)
                error = (error & 0xFFFF) | 0x80070000;
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x1F, &g_wppGuidLog, error);
        }
        Helpers::CloseHandle(file, 0);
        result = E_FAIL;
        return result;
    }
    if (!ReadFile(file, entries, 0x400, &bytesRead, 0) || bytesRead != 0x400)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            long error = GetLastError();
            if (error > 0)
                error = (error & 0xFFFF) | 0x80070000;
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x20, &g_wppGuidLog, error);
        }
        Helpers::CloseHandle(file, 0);
        result = E_FAIL;
        return result;
    }
    Helpers::CloseHandle(file, 0);
    unsigned int count = 0;
    if (infoHeader.biSize == 0x28 && infoHeader.biBitCount <= 8)
    {
        count = infoHeader.biClrUsed;
        if (!count)
            count = 1u << infoHeader.biBitCount;
    }
    for (unsigned int i = 0; i < count && i < 256; ++i)
    {
        unsigned char temp = entries[i].peBlue;
        entries[i].peBlue = entries[i].peRed;
        entries[i].peRed = temp;
    }
    result = m_directDraw->CreatePalette(4, entries, palette, 0);
    if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x21, &g_wppGuidLog, result);
    return result;
}

// FUNCTION: INKBALL 0x0100eb98
long CDisplay::UpdateBounds()
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::UpdateBounds", &result);
    if (m_windowed)
    {
        Helpers::GetClientRect(m_hWnd, &m_windowRect, 0);
        ClientToScreen(m_hWnd, reinterpret_cast<POINT*>(&m_windowRect.left));
        ClientToScreen(m_hWnd, reinterpret_cast<POINT*>(&m_windowRect.right));
        if (m_windowRect.left > m_windowRect.right)
        {
            LONG left = m_windowRect.left;
            m_windowRect.left = m_windowRect.right;
            m_windowRect.right = left;
        }
    }
    else
    {
        SetRect(&m_windowRect, 0, 0, Helpers::GetSystemMetrics(SM_CXSCREEN, 0),
                Helpers::GetSystemMetrics(SM_CYSCREEN, 0));
    }
    return result;
}

// FUNCTION: INKBALL 0x0100ec2e
unsigned long CDisplay::ConvertGDIColor(unsigned long color)
{
    unsigned long result = 0;
    Helpers::CLogBlock block("CDisplay::ConvertGDIColor", 0);
    if (!m_inkBuffer)
        return result;
    HDC hdc;
    unsigned long pixel = 0xFFFFFFFF;
    COLORREF oldColor;
    if (color != 0xFFFFFFFF)
    {
        long hr = m_inkBuffer->GetDC(&hdc);
        if (hr == 0)
        {
            oldColor = GetPixel(hdc, 0, 0);
            SetPixel(hdc, 0, 0, color);
            m_inkBuffer->ReleaseDC(hdc);
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x22, &g_wppGuidLog, hr);
        }
    }
    DDSURFACEDESC2 desc;
    desc.dwSize = sizeof(desc);
    long lockResult = m_inkBuffer->Lock(0, &desc, 1, 0);
    if (lockResult == 0)
    {
        pixel = *static_cast<const unsigned long*>(desc.lpSurface);
        if (desc.ddpfPixelFormat.dwBitCount < 0x20)
            pixel &= (1u << desc.ddpfPixelFormat.dwBitCount) - 1;
        m_inkBuffer->Unlock(0);
    }
    if (color != 0xFFFFFFFF)
    {
        long hr = m_inkBuffer->GetDC(&hdc);
        if (hr == 0)
        {
            SetPixel(hdc, 0, 0, oldColor);
            m_inkBuffer->ReleaseDC(hdc);
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x23, &g_wppGuidLog, hr);
        }
    }
    result = pixel;
    return result;
}

// FUNCTION: INKBALL 0x0100ed86
CSurface::CSurface()
{
    Helpers::CLogBlock block("CSurface::CSurface", 0);
    m_surface = 0;
    m_colorKeyed = 0;
}

// FUNCTION: INKBALL 0x0100edbb
CSurface::~CSurface()
{
    Helpers::CLogBlock block("CSurface::~CSurface", 0);
    if (m_surface)
    {
        m_surface->Release();
        m_surface = 0;
    }
}

// FUNCTION: INKBALL 0x0100ee02
long CSurface::Create(IDirectDraw7* directDraw, DDSURFACEDESC2* desc)
{
    long result = 0;
    Helpers::CLogBlock block("CSurface::Create", &result);
    result = directDraw->CreateSurface(desc, &m_surface, 0);
    if (result >= 0)
    {
        m_desc.dwSize = sizeof(m_desc);
        result = m_surface->GetSurfaceDesc(&m_desc);
        if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x24, &g_wppGuidLog, result);
    }
    else
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x25, &g_wppGuidLog, result);
    }
    return result;
}

// FUNCTION: INKBALL 0x0100eebb
long CSurface::Clear(unsigned long color)
{
    long result = 0;
    Helpers::CLogBlock block("CSurface::Clear", &result);
    if (!m_surface)
    {
        result = E_POINTER;
        return result;
    }
    DDBLTFX fx;
    memset(&fx, 0, sizeof(fx));
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = color;
    result = m_surface->Blt(0, 0, 0, kDdbltColorFill, &fx);
    return result;
}

// FUNCTION: INKBALL 0x0100ef3d
long CSurface::DrawBitmap(HBITMAP h, unsigned long xSrc, unsigned long ySrc, unsigned long wSrc, unsigned long hSrc)
{
    long result = 0;
    Helpers::CLogBlock block("CSurface::DrawBitmap", &result);
    if (!h || !m_surface)
    {
        result = E_INVALIDARG;
        return result;
    }
    result = m_surface->Restore();
    if (result < 0)
        return result;
    DDSURFACEDESC2 desc;
    desc.dwSize = sizeof(desc);
    m_surface->GetSurfaceDesc(&desc);
    if (desc.ddpfPixelFormat.dwFlags == 4)
    {
        result = E_NOTIMPL;
        return result;
    }
    HDC hdcSrc = Helpers::CreateCompatibleDC(0, 0);
    if (hdcSrc)
    {
        Helpers::SelectObject(hdcSrc, h, 0);
        BITMAP bitmap;
        Helpers::GetObjectW(h, sizeof(bitmap), &bitmap, 0);
        if (!wSrc)
            wSrc = bitmap.bmWidth;
        if (!hSrc)
            hSrc = bitmap.bmHeight;
        HDC hdcDest;
        result = m_surface->GetDC(&hdcDest);
        if (result >= 0)
        {
            StretchBlt(hdcDest, 0, 0, desc.dwWidth, desc.dwHeight, hdcSrc, xSrc, ySrc, wSrc, hSrc, SRCCOPY);
            result = m_surface->ReleaseDC(hdcDest);
            if (result < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x26, &g_wppGuidLog, result);
        }
        else
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x27, &g_wppGuidLog, result);
        }
        Helpers::DeleteDC(hdcSrc, 0);
    }
    else
    {
        long error = GetLastError();
        if (error > 0)
            error = (error & 0xffff) | 0x80070000;
        result = error;
    }
    return result;
}

// FUNCTION: INKBALL 0x0100f0d2
unsigned long CSurface::ConvertGDIColor(unsigned long color)
{
    unsigned long result = 0;
    Helpers::CLogBlock block("CSurface::ConvertGDIColor", 0);
    if (!m_surface)
        return result;
    HDC hdc;
    unsigned long pixel = 0xFFFFFFFF;
    COLORREF oldColor;
    if (color != 0xFFFFFFFF)
    {
        long hr = m_surface->GetDC(&hdc);
        if (hr == 0)
        {
            oldColor = GetPixel(hdc, 0, 0);
            SetPixel(hdc, 0, 0, color);
            m_surface->ReleaseDC(hdc);
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x2B, &g_wppGuidLog, hr);
        }
    }
    DDSURFACEDESC2 desc;
    desc.dwSize = sizeof(desc);
    long lockResult = m_surface->Lock(0, &desc, 1, 0);
    if (lockResult == 0)
    {
        pixel = *static_cast<const unsigned long*>(desc.lpSurface);
        if (desc.ddpfPixelFormat.dwBitCount < 0x20)
            pixel &= (1u << desc.ddpfPixelFormat.dwBitCount) - 1;
        m_surface->Unlock(0);
    }
    if (color != 0xFFFFFFFF)
    {
        long hr = m_surface->GetDC(&hdc);
        if (hr == 0)
        {
            SetPixel(hdc, 0, 0, oldColor);
            m_surface->ReleaseDC(hdc);
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x2C, &g_wppGuidLog, hr);
        }
    }
    result = pixel;
    return result;
}

// FUNCTION: INKBALL 0x0100f223
CDisplay::~CDisplay()
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::~CDisplay", &result);
    result = DestroyObjects();
}

// FUNCTION: INKBALL 0x0100f271
long CDisplay::CreateWindowedDisplay(HWND hWnd, unsigned long xRight, unsigned long yBottom)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::CreateWindowedDisplay", &result);
    DestroyObjects();
    result = DirectDrawCreateEx(0, reinterpret_cast<void**>(&m_directDraw), _IID_IDirectDraw7, 0);
    if (result >= 0)
    {
        result = m_directDraw->SetCooperativeLevel(hWnd, 8);
        if (result >= 0)
        {
            tagRECT rc;
            IDirectDrawClipper* clipper;
            SetRect(&rc, 0, 0, xRight, yBottom);
            AdjustWindowRectEx(&rc, GetWindowLongW(hWnd, GWL_STYLE), GetMenu(hWnd) != 0,
                               GetWindowLongW(hWnd, GWL_EXSTYLE));
            Helpers::SetWindowPos(hWnd, 0, 0, 0, rc.right - rc.left, rc.bottom - rc.top,
                                  SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE, 0);
            Helpers::SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE, 0);
            tagRECT workArea;
            Helpers::SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0, 0);
            Helpers::GetWindowRect(hWnd, &rc, 0);
            if (rc.left < workArea.left)
                rc.left = workArea.left;
            if (rc.top < workArea.top)
                rc.top = workArea.top;
            Helpers::SetWindowPos(hWnd, 0, rc.left, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE, 0);
            DDSURFACEDESC2 desc;
            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            desc.dwFlags = 1;
            desc.ddsCaps.dwCaps = kDdscapsPrimarySurface;
            result = m_directDraw->CreateSurface(&desc, &m_frontBuffer, 0);
            if (result >= 0)
            {
                desc.dwWidth = xRight;
                desc.dwFlags = 7;
                desc.ddsCaps.dwCaps = kDdscapsOffscreenPlain;
                desc.dwHeight = yBottom;
                if (fPortraitMode())
                    desc.ddsCaps.dwCaps |= kDdscapsSystemMemory;
                result = m_directDraw->CreateSurface(&desc, &m_backBuffer, 0);
                if (result >= 0)
                {
                    result = m_directDraw->CreateSurface(&desc, &m_inkBuffer, 0);
                    if (result >= 0)
                    {
                        result = m_directDraw->CreateSurface(&desc, &m_boardBuffer, 0);
                        if (result >= 0)
                        {
                            result = m_directDraw->CreateClipper(0, &clipper, 0);
                            if (result >= 0)
                            {
                                result = clipper->SetHWnd(0, hWnd);
                                if (result >= 0)
                                {
                                    result = m_frontBuffer->SetClipper(clipper);
                                    if (result >= 0)
                                    {
                                        m_hWnd = hWnd;
                                        m_windowed = 1;
                                        UpdateBounds();
                                    }
                                    else if (WPP_GLOBAL_Control !=
                                                 reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                    {
                                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x10, &g_wppGuidLog, result);
                                    }
                                }
                                else if (WPP_GLOBAL_Control !=
                                             reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                         (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                                {
                                    WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x11, &g_wppGuidLog, result);
                                }
                                clipper->Release();
                            }
                            else if (WPP_GLOBAL_Control !=
                                         reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                     (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                            {
                                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x12, &g_wppGuidLog, result);
                            }
                        }
                        else if (WPP_GLOBAL_Control !=
                                     reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        {
                            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x13, &g_wppGuidLog, result);
                        }
                    }
                    else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    {
                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x14, &g_wppGuidLog, result);
                    }
                }
                else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                         (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                {
                    WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x15, &g_wppGuidLog, result);
                }
            }
            else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                     (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            {
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x16, &g_wppGuidLog, result);
            }
        }
        else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                 (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x17, &g_wppGuidLog, result);
        }
    }
    else if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
             (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
    {
        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x18, &g_wppGuidLog, result);
    }
    return result;
}

// FUNCTION: INKBALL 0x0100f624
long CDisplay::CreateSurfaceFromBitmap(CSurface** surface, wchar_t* name, unsigned long width, unsigned long height)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::CreateSurfaceFromBitmap", &result);
    if (!name || !surface)
    {
        result = E_INVALIDARG;
        return result;
    }
    if (!m_directDraw)
    {
        result = E_UNEXPECTED;
        return result;
    }
    *surface = 0;
    HANDLE ho = Helpers::LoadImageW(GetModuleHandleW(0), name, 0, width, height, 0x2000, 0);
    if (!ho)
    {
        ho = Helpers::LoadImageW(0, name, 0, width, height, 0x2010, &result);
        if (result < 0)
            return result;
    }
    BITMAP bitmap;
    Helpers::GetObjectW(ho, sizeof(bitmap), &bitmap, 0);
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwWidth = bitmap.bmWidth;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = 7;
    desc.ddsCaps.dwCaps = kDdscapsOffscreenPlain;
    desc.dwHeight = bitmap.bmHeight;
    try
    {
        *surface = new CSurface();
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x1A, &g_wppGuidLog);
        result = E_OUTOFMEMORY;
    }
    if (result < 0 || (result = (*surface)->Create(m_directDraw, &desc)) < 0 ||
        (result = (*surface)->DrawBitmap(static_cast<HBITMAP>(ho), 0, 0, 0, 0)) < 0)
    {
        if (*surface)
        {
            delete *surface;
            *surface = 0;
        }
    }
    Helpers::DeleteObject(ho, 0);
    return result;
}

// FUNCTION: INKBALL 0x0100f7ea
long CSurface::SetColorKey(unsigned long color)
{
    long result = 0;
    Helpers::CLogBlock block("CSurface::SetColorKey", &result);
    if (!m_surface)
    {
        result = E_POINTER;
        return result;
    }
    m_colorKeyed = 1;
    DDCOLORKEY key;
    key.dwColorSpaceLowValue = ConvertGDIColor(color);
    key.dwColorSpaceHighValue = ConvertGDIColor(color);
    result = m_surface->SetColorKey(kDdckeySrcBlt, &key);
    return result;
}

// FUNCTION: INKBALL 0x0100f86f
long CDisplay::CreateSurface(CSurface** surface, unsigned long width, unsigned long height)
{
    long result = 0;
    Helpers::CLogBlock block("CDisplay::CreateSurface", &result);
    if (!surface)
    {
        result = E_INVALIDARG;
        return result;
    }
    if (!m_directDraw)
    {
        result = E_UNEXPECTED;
        return result;
    }
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwWidth = width;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = 7;
    desc.ddsCaps.dwCaps = kDdscapsOffscreenPlain;
    desc.dwHeight = height;
    if (fPortraitMode())
        desc.ddsCaps.dwCaps |= kDdscapsSystemMemory;
    try
    {
        *surface = new CSurface();
    }
    catch (...)
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x19, &g_wppGuidLog);
        result = E_OUTOFMEMORY;
    }
    if (result >= 0)
    {
        result = (*surface)->Create(m_directDraw, &desc);
        if (result < 0)
        {
            if (*surface)
            {
                delete *surface;
                *surface = 0;
            }
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x01010b71
extern "C" WPP_TRACE_CONTROL_BLOCK* __stdcall WPP_INIT_CONTROL_ARRAY(WPP_TRACE_CONTROL_BLOCK* block)
{
    block->m_loggerLow = 0;
    block->m_next = &WPP_MAIN_CB[1];
    block->m_initialized = 1;
    block->m_traceLevel = 2;
    block->m_controlFlags = 0;
    block->m_traceEnableFlags = 0;
    ++block;
    block->m_loggerLow = 0;
    block->m_next = 0;
    block->m_initialized = 1;
    block->m_traceLevel = 2;
    block->m_controlFlags = 0;
    block->m_traceEnableFlags = 0;
    return block;
}

// FUNCTION: INKBALL 0x01010bb3
extern "C" unsigned long __stdcall WppControlCallback(WMIDPREQUESTCODE requestCode, void* requestContext,
                                                      unsigned long* bufferSize, void* buffer)
{
    WPP_TRACE_CONTROL_BLOCK* block = reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(requestContext);
    WPP_TRACE_CONTROL_BLOCK* target = block;
    TRACEHANDLE traceLoggerHandle;
    unsigned long traceEnableFlags;
    unsigned char traceEnableLevel;
    *bufferSize = 0;
    switch (requestCode)
    {
    case WMI_ENABLE_EVENTS:
        traceLoggerHandle = GetTraceLoggerHandle(buffer);
        traceEnableLevel = static_cast<unsigned char>(GetTraceEnableLevel(traceLoggerHandle));
        traceEnableFlags = GetTraceEnableFlags(traceLoggerHandle);
        break;
    case WMI_DISABLE_EVENTS:
        traceLoggerHandle = 0;
        traceEnableFlags = 0;
        traceEnableLevel = 0;
        break;
    default:
        return 87;
    }
    if ((block->m_controlFlags & 1) != 0 && block->m_handleBlock)
    {
        block->m_handleBlock->m_loggerHandle = traceLoggerHandle;
        block->m_handleBlock->m_level = traceEnableLevel;
        block->m_handleBlock->m_traceEnableFlags = traceEnableFlags;
    }
    else
    {
        if ((block->m_controlFlags & 2) != 0)
        {
            WPP_TRACE_CONTROL_BLOCK* alternate = block->m_alternate;
            if (alternate)
                target = alternate;
        }
        target->m_loggerHandle = traceLoggerHandle;
        target->m_traceLevel = traceEnableLevel;
        target->m_traceEnableFlags = traceEnableFlags;
    }
    return 0;
}

// FUNCTION: INKBALL 0x01010c5c
extern "C" void __stdcall WppInitUm(const wchar_t*)
{
    WPP_TRACE_CONTROL_BLOCK* block = WPP_GLOBAL_Control;
    const GUID** pGuids = WPP_REGISTRATION_GUIDS;
    while (block)
    {
        const GUID* guid = *pGuids;
        TRACE_GUID_REGISTRATION traceGuidReg;
        traceGuidReg.RegHandle = 0;
        ++pGuids;
        traceGuidReg.Guid = guid;
        RegisterTraceGuidsW(WppControlCallback, block, guid, 1, &traceGuidReg, 0, 0, &block->m_registrationHandle);
        block = block->m_next;
    }
}

// FUNCTION: INKBALL 0x01010caa
extern "C" void __stdcall WppCleanupUm()
{
    WPP_TRACE_CONTROL_BLOCK* block = WPP_GLOBAL_Control;
    if (block != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control))
    {
        while (block)
        {
            if (block->m_registrationHandle)
            {
                UnregisterTraceGuids(block->m_registrationHandle);
                block->m_registrationHandle = 0;
            }
            block = block->m_next;
        }
        WPP_GLOBAL_Control = reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control);
    }
}

namespace
{
long __stdcall EnableCompatibilityClassicWisp(GUID)
{
    return 0;
}

class CompatibilityClassicWisp : public IClassicWisp
{
  public:
    CompatibilityClassicWisp() : m_references(1) {}
    virtual long __stdcall QueryInterface(const GUID& riid, void** object)
    {
        if (!object)
            return E_POINTER;
        *object = this;
        AddRef();
        (void)riid;
        return 0;
    }
    virtual unsigned long __stdcall AddRef()
    {
        return ++m_references;
    }
    virtual unsigned long __stdcall Release()
    {
        unsigned long references = --m_references;
        if (!references)
            delete this;
        return references;
    }
    virtual long __stdcall GetEnablingFunction(void* out)
    {
        if (!out)
            return E_POINTER;
        void** functions = static_cast<void**>(out);
        functions[0] = reinterpret_cast<void*>(&EnableCompatibilityClassicWisp);
        functions[1] = 0;
        return 0;
    }

  private:
    unsigned long m_references;
};
}

// FUNCTION: INKBALL 0x01010cef
int __stdcall EnableClassicWispWithPtr(IUnknown** ppv)
{
    int result = 1;
    void* functions[2] = {0, 0};
    *ppv = 0;
    if (CoCreateInstance(CLSID_ClassicW, 0, CLSCTX_ALL, _IID_IUnknown, reinterpret_cast<void**>(ppv)) < 0)
    {
        *ppv = reinterpret_cast<IUnknown*>(new CompatibilityClassicWisp());
    }
    if (!*ppv)
    {
        result = 0;
    }
    else if ((reinterpret_cast<IClassicWisp*>(*ppv))->GetEnablingFunction(functions) < 0)
    {
        result = 0;
    }
    else if ((reinterpret_cast<long(__stdcall*)(GUID)>(functions[0]))(CLSID_EnablingKey) < 0)
    {
        result = 0;
    }
    return result;
}

// FUNCTION: INKBALL 0x01010d54
void __stdcall _WinSqmDWORDEvent(const _EVENT_DESCRIPTOR* descriptor, GUID* guid, unsigned long value1,
                                 unsigned long value2)
{
    struct EventDataDescriptor
    {
        __int64 ptr;
        unsigned long size;
        unsigned long reservedField;
    };
    EventDataDescriptor data[3] = {0};
    if (WinSqmEventEnabled(descriptor, guid))
    {
        GUID* actualGuid = guid ? guid : &g_winSqmGuidDefault;
        data[0].ptr = reinterpret_cast<__int64>(actualGuid);
        data[1].ptr = reinterpret_cast<__int64>(&value1);
        data[2].ptr = reinterpret_cast<__int64>(&value2);
        data[0].size = 16;
        data[0].reservedField = 0;
        data[1].size = 4;
        data[1].reservedField = 0;
        data[2].size = 4;
        data[2].reservedField = 0;
        WinSqmEventWrite(descriptor, 3, data);
    }
}

// FUNCTION: INKBALL 0x01010dd9
void __stdcall SetMenuChecks(HWND hWnd) throw()
{
    Helpers::CLogBlock block("SetMenuChecks", 0);
    HMENU menu = GetMenu(hWnd);
    UINT id;
    if (g_menuDifficulty == 0)
        id = CommandDifficultyBeginner;
    else if (g_menuDifficulty == 1)
        id = CommandDifficultyNovice;
    else if (g_menuDifficulty == 2)
        id = CommandDifficultyIntermediate;
    else if (g_menuDifficulty == 3)
        id = CommandDifficultyAdvanced;
    else if (g_menuDifficulty == 4)
        id = CommandDifficultyExpert;
    else
        return;
    CheckMenuItem(menu, id, MF_CHECKED);
    iLastChecked = id;
}

// FUNCTION: INKBALL 0x01010e5a
void __stdcall DispError(HWND hWnd, unsigned int uID, unsigned int textID)
{
    Helpers::CLogBlock block("DispError", 0);
    WCHAR text[4096];
    WCHAR caption[64];
    Helpers::LoadStringW(0, uID, caption, 0x40, 0);
    Helpers::LoadStringW(0, textID, text, 0x1000, 0);
    MessageBoxW(hWnd, text, caption, MB_OK | MB_ICONERROR);
}

// FUNCTION: INKBALL 0x01010f15
void __stdcall ExitBadCommandLine(HWND hWnd)
{
    Helpers::CLogBlock block("ExitBadCommandLine", 0);
    DispError(hWnd, StringErrorCaption, StringBadCommandLine);
    exit(0);
}

// FUNCTION: INKBALL 0x01010f54
int __stdcall CanRunInkball(int* reason)
{
    Helpers::CLogBlock block("CanRunInkball", 0);
    int result = CTabLicense::CanRunInkball();
    if (result)
    {
        int value = 0;
        long queryResult = TabUtils::TabQueryPolicyValue(L"DisableInkball", 0, &value, 0);
        if (queryResult >= 0 && value)
            result = 0;
        if (reason)
            *reason = 0;
    }
    else if (reason)
    {
        *reason = 1;
    }
    return result;
}

// FUNCTION: INKBALL 0x01010fcf
DWORD __stdcall InkBallRecovery(PVOID)
{
    Helpers::CLogBlock block("InkBallRecovery", 0);
    return 0;
}

#define STRSAFE_IGNORE_NULLS 0x00000100
#define STRSAFE_FILL_BEHIND_NULL 0x00000200
#define STRSAFE_FILL_ON_FAILURE 0x00000400
#define STRSAFE_NULL_ON_FAILURE 0x00000800
#define STRSAFE_NO_TRUNCATION 0x00001000
#define STRSAFE_VALID_FLAGS 0x00001FFF
#define STRSAFE_GET_FILL_PATTERN(x) (static_cast<unsigned int>(((x) & 0x000000FF)))
#define STRSAFE_E_INVALID_PARAMETER (static_cast<long>(E_INVALIDARG))
#define STRSAFE_E_INSUFFICIENT_BUFFER (static_cast<long>(0x8007007A))
#define STRSAFE_MAX_CCH 2147483647

static __inline long __stdcall StringValidateDestW(const wchar_t* pszDest, unsigned int cchDest, unsigned int cchMax)
{
    long hr = 0;
    if ((cchDest == 0) || (cchDest > cchMax))
        hr = STRSAFE_E_INVALID_PARAMETER;
    return hr;
}

static __inline long __stdcall StringExValidateDestW(const wchar_t* pszDest, unsigned int cchDest, unsigned int cchMax,
                                                     unsigned long dwFlags)
{
    long hr = 0;
    if (dwFlags & STRSAFE_IGNORE_NULLS)
    {
        if (((pszDest == 0) && (cchDest != 0)) || (cchDest > cchMax))
            hr = STRSAFE_E_INVALID_PARAMETER;
    }
    else
    {
        hr = StringValidateDestW(pszDest, cchDest, cchMax);
    }
    return hr;
}

static __inline long __stdcall StringExValidateSrcW(const wchar_t** ppszSrc, unsigned int* pcchToRead,
                                                    unsigned int cchMax, unsigned long dwFlags)
{
    long hr = 0;
    if (pcchToRead && (*pcchToRead >= cchMax))
    {
        hr = STRSAFE_E_INVALID_PARAMETER;
    }
    else if ((dwFlags & STRSAFE_IGNORE_NULLS) && (*ppszSrc == 0))
    {
        *ppszSrc = L"";
        if (pcchToRead)
            *pcchToRead = 0;
    }
    return hr;
}

static __inline long __stdcall StringVPrintfWorkerW(wchar_t* pszDest, unsigned int cchDest,
                                                    unsigned int* pcchNewDestLength, const wchar_t* pszFormat,
                                                    va_list argList)
{
    const int written = _vsnwprintf_s(pszDest, cchDest, _TRUNCATE, pszFormat, argList);
    if (pcchNewDestLength)
        *pcchNewDestLength = written < 0 ? cchDest - 1 : static_cast<unsigned int>(written);
    return written < 0 ? STRSAFE_E_INSUFFICIENT_BUFFER : S_OK;
}

static __inline long __stdcall StringExHandleFillBehindNullW(wchar_t* pszDestEnd, unsigned int cbRemaining,
                                                             unsigned long dwFlags)
{
    if (cbRemaining > sizeof(wchar_t))
        memset(pszDestEnd + 1, STRSAFE_GET_FILL_PATTERN(dwFlags), cbRemaining - sizeof(wchar_t));
    return 0;
}

__declspec(noinline) static long __stdcall StringExHandleOtherFlagsW(wchar_t* pszDest, unsigned int cbDest,
                                                                     unsigned int cchOriginalDestLength,
                                                                     wchar_t** ppszDestEnd, unsigned int* pcchRemaining,
                                                                     unsigned long dwFlags)
{
    unsigned int cchDest = cbDest / sizeof(wchar_t);

    if ((cchDest > 0) && (dwFlags & STRSAFE_NO_TRUNCATION))
    {
        wchar_t* pszOriginalDestEnd;
        pszOriginalDestEnd = pszDest + cchOriginalDestLength;
        *ppszDestEnd = pszOriginalDestEnd;
        *pcchRemaining = cchDest - cchOriginalDestLength;
        *pszOriginalDestEnd = L'\0';
    }

    if (dwFlags & STRSAFE_FILL_ON_FAILURE)
    {
        memset(pszDest, STRSAFE_GET_FILL_PATTERN(dwFlags), cbDest);
        if (STRSAFE_GET_FILL_PATTERN(dwFlags) == 0)
        {
            *ppszDestEnd = pszDest;
            *pcchRemaining = cchDest;
        }
        else if (cchDest > 0)
        {
            wchar_t* pszDestEnd;
            pszDestEnd = pszDest + cchDest - 1;
            *ppszDestEnd = pszDestEnd;
            *pcchRemaining = 1;
            *pszDestEnd = L'\0';
        }
    }

    if ((cchDest > 0) && (dwFlags & STRSAFE_NULL_ON_FAILURE))
    {
        *ppszDestEnd = pszDest;
        *pcchRemaining = cchDest;
        *pszDest = L'\0';
    }

    return 0;
}

// FUNCTION: INKBALL 0x010110af
long __cdecl StringCchPrintfExW(wchar_t* buffer, unsigned int cchDest, wchar_t** destEndOut, unsigned int* remainingOut,
                                unsigned long flags, const wchar_t* format, ...)
{
    long result;

    result = StringExValidateDestW(buffer, cchDest, STRSAFE_MAX_CCH, flags);
    if (result >= 0)
    {
        wchar_t* destEnd = buffer;
        unsigned int remaining = cchDest;

        result = StringExValidateSrcW(&format, 0, STRSAFE_MAX_CCH, flags);
        if (result >= 0)
        {
            if (flags & (~STRSAFE_VALID_FLAGS))
            {
                result = STRSAFE_E_INVALID_PARAMETER;
                if (cchDest != 0)
                    *buffer = L'\0';
            }
            else if (cchDest == 0)
            {
                if (*format != L'\0')
                {
                    if (buffer == 0)
                        result = STRSAFE_E_INVALID_PARAMETER;
                    else
                        result = STRSAFE_E_INSUFFICIENT_BUFFER;
                }
            }
            else
            {
                unsigned int newDestLength = 0;
                va_list argList;
                va_start(argList, format);
                result = StringVPrintfWorkerW(buffer, cchDest, &newDestLength, format, argList);
                va_end(argList);
                destEnd = buffer + newDestLength;
                remaining = cchDest - newDestLength;
                if ((result >= 0) && (flags & STRSAFE_FILL_BEHIND_NULL) && (remaining > 1))
                {
                    unsigned int cbRemaining;
                    cbRemaining = remaining * sizeof(wchar_t);
                    StringExHandleFillBehindNullW(destEnd, cbRemaining, flags);
                }
            }
        }
        else
        {
            if (cchDest != 0)
                *buffer = L'\0';
        }

        if ((result < 0) && (flags & (STRSAFE_NO_TRUNCATION | STRSAFE_FILL_ON_FAILURE | STRSAFE_NULL_ON_FAILURE)) &&
            (cchDest != 0))
        {
            unsigned int cbDest;
            cbDest = cchDest * sizeof(wchar_t);
            StringExHandleOtherFlagsW(buffer, cbDest, 0, &destEnd, &remaining, flags);
        }

        if ((result >= 0) || (result == STRSAFE_E_INSUFFICIENT_BUFFER))
        {
            if (destEndOut)
                *destEndOut = destEnd;
            if (remainingOut)
                *remainingOut = remaining;
        }
    }

    return result;
}

struct IHelp
{
    virtual long __stdcall QueryInterface(const GUID& riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall ShowHelp(OLECHAR* url) = 0;
};

// FUNCTION: INKBALL 0x01011210
LRESULT __stdcall MainWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    Helpers::CLogBlock block("MainWndProc", 0);
    HMENU menu = GetMenu(hWnd);
    union
    {
        tagRECT rect;
        TRACKMOUSEEVENT tme;
    } scratch;
    switch (Msg)
    {
    case WM_NCACTIVATE:
        if (g_pCGameManager && !g_fLastPauseFromMenu)
            g_pCGameManager->m_boardActive = wParam != 0;
        if (!g_fMouseInside)
        {
            scratch.tme.cbSize = sizeof(scratch.tme);
            scratch.tme.dwFlags = TME_LEAVE;
            scratch.tme.hwndTrack = hWnd;
            scratch.tme.dwHoverTime = 0;
            g_fMouseInside = 1;
            TrackMouseEvent(&scratch.tme);
        }
        break;
    case WM_LBUTTONDOWN:
        if (g_softwareInkMode)
        {
            RECT client;
            GetClientRect(hWnd, &client);
            int x = static_cast<short> LOWORD(lParam);
            int y = static_cast<short> HIWORD(lParam);
            if (x >= 0 && y >= 0 && x < client.right && y < client.bottom && AcceptInkInput() && BoardIsActive())
            {
                SoftwareInkBeginStroke(x, y, hWnd);
                return 0;
            }
        }
        break;
    case WM_LBUTTONUP:
        if (SoftwareInkIsCapturing())
        {
            RECT client;
            GetClientRect(hWnd, &client);
            int x = static_cast<short> LOWORD(lParam);
            int y = static_cast<short> HIWORD(lParam);
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            if (x >= client.right)
                x = client.right - 1;
            if (y >= client.bottom)
                y = client.bottom - 1;
            SoftwareInkEndStroke(x, y);
            return 0;
        }
        break;
    case WM_CAPTURECHANGED:
        if (SoftwareInkIsCapturing() && reinterpret_cast<HWND>(lParam) != hWnd)
            SoftwareInkCancelCapture();
        break;
    case WM_MOUSEMOVE:
        if (SoftwareInkIsCapturing())
        {
            RECT client;
            GetClientRect(hWnd, &client);
            int x = static_cast<short> LOWORD(lParam);
            int y = static_cast<short> HIWORD(lParam);
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            if (x >= client.right)
                x = client.right - 1;
            if (y >= client.bottom)
                y = client.bottom - 1;
            SoftwareInkMoveStroke(x, y);
        }
        if (!g_fMouseInside)
        {
            scratch.tme.cbSize = sizeof(scratch.tme);
            scratch.tme.dwFlags = TME_LEAVE;
            scratch.tme.hwndTrack = hWnd;
            scratch.tme.dwHoverTime = 0;
            g_fMouseInside = 1;
            TrackMouseEvent(&scratch.tme);
        }
        break;
    case WM_RBUTTONDOWN:
        g_pCGameManager->DropWallTile(static_cast<short> LOWORD(lParam), static_cast<short> HIWORD(lParam));
        break;
    case WM_ENTERMENULOOP:
        g_pCGameManager->m_boardActive = 0;
        break;
    case WM_EXITMENULOOP:
        g_pCGameManager->UpdateTime();
        if (!g_pCGameManager->m_menuPaused)
            g_pCGameManager->m_boardActive = 1;
        break;
    case WM_TIMER:
        g_pCGameManager->UpdateTime();
        break;
    case WM_MOUSELEAVE:
        g_fMouseInside = 0;
        break;
    case WM_QUERYNEWPALETTE:
        g_pCGameBoard->QueryNewPallete();
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case CommandExit:
            Helpers::PostMessageW(hWnd, WM_CLOSE, 0, 0, 0);
            return 0;
        case CommandNewGame:
            KillPlayer(DEATH_REASON_RESTART);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            InvalidateRect(hWnd, 0, 0);
            return 0;
        case CommandDifficultyBeginner:
            CheckMenuItem(menu, iLastChecked, MF_UNCHECKED);
            iLastChecked = CommandDifficultyBeginner;
            CheckMenuItem(menu, CommandDifficultyBeginner, MF_CHECKED);
            g_CBoardManager.SetDifficulty(BOARD_DIFFICULTY_BEGINNER);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            return 0;
        case CommandDifficultyNovice:
            CheckMenuItem(menu, iLastChecked, MF_UNCHECKED);
            iLastChecked = CommandDifficultyNovice;
            CheckMenuItem(menu, CommandDifficultyNovice, MF_CHECKED);
            g_CBoardManager.SetDifficulty(BOARD_DIFFICULTY_NOVICE);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            return 0;
        case CommandDifficultyIntermediate:
            CheckMenuItem(menu, iLastChecked, MF_UNCHECKED);
            iLastChecked = CommandDifficultyIntermediate;
            CheckMenuItem(menu, CommandDifficultyIntermediate, MF_CHECKED);
            g_CBoardManager.SetDifficulty(BOARD_DIFFICULTY_INTERMEDIATE);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            return 0;
        case CommandDifficultyAdvanced:
            CheckMenuItem(menu, iLastChecked, MF_UNCHECKED);
            iLastChecked = CommandDifficultyAdvanced;
            CheckMenuItem(menu, CommandDifficultyAdvanced, MF_CHECKED);
            g_CBoardManager.SetDifficulty(BOARD_DIFFICULTY_ADVANCED);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            return 0;
        case CommandDifficultyExpert:
            CheckMenuItem(menu, iLastChecked, MF_UNCHECKED);
            iLastChecked = CommandDifficultyExpert;
            CheckMenuItem(menu, CommandDifficultyExpert, MF_CHECKED);
            g_CBoardManager.SetDifficulty(BOARD_DIFFICULTY_EXPERT);
            g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
            g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
            return 0;
        case CommandPause:
            if (g_pCGameManager->m_menuPaused)
            {
                g_pCGameManager->m_boardActive = 1;
                g_pCGameManager->m_menuPaused = 0;
                g_pCGameBoard->m_ink->m_acceptInput = 1;
                CheckMenuItem(menu, CommandPause, MF_UNCHECKED);
                g_fLastPauseFromMenu = 0;
            }
            else
            {
                g_pCGameManager->m_boardActive = 0;
                g_pCGameManager->m_menuPaused = 1;
                g_pCGameBoard->m_ink->m_acceptInput = 0;
                CheckMenuItem(menu, CommandPause, MF_CHECKED);
                g_fLastPauseFromMenu = 1;
            }
            return 0;
        case CommandHelpTopics:
        {
            IHelp* help = 0;
            long hr = CoCreateInstance(_GUID_8cec58e7_07a1_11d9_b15e_000d56bfe6ee, 0, CLSCTX_ALL,
                                       _GUID_8cec5884_07a1_11d9_b15e_000d56bfe6ee, reinterpret_cast<void**>(&help));
            if (hr >= 0)
            {
                OLECHAR* url = SysAllocString(L"mshelp://Windows/?id=c209fb0d-530b-43ce-954b-7c91aeca0013");
                if (url)
                {
                    hr = help->ShowHelp(url);
                    SysFreeString(url);
                }
                help->Release();
            }
            if (hr < 0)
                DispError(hWnd, StringErrorCaption, StringHelpFailed);
            return 0;
        }
        case CommandAbout:
        {
            WCHAR szOtherStuff[1024];
            WCHAR szApp[260];
            szOtherStuff[0] = 0;
            Helpers::LoadStringW(g_hInst, StringAppName, szApp, 0x104, 0);
            OSVERSIONINFOW versionInfo;
            memset(&versionInfo, 0, sizeof(versionInfo));
            versionInfo.dwOSVersionInfoSize = sizeof(versionInfo);
            GetVersionExW(&versionInfo);
            StringCchPrintfExW(szOtherStuff, 0x400, 0, 0, 0x100, L"%s %lu.%lu.%lu", szApp, versionInfo.dwMajorVersion,
                               versionInfo.dwMinorVersion, versionInfo.dwBuildNumber);
            HICON icon = Helpers::LoadIconW(g_hInst, MAKEINTRESOURCEW(IconApp), 0);
            ShellAboutW(hWnd, szApp, szOtherStuff, icon);
            return 0;
        }
        case CommandClearInk:
            g_pCGameBoard->m_ink->ClearInk();
            BltBoardToInk(0);
            InvalidateRect(hWnd, 0, 0);
            return 0;
        default:
            break;
        }
        break;
    case WM_MOVE:
        g_pCGameBoard->UpdateBounds();
        return 0;
    case WM_SIZE:
        if (g_pCGameManager)
        {
            if (wParam == 4 || wParam == 1)
            {
                g_pCGameManager->m_boardActive = 0;
            }
            else if (!g_pCGameManager->m_menuPaused)
            {
                g_pCGameManager->m_boardActive = 1;
            }
            g_pCGameBoard->UpdateBounds();
        }
        break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        BeginPaint(hWnd, &ps);
        g_pCGameBoard->Paint();
        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_QUIT:
    case WM_DESTROY:
        PostQuitMessage(0);
        return result;
    case WM_ERASEBKGND:
        return 0;
    case WM_GETMINMAXINFO:
    {
        MINMAXINFO* info = reinterpret_cast<MINMAXINFO*>(lParam);
        scratch.rect.left = 0;
        scratch.rect.top = 0;
        if (g_pCGameBoard)
        {
            scratch.rect.right = g_pCGameBoard->m_boardRight;
            scratch.rect.bottom = g_pCGameBoard->m_boardBottom;
            DWORD exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
            BOOL hasMenu = GetMenu(hWnd) != 0;
            DWORD style = GetWindowLongW(hWnd, GWL_STYLE);
            AdjustWindowRectEx(&scratch.rect, style, hasMenu, exStyle);
            LONG width = scratch.rect.right - scratch.rect.left;
            LONG height = scratch.rect.bottom - scratch.rect.top;
            info->ptMinTrackSize.x = width;
            info->ptMinTrackSize.y = height;
            info->ptMaxTrackSize.x = width;
            info->ptMaxTrackSize.y = height;
        }
        else
        {
            scratch.rect.right = 544;
            scratch.rect.bottom = 586;
            DWORD exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
            BOOL hasMenu = GetMenu(hWnd) != 0;
            DWORD style = GetWindowLongW(hWnd, GWL_STYLE);
            AdjustWindowRectEx(&scratch.rect, style, hasMenu, exStyle);
            info->ptMaxTrackSize.x = scratch.rect.right - scratch.rect.left;
            info->ptMaxTrackSize.y = scratch.rect.bottom - scratch.rect.top;
        }
        return 0;
    }
    case WM_DISPLAYCHANGE:
        g_pCGameBoard->m_ink->OnDisplayChange();
        break;
    default:
        break;
    }
    result = DefWindowProcW(hWnd, Msg, wParam, lParam);
    return result;
}

// FUNCTION: INKBALL 0x010118ff
int __stdcall WinInit(HINSTANCE hInstance, int nShowCmd, HWND* phWnd, HACCEL* phAccel)
{
    WNDCLASSEXW wc;
    long result = 0;
    Helpers::CLogBlock block("WinInit", &result);
    wc.cbSize = sizeof(wc);
    wc.lpszClassName = g_szAppName;
    wc.lpfnWndProc = MainWndProc;
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.hInstance = hInstance;
    wc.hIcon = Helpers::LoadIconW(hInstance, MAKEINTRESOURCEW(IconApp), 0);
    wc.hIconSm = Helpers::LoadIconW(hInstance, MAKEINTRESOURCEW(IconApp), 0);
    wc.hCursor = Helpers::LoadCursorW(0, MAKEINTRESOURCEW(kPenCursorResource), 0);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(6);
    wc.lpszMenuName = 0;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    if (!RegisterClassExW(&wc))
    {
        if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
            (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
        {
            long error = GetLastError();
            if (error > 0)
                error = (error & 0xFFFF) | 0x80070000;
            WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidMain, error);
        }
        result = E_FAIL;
        return result;
    }
    else
    {
        HACCEL accel = Helpers::LoadAcceleratorsW(hInstance, MAKEINTRESOURCEW(AcceleratorsMain));
        if (!accel)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
            {
                long error = GetLastError();
                if (error > 0)
                    error = (error & 0xFFFF) | 0x80070000;
                WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xB, &g_wppGuidMain, error);
            }
        }
        WCHAR windowText[256];
        Helpers::LoadStringW(0, StringAppName, windowText, 0x100, 0);
        tagRECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = 544;
        rect.bottom = 586;
        AdjustWindowRectEx(&rect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, TRUE, 0);
        HMENU menu = Helpers::LoadMenuW(hInstance, MAKEINTRESOURCEW(MenuMain));
        HWND window = Helpers::CreateWindowExW(0, g_szAppName, windowText, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                               CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left,
                                               rect.bottom - rect.top, 0, menu, hInstance, 0, 0);
        if (window)
        {
            *phWnd = window;
            *phAccel = accel;
        }
        else
        {
            result = E_FAIL;
            return result;
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x01011b37
#ifdef _MSC_VER
int __cdecl new_oom_handler(size_t)
#else
void new_oom_handler()
#endif
{
    Helpers::CLogBlock block("new_oom_handler", 0);
    throw std::bad_alloc();
}

// FUNCTION: INKBALL 0x01011b72
int __stdcall wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR lpCmdLine, int nShowCmd)
{
    WPP_INIT_CONTROL_ARRAY(WPP_MAIN_CB);
    WPP_REGISTRATION_GUIDS[0] = &WPP_ThisDir_CTLGUID_ControlGuid;
    WPP_REGISTRATION_GUIDS[1] = &WPP_ThisDir_CTLGUID_MobTabPerfTraceProvider;
    WPP_GLOBAL_Control = WPP_MAIN_CB;
    WppInitUm(L"TabletPC\\InkBall");
    Helpers::CLogBlock block("wWinMain", 0);
    MSG Msg;
    LARGE_INTEGER DueTime;
    HeapSetInformation(0, static_cast<HEAP_INFORMATION_CLASS>(1), 0, 0);
    int reason = 0;
    if (!CanRunInkball(&reason))
    {
        if (!reason)
            DispError(0, StringErrorCaption, StringPolicyBlocked);
        WppCleanupUm();
        return -1;
    }
    if (WinSqmIsOptedIn())
        _WinSqmDWORDEvent(&SQM_INCREMENT_DWORD, 0, 157, 1);
    SetProcessDPIAware();
    long hr = RegisterApplicationRestart(L" ", 0);
    if (hr < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
        (WPP_GLOBAL_Control->m_traceEnableFlags & 8) != 0)
        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xC, &g_wppGuidMain, hr);
    hr = RegisterApplicationRecoveryCallback(InkBallRecovery, 0, 0, 0);
    if (hr < 0 && WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
        (WPP_GLOBAL_Control->m_traceEnableFlags & 8) != 0)
        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0xD, &g_wppGuidMain, hr);
    WPARAM exitCode = static_cast<WPARAM>(-1);
    IUnknown* classic = 0;
    HANDLE hTimer = 0;
    HACCEL hAccTable = 0;
    bool comInitialized = false;
    hr = CoInitialize(0);
    comInitialized = hr >= 0;
    if (hr >= 0)
    {
        if (!EnableClassicWispWithPtr(&classic))
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 8) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xF, &g_wppGuidMain);
            DispError(0, StringErrorCaption, StringInitializationFailed);
        }
        else
        {
            g_hInst = hInstance;
            HWND mainWindow = 0;
            if (WinInit(hInstance, nShowCmd, &mainWindow, &hAccTable) >= 0)
            {
#ifdef _MSC_VER
                _set_new_handler(new_oom_handler);
#else
                std::set_new_handler(new_oom_handler);
#endif
                try
                {
                    g_pCGameManager = new CGameManager(mainWindow);
                }
                catch (...)
                {
                    if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                        WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x10, &g_wppGuidMain);
                    return 0;
                }
                if (g_pCGameManager->Init() >= 0)
                {
                    CRegistryManager* registry = &g_CRegistryManager;
                    BOARD_DIFFICULTY difficulty = static_cast<BOARD_DIFFICULTY>(registry->ReadDifficulty());
                    g_CBoardManager.SetDifficulty(difficulty);
                    if (!lpCmdLine[0])
                    {
                        g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
                    }
                    else if (lpCmdLine[0] == L'/')
                    {
                        WCHAR mode = lpCmdLine[1];
                        if (mode == L'r' || mode == L'R')
                        {
                            if (lpCmdLine[2] != L':')
                                ExitBadCommandLine(mainWindow);
                            LPWSTR name = lpCmdLine + 3;
                            if (lpCmdLine[3] == L'"')
                                name = lpCmdLine + 4;
                            LPWSTR end = &name[wcslen(name) - 1];
                            if (*end == L'"')
                                *end = 0;
                            if (!g_CBoardManager.LoadBoardFromResources(name, BoardData, iBoardSizeBytes))
                                g_CBoardManager.LoadRandomBoardFromResources(BoardData, iBoardSizeBytes);
                        }
                    }
                    if (g_pCGameManager)
                    {
                        g_pCGameManager->LoadBoard(BoardData, iBoardSizeBytes);
                        g_pCGameManager->m_boardActive = 1;
                    }
                    SetMenuChecks(mainWindow);
                    hTimer = CreateWaitableTimerW(0, 0, 0);
                    if (!hTimer &&
                        WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                    {
                        long error = GetLastError();
                        if (error > 0)
                            error = (error & 0xFFFF) | 0x80070000;
                        WPP_SF_d(WPP_GLOBAL_Control->m_loggerHandle, 0x12, &g_wppGuidMain, error);
                    }
                    DueTime.QuadPart = -150000;
                    SetWaitableTimer(hTimer, &DueTime, 0, 0, 0, 0);
                    ShowWindow(mainWindow, nShowCmd);
                    Helpers::UpdateWindow(mainWindow, 0);
                    while (MsgWaitForMultipleObjects(1, &hTimer, 0, static_cast<DWORD>(-1), QS_ALLINPUT) == 0)
                    {
                        SetWaitableTimer(hTimer, &DueTime, 0, 0, 0, 0);
                        if (g_pCGameManager)
                            g_pCGameManager->PerformGameUpdate();
                    }
                    for (;;)
                    {
                        if (!PeekMessageW(&Msg, 0, 0, 0, PM_REMOVE))
                        {
                            while (MsgWaitForMultipleObjects(1, &hTimer, 0, static_cast<DWORD>(-1), QS_ALLINPUT) == 0)
                            {
                                SetWaitableTimer(hTimer, &DueTime, 0, 0, 0, 0);
                                if (g_pCGameManager)
                                    g_pCGameManager->PerformGameUpdate();
                            }
                            continue;
                        }
                        if (Msg.message == WM_QUIT)
                        {
                            exitCode = Msg.wParam;
                            break;
                        }
                        if (!TranslateAcceleratorW(mainWindow, hAccTable, &Msg))
                        {
                            TranslateMessage(&Msg);
                            DispatchMessageW(&Msg);
                        }
                    }
                }
                else
                {
                    if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                        (WPP_GLOBAL_Control->m_traceEnableFlags & 8) != 0)
                        WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0x11, &g_wppGuidMain);
                    DispError(0, StringErrorCaption, StringInitializationFailed);
                }
            }
        }
    }
    if (hTimer)
    {
        Helpers::CloseHandle(hTimer, 0);
        hTimer = 0;
    }
    if (g_pCGameManager)
    {
        delete g_pCGameManager;
        g_pCGameManager = 0;
    }
    if (classic)
    {
        classic->Release();
        classic = 0;
    }
    if (comInitialized)
        CoUninitialize();
    WppCleanupUm();
    return static_cast<int>(exitCode);
}
