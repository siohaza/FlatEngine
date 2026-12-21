#include "inkball.h"

extern "C" GUID g_wppGuidConvert;

#include <math.h>
#include <string.h>

// FUNCTION: INKBALL 0x0100f9ba
void __stdcall NormalizeRect(tagRECT* rect)
{
    Helpers::CLogBlock block("NormalizeRect", 0);
    LONG left = rect->left;
    LONG right = rect->right;
    if (rect->left > right)
    {
        rect->left = right;
        rect->right = left;
    }
    LONG bottom = rect->bottom;
    if (rect->top > bottom)
        rect->top = bottom;
}

// FUNCTION: INKBALL 0x0100f9fd
void __stdcall ExpandRect(tagRECT* rect, long amount)
{
    Helpers::CLogBlock block("ExpandRect", 0);
    rect->top -= amount;
    rect->bottom += amount;
    rect->left -= amount;
    rect->right += amount;
}

// FUNCTION: INKBALL 0x0100fa35
int __stdcall PointInRect(int x, int y, tagRECT* rect)
{
    Helpers::CLogBlock block("PointInRect", 0);
    NormalizeRect(rect);
    return x >= rect->left && x < rect->right && y >= rect->top && y < rect->bottom;
}

// FUNCTION: INKBALL 0x0100fa98
double __stdcall sind(double angle)
{
    Helpers::CLogBlock block("sind", 0);
    return sin(angle * 0.017453277777777776);
}

// FUNCTION: INKBALL 0x0100facd
double __stdcall cosd(double angle)
{
    Helpers::CLogBlock block("cosd", 0);
    return cos(angle * 0.017453277777777776);
}

// FUNCTION: INKBALL 0x0100fb02
CBall* __stdcall GetBall(int index)
{
    Helpers::CLogBlock block("GetBall", 0);
    return g_pCGameBoard->GetBall(index);
}

// FUNCTION: INKBALL 0x0100fb4c
void __stdcall AddGameObjectToUpdateList(CGameObject* object)
{
    Helpers::CLogBlock block("AddGameObjectToUpdateList", 0);
    g_pCGameBoard->AddGameObjectToUpdateList(object);
}

// FUNCTION: INKBALL 0x0100fb92
void __stdcall AddBallToUpdateList(CBall* ball)
{
    Helpers::CLogBlock block("AddBallToUpdateList", 0);
    g_pCGameBoard->AddBallToUpdateList(ball);
}

// FUNCTION: INKBALL 0x0100fbd8
void __stdcall AddRLColoredWallToList(CBoardTileRLColored* wall)
{
    Helpers::CLogBlock block("AddRLColoredWallToList", 0);
    g_pCGameBoard->AddRLColoredWallToList(wall);
}

// FUNCTION: INKBALL 0x0100fc1e
int __stdcall GetRandomNumber(int max)
{
    Helpers::CLogBlock block("GetRandomNumber", 0);
    return g_pCGameBoard->GetRandomNumber(max);
}

// FUNCTION: INKBALL 0x0100fc68
int __stdcall CheckForBallCollisionWithBall(CBall* ball)
{
    Helpers::CLogBlock block("CheckForBallCollisionWithBall", 0);
    int result = 0;
    for (int i = 0; i < g_pCGameBoard->m_numBalls; ++i)
    {
        if (i != ball->m_ballIndex)
        {
            CBall* other = g_pCGameBoard->GetBall(i);
            if (other->m_active)
                result = ball->Collide(*other);
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100fce9
CBoardTile* __stdcall CheckForBallCollisionWithTile(CBall* ball)
{
    Helpers::CLogBlock block("CheckForBallCollisionWithTile", 0);
    double best = 1.7976931348623157e308;
    int bestIndex = -1;
    tagPOINT ballCenter;
    ball->GetCenterPoint(&ballCenter);
    tagRECT ballRect;
    ball->GetBoundingRect(&ballRect);
    CBoardTile* tiles[4];
    tagPOINT corners[4];
    tagPOINT hitPoints[4];
    tagRECT tileRect;
    tagPOINT tileCenter;
    int dy;
    tiles[0] = g_pCGameBoard->GetTile(ballRect.left, ballRect.top);
    corners[0].x = ballRect.left;
    corners[0].y = ballRect.top;
    tiles[1] = g_pCGameBoard->GetTile(ballRect.right, ballRect.top);
    corners[1].x = ballRect.right;
    corners[1].y = ballRect.top;
    tiles[2] = g_pCGameBoard->GetTile(ballRect.left, ballRect.bottom);
    corners[2].x = ballRect.left;
    corners[2].y = ballRect.bottom;
    tiles[3] = g_pCGameBoard->GetTile(ballRect.right, ballRect.bottom);
    corners[3].x = ballRect.right;
    corners[3].y = ballRect.bottom;
    for (int i = 0; i < 4; ++i)
    {
        CBoardTile* tile = tiles[i];
        if (tile->CareAboutCollisions(ball, &corners[i]) == static_cast<TILE_CARE_COLLIDE>(2))
        {
            tile->GetBoundingRect(&tileRect);
            if (ball->VerifyCollision(tileRect, hitPoints[i]))
            {
                tile->GetCenterPoint(&tileCenter);
                dy = tileCenter.y - ballCenter.y;
                double dist = sqrt(static_cast<double>(tileCenter.x - ballCenter.x) * (tileCenter.x - ballCenter.x) +
                                   static_cast<double>(tileCenter.y - ballCenter.y) * (tileCenter.y - ballCenter.y));
                if (dist < best)
                {
                    best = dist;
                    bestIndex = i;
                }
            }
        }
    }
    if (bestIndex == -1)
        return 0;
    CBoardTile* result = tiles[bestIndex];
    result->SetClosestSide(&hitPoints[bestIndex]);
    result->DeflectBall(*ball);
    return result;
}

// FUNCTION: INKBALL 0x0100fe78
CBoardTile* __stdcall CheckForBallCollisionWithNonDeflectingTile(CBall* ball)
{
    Helpers::CLogBlock block("CheckForBallCollisionWithNonDeflectingTile", 0);
    double best = 1.7976931348623157e308;
    int bestIndex = -1;
    tagPOINT ballCenter;
    ball->GetCenterPoint(&ballCenter);
    tagRECT ballRect;
    ball->GetBoundingRect(&ballRect);
    CBoardTile* tiles[4];
    tagRECT tileRect;
    tagPOINT hitPoints[4];
    tagPOINT tileCenter;
    int dy;
    tiles[0] = g_pCGameBoard->GetTile(ballRect.left, ballRect.top);
    tiles[1] = g_pCGameBoard->GetTile(ballRect.right, ballRect.top);
    tiles[2] = g_pCGameBoard->GetTile(ballRect.left, ballRect.bottom);
    tiles[3] = g_pCGameBoard->GetTile(ballRect.right, ballRect.bottom);
    tagPOINT* hitPoint = hitPoints;
    for (int i = 0; i < 4; ++i)
    {
        CBoardTile* tile = tiles[i];
        if (tile->CareAboutCollisions(ball, 0) == static_cast<TILE_CARE_COLLIDE>(1))
        {
            tile->GetBoundingRect(&tileRect);
            if (ball->VerifyCollision(tileRect, *hitPoint))
            {
                tile->GetCenterPoint(&tileCenter);
                dy = tileCenter.y - ballCenter.y;
                double dist = sqrt(static_cast<double>(tileCenter.x - ballCenter.x) * (tileCenter.x - ballCenter.x) +
                                   static_cast<double>(tileCenter.y - ballCenter.y) * (tileCenter.y - ballCenter.y));
                if (dist < best)
                {
                    best = dist;
                    bestIndex = i;
                }
            }
        }
        ++hitPoint;
    }
    if (bestIndex == -1)
        return 0;
    CBoardTile* result = tiles[bestIndex];
    result->SetClosestSide(&hitPoints[bestIndex]);
    result->DeflectBall(*ball);
    return result;
}

// FUNCTION: INKBALL 0x0100ffdd
int __stdcall InkHitTest(const tagRECT& rect)
{
    Helpers::CLogBlock block("InkHitTest", 0);
    LONG left = rect.left;
    int width = rect.right - left;
    int halfWidth = width / 2;
    LONG centerX = width / 2 + left;
    LONG top = rect.top;
    tagPOINT center;
    center.x = centerX;
    center.y = top + (rect.bottom - top) / 2;
    if (!halfWidth)
        halfWidth = 1;
    return g_pCGameBoard->m_ink->HitCircleTest(&center, halfWidth, 0);
}

// FUNCTION: INKBALL 0x0101005e
void __stdcall GetBoardRect(tagRECT* rect)
{
    Helpers::CLogBlock block("GetBoardRect", 0);
    rect->left = g_pCGameBoard->m_tileOriginX;
    rect->top = g_pCGameBoard->m_tileOriginY;
    rect->right = g_pCGameBoard->m_boardRight;
    rect->bottom = g_pCGameBoard->m_boardBottom;
}

// FUNCTION: INKBALL 0x010100c2
void __stdcall GetInkBufferHDC(HDC* hdc)
{
    long result = E_FAIL;
    Helpers::CLogBlock block("GetInkBufferHDC", &result);
    *hdc = 0;
    IDirectDrawSurface7* inkBuffer = g_pDisplay->GetInkBuffer();
    if (inkBuffer)
        result = inkBuffer->GetDC(hdc);
}

// FUNCTION: INKBALL 0x01010122
void __stdcall ReleaseInkBufferHDC(HDC hdc)
{
    long result = E_FAIL;
    Helpers::CLogBlock block("ReleaseInkBufferHDC", &result);
    IDirectDrawSurface7* inkBuffer = g_pDisplay->GetInkBuffer();
    if (inkBuffer)
        result = inkBuffer->ReleaseDC(hdc);
}

// FUNCTION: INKBALL 0x0101017e
long __stdcall BltBoardToInk(tagRECT* rect)
{
    long result = 0;
    Helpers::CLogBlock block("BltBoardToInk", &result);
    result = g_pCGameBoard->BltBoardToInk(rect, 0);
    if (result < 0)
    {
        if (result != kDderrSurfaceLost)
            return result;
        g_pCGameBoard->RestoreSurfaces();
    }
    return result;
}

// FUNCTION: INKBALL 0x010101ed
void __stdcall ShadowizeTile(CBoardTile* tile)
{
    Helpers::CLogBlock block("ShadowizeTile", 0);
    g_pCGameBoard->ShadowizeTile(tile, 0);
}

// FUNCTION: INKBALL 0x01010235
void __stdcall SetBallColor(CBall* ball, BOARD_COLOR color)
{
    Helpers::CLogBlock block("SetBallColor", 0);
    ball->m_boardColor = color;
    ball->m_bitmapRect = g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(color + 2));
}

// FUNCTION: INKBALL 0x01010288
HWND __stdcall GetMainWindowHwnd()
{
    Helpers::CLogBlock block("GetMainWindowHwnd", 0);
    return g_pCGameBoard->m_hWnd;
}

// FUNCTION: INKBALL 0x010102bc
void __stdcall ScoreBall(CBall* ball, BOARD_COLOR color)
{
    Helpers::CLogBlock block("ScoreBall", 0);
    if (color)
        g_pCGameBoard->m_scoreManager->IncrementScore(ball->GetDrainPoints());
    if (--g_pCGameBoard->m_ballsRemaining <= 0)
        g_pCGameManager->m_gameState = 2;
}

// FUNCTION: INKBALL 0x01010338
void __stdcall ScoreBreak(CBall* ball)
{
    Helpers::CLogBlock block("ScoreBreak", 0);
    g_pCGameBoard->m_scoreManager->IncrementScore(ball->GetBreakWallPoints());
}

// FUNCTION: INKBALL 0x01010389
void __stdcall KillPlayer(DEATH_REASON reason)
{
    Helpers::CLogBlock block("KillPlayer", 0);
    BOOL wasActive = g_pCGameManager->m_boardActive == 0;
    g_pCGameManager->m_boardActive = 0;
    g_pCGameManager->m_completedLevels = 0;
    g_pCGameManager->m_gameState = 0;
    wchar_t text[512];
    wchar_t caption[512];
    if (reason == DEATH_REASON_TIME_EXPIRED)
    {
        Helpers::LoadStringW(0, StringOutOfTime, text, 0x200, 0);
    }
    else if (reason == DEATH_REASON_WRONG_COLOR)
    {
        Helpers::LoadStringW(0, StringWrongHoleColor, text, 0x200, 0);
    }
    if (reason != DEATH_REASON_RESTART)
    {
        Helpers::LoadStringW(0, StringGameOver, caption, 0x200, 0);
        MessageBoxW(g_pCGameBoard->m_hWnd, text, caption, 0);
    }
    g_pCGameBoard->m_scoreManager->ResetScore();
    g_pCGameBoard->m_tileManager->ResetTileCount();
    if (reason != DEATH_REASON_RESTART)
    {
        const unsigned char* data = g_CBoardManager.GetLastLoadedBoardData();
        g_pCGameManager->LoadBoard(data, g_lastLoadedLevelSize);
        g_pCGameManager->UpdateTime();
    }
    g_pCGameBoard->m_timeManager->DrawToSurface();
    if (!wasActive)
        g_pCGameManager->m_boardActive = 1;
}

// FUNCTION: INKBALL 0x010104d7
void __stdcall LoadNextLevel()
{
    Helpers::CLogBlock block("LoadNextLevel", 0);
    int result;
    if (g_pCGameManager->m_completedLevels % 5)
        g_CBoardManager.LoadRandomBoardFromResources(Src, result);
    else
        g_CBoardManager.LoadRandomBonusBoardFromResources(Src, result);
    g_pCGameManager->LoadBoard(Src, result);
}

// FUNCTION: INKBALL 0x0101054c
void __stdcall ToggleRLWalls(BOARD_COLOR color)
{
    Helpers::CLogBlock block("ToggleRLWalls", 0);
    g_pCGameBoard->ToggleRLWalls(color);
}

// FUNCTION: INKBALL 0x01010592
int __stdcall BallOnTile(CBoardTile* tile)
{
    Helpers::CLogBlock block("BallOnTile", 0);
    return g_pCGameBoard->BallOnTile(tile);
}

// FUNCTION: INKBALL 0x010105dc
BOOL __stdcall PointIntersectsWithTileDeflect(const tagPOINT& point, const CBall* ball)
{
    Helpers::CLogBlock block("PointIntersectsWithTileDeflect", 0);
    return g_pCGameBoard->PointIntersectsWithTile(point, ball, 1);
}

// FUNCTION: INKBALL 0x0101062b
tagRECT* __stdcall GetBitmapRect(BITMAP_RECT type)
{
    Helpers::CLogBlock block("GetBitmapRect", 0);
    return g_pCGameBoard->GetBitmapRect(type);
}

// FUNCTION: INKBALL 0x01010675
void __stdcall AddDisplayUpdateRect(tagRECT* rect)
{
    Helpers::CLogBlock block("AddDisplayUpdateRect", 0);
    g_pCGameBoard->AddDisplayUpdateRect(rect);
}

// FUNCTION: INKBALL 0x010106bb
long __stdcall UpdateBoardTile(CBoardTile* tile)
{
    long result = 0;
    Helpers::CLogBlock block("UpdateBoardTile", &result);
    tagRECT rect;
    tile->GetBoundingRect(&rect);
    if (g_pCGameBoard->m_boardSize == 1)
        result = g_pDisplay->BltToBoard(static_cast<unsigned long>(tile->m_x), static_cast<unsigned long>(tile->m_y),
                                        g_pGamePiecesSurface, tile->m_bitmapRect);
    else
        result =
            g_pDisplay->GetBoardBuffer()->Blt(&rect, g_pGamePiecesSurface->GetDDrawSurface(), tile->m_bitmapRect, 0, 0);
    if (result >= 0)
    {
        result = BltBoardToInk(&rect);
        if (result >= 0)
            result = g_pDisplay->BltInk(&rect);
    }
    return result;
}

// FUNCTION: INKBALL 0x01010797
unsigned int __stdcall Round(double X)
{
    Helpers::CLogBlock block("Round", 0);
    double Y;
    if (modf(X, &Y) >= 0.5)
        return static_cast<unsigned int>(ceil(X));
    return static_cast<unsigned int>(floor(X));
}

// FUNCTION: INKBALL 0x0101080d
void __stdcall StartTimer()
{
    Helpers::CLogBlock block("StartTimer", 0);
    g_pCGameBoard->m_timeManager->m_timerRunning = 1;
}

// FUNCTION: INKBALL 0x01010844
int __stdcall AcceptInkInput()
{
    Helpers::CLogBlock block("AcceptInkInput", 0);
    return g_pCGameBoard->m_ink->m_acceptInput;
}

// FUNCTION: INKBALL 0x0101087b
int __stdcall BoardIsActive()
{
    Helpers::CLogBlock block("BoardIsActive", 0);
    return g_pCGameManager->m_boardActive;
}

// FUNCTION: INKBALL 0x010108ac
void __stdcall SetBoardActiveState(int active)
{
    Helpers::CLogBlock block("SetBoardActiveState", 0);
    g_pCGameManager->m_boardActive = active;
}

// FUNCTION: INKBALL 0x010108df
int __stdcall RectIntersectsRect(tagRECT* first, tagRECT* second)
{
    Helpers::CLogBlock block("RectIntersectsRect", 0);
    NormalizeRect(first);
    NormalizeRect(second);
    if (PointInRect(first->left, first->top, second))
        return 1;
    if (PointInRect(first->right, first->top, second))
        return 1;
    if (PointInRect(first->left, first->bottom, second))
        return 1;
    if (PointInRect(first->right, first->bottom, second))
        return 1;
    return 0;
}

// FUNCTION: INKBALL 0x0101097d
int __stdcall CheckForBallCollisionWithInk(CBall* ball)
{
    Helpers::CLogBlock block("CheckForBallCollisionWithInk", 0);
    tagPOINT center;
    ball->GetCenterPoint(&center);
    int radius = ball->m_width / 2;
    if (g_pCGameBoard->m_ink->HitCircleTest(&center, radius, 0) && ball->Collide(InkHitTest))
    {
        g_pCGameBoard->m_ink->HitCircleTest(&center, radius, 1);
        g_pDisplay->BltInk(0);
        AddDisplayUpdateRect(g_pCGameBoard->GetPlayingAreaRect());
        return 1;
    }
    return 0;
}

// FUNCTION: INKBALL 0x01010a2e
void __stdcall PerformStandardWallDeflection(CBoardTile*, CBall* ball)
{
    Helpers::CLogBlock block("PerformStandardWallDeflection", 0);
    ball->Collide(PointIntersectsWithTileDeflect);
}

// FUNCTION: INKBALL 0x01010a73
void __stdcall ConvertTileToFloor(CBoardTileBreakWall* tile)
{
    Helpers::CLogBlock block("ConvertTileToFloor", 0);
    CBoardTile* replacement = 0;
    if (!tile->m_floorTile)
    {
        try
        {
            replacement = new CBoardTile(TILE_TYPE_EMPTY, tile->m_column, tile->m_row,
                                         g_pCGameBoard->GetBitmapRect(static_cast<BITMAP_RECT>(0)));
        }
        catch (...)
        {
            if (WPP_GLOBAL_Control != reinterpret_cast<WPP_TRACE_CONTROL_BLOCK*>(&WPP_GLOBAL_Control) &&
                (WPP_GLOBAL_Control->m_traceEnableFlags & 4) != 0)
                WPP_SF_(WPP_GLOBAL_Control->m_loggerHandle, 0xA, &g_wppGuidConvert);
            return;
        }
        if (!replacement)
            return;
        replacement->m_width = g_pCGameBoard->m_tileSize;
        replacement->m_height = g_pCGameBoard->m_tileSize;
        replacement->m_x = tile->m_x;
        replacement->m_y = tile->m_y;
    }
    else
    {
        replacement = tile->m_floorTile;
    }
    delete tile;
    g_pCGameBoard->SetTile(replacement);
    g_pCGameBoard->ShadowizeTile(replacement, 0);
}
