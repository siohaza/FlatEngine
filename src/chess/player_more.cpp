#include "player.h"
#include "dxut.h"
#include "managers.h"
#include "prefs.h"
#include "gamerules.h"
#include "dialog.h"
#include "aiboard.h"
#include <windows.h>
#include <d3dx9math.h>
#include <math.h>

extern GameInfo g_GameInfo;
extern "C" double __stdcall _floorf(float value);
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
bool __stdcall DXUTIsTimePaused();

bool ComputerPlayer::IsHumanPlayer() const
{
    return false;
}

// FUNCTION: CHESS 0x01038076
bool ComputerPlayer::OnFrameMove(const GameRules& rules, const GameState& state, Move move)
{
    (void)move;
    if (m_active && rules.IsKingInCheck(state.GetBoard(), m_side, 0))
    {
        state.GetBoard().GetKingLocation(&m_checkX, &m_checkY, m_side);
    }
    else
    {
        m_checkX = -1;
        m_checkY = -1;
    }
    if (m_active)
    {
        if (m_thinkStartTick == -1)
        {
            CDXUTTimer* timer = DXUTGetGlobalTimer();
            m_thinkStartTick = static_cast<int>(timer->GetAbsoluteTimeIgnoreStop() * 4.0);
        }
        CDXUTTimer* timer = DXUTGetGlobalTimer();
        int phase = (-m_thinkStartTick - static_cast<int>(timer->GetAbsoluteTimeIgnoreStop() * -4.0)) % 8;
        if (phase)
        {
            int value = 1;
            if (phase == 1)
            {
                value = 1;
            }
            else if (phase == 2)
            {
                value = 2;
            }
            else if (phase == 3 || phase == 4)
            {
                value = phase;
            }
            else if (static_cast<unsigned int>(phase - 5) <= 2)
            {
                value = 5;
            }
            m_thinkFrame = value;
        }
        else
        {
            m_thinkFrame = 0;
        }
    }
    else
    {
        m_thinkFrame = -1;
        m_thinkStartTick = -1;
    }
    int currentX = m_checkX;
    bool changed = m_previousCheckX != m_checkX;
    int currentY = m_checkY;
    if (m_previousCheckY != m_checkY)
        changed = true;
    int phase = m_thinkFrame;
    if (m_previousThinkFrame != phase)
        changed = true;
    m_previousThinkFrame = phase;
    m_previousCheckX = currentX;
    m_previousCheckY = currentY;
    return changed;
}

// FUNCTION: CHESS 0x010381c5
unsigned long AIThread::ThreadProc()
{
    while (IsRunning())
    {
        if (!m_hasMove)
        {
            CDXUTTimer* timer = DXUTGetGlobalTimer();
            double startTime = timer->GetAbsoluteTimeIgnoreStop();
            Move move;
            m_board->GenerateAIMove(&move);
            m_moveFromX = move.fromX;
            m_moveFromY = move.fromY;
            m_moveToX = move.toX;
            m_moveToY = move.toY;
            while (DXUTIsTimePaused() && IsRunning())
                Sleep(20);
            float delay = DXUTGetRandomFloat() * 2.0f - 1.0f;
            delay = delay + 2.0f;
            timer = DXUTGetGlobalTimer();
            float elapsed = static_cast<float>(timer->GetAbsoluteTimeIgnoreStop() - startTime);
            if (delay > elapsed)
            {
                float remaining = delay - elapsed;
                while (remaining > 0.0f)
                {
                    remaining -= 0.02f;
                    Sleep(20);
                    if (m_abort)
                        break;
                }
            }
            m_hasMove = true;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x01038305
Move AIThread::GetMove(const Board& board, const GameRules& rules) const
{
    return rules.ConvertToMove(board, m_moveFromX, m_moveFromY, m_moveToX, m_moveToY);
}

// FUNCTION: CHESS 0x0103836c
void ComputerPlayer::SetActive(bool active)
{
    if (m_active != active)
    {
        m_active = active;
        if (active)
        {
            m_board->AbortFlag(false);
            m_thread = new AIThread(m_board);
            m_thread->Begin();
        }
        else
        {
            m_thread->Abort();
            m_thread->End();
            m_board->AbortFlag(false);
            delete m_thread;
            m_thread = 0;
        }
    }
}

// FUNCTION: CHESS 0x01038436
Move ComputerPlayer::GetMove(const Board& board, const GameRules& rules) const
{
    if (m_thread)
        return m_thread->GetMove(board, rules);
    Move move;
    move.moveType = 0;
    move.fromX = -1;
    move.fromY = -1;
    move.toX = -1;
    move.toY = -1;
    return move;
}

// FUNCTION: CHESS 0x0103846e
void ComputerPlayer::OnFrameRender(DecalMgr& decalMgr, const GameRules& rules, const GameState& state)
{
    (void)rules;
    (void)state;
    if (m_checkX != -1 && m_checkY != -1)
        decalMgr.AddDecal(Str(L"Check"), m_checkX, m_checkY);
    if (m_thinkFrame != -1)
    {
        RECT rect;
        GetClientRect(DXUTGetHWND(), &rect);
        float width = static_cast<float>(rect.right - rect.left);
        float height = static_cast<float>(rect.bottom - rect.top);
        float boxWidth;
        float boxHeight;
        float offsetX;
        float offsetY;
        if (height >= width)
        {
            boxWidth = 0.24f * height / width;
            boxHeight = 0.24f;
            offsetX = 0.08f * height / width;
            offsetY = 0.08f;
        }
        else
        {
            boxWidth = 0.24f;
            boxHeight = width * 0.24f / height;
            offsetX = 0.08f;
            offsetY = width * 0.08f / height;
        }
        float maxWidth = 128.0f / width;
        float maxHeight = 256.0f / height;
        boxHeight = boxHeight + boxHeight;
        if (maxWidth < boxWidth)
            boxWidth = maxWidth;
        if (maxHeight < boxHeight)
            boxHeight = maxHeight;
        Str name;
        name.Format(L"Thinky%d", m_thinkFrame);
        float top = 1.0f - offsetX;
        float left = top - boxWidth;
        float right = top;
        float topY = 1.0f - offsetY;
        float bottomY = topY - boxHeight;

        DecalVertex topLeft;
        topLeft.x = left;
        topLeft.y = topY;
        topLeft.z = 0.0f;
        topLeft.w = 1.0f;
        DecalVertex topRight;
        topRight.x = right;
        topRight.y = topY;
        topRight.z = 0.0f;
        topRight.w = 1.0f;
        DecalVertex bottomLeft;
        bottomLeft.x = left;
        bottomLeft.y = bottomY;
        bottomLeft.z = 0.0f;
        bottomLeft.w = 1.0f;
        DecalVertex bottomRight;
        bottomRight.x = right;
        bottomRight.y = bottomY;
        bottomRight.z = 0.0f;
        bottomRight.w = 1.0f;
        decalMgr.AddQuad(name, topLeft, topRight, bottomLeft, bottomRight);
    }
}

bool LocalPlayer::IsHumanPlayer() const
{
    return true;
}

// FUNCTION: CHESS 0x0104f80a
Move LocalPlayer::GetMove(const Board& board, const GameRules& rules) const
{
    Move move = rules.ConvertToMove(board, m_selectedX, m_selectedY, m_lastFromX, m_lastFromY);
    if (move.moveType == MOVE_PROMOTE_QUEEN)
    {
        DXUTPause(true, true);
        TASKDIALOGCONFIG config = {sizeof(TASKDIALOGCONFIG)};
        TASKDIALOG_BUTTON buttons[4];
        unsigned int results[4];
        config.dwFlags = 24;
        config.pszWindowTitle = MAKEINTRESOURCEW(225);
        config.pszMainInstruction = MAKEINTRESOURCEW(226);
        config.hwndParent = DXUTGetHWND();
        buttons[0].nButtonID = 2;
        buttons[0].pszButtonText = MAKEINTRESOURCEW(227);
        buttons[1].nButtonID = -2;
        buttons[1].pszButtonText = MAKEINTRESOURCEW(228);
        buttons[2].nButtonID = -3;
        buttons[2].pszButtonText = MAKEINTRESOURCEW(229);
        buttons[3].nButtonID = -4;
        buttons[3].pszButtonText = MAKEINTRESOURCEW(230);
        config.cButtons = 4;
        config.pButtons = buttons;
        config.nDefaultButton = 1080;
        results[0] = 1080;
        results[1] = results[0] - 1;
        results[2] = 1081;
        results[3] = 1082;
        bool mediaCenter = DXUTGetOverrideMediaCenter();
        int result = DialogHelper::ShowDialog(&config, mediaCenter ? 245 : 160, results, 4, 0x435, 0);
        DXUTPause(false, false);
        switch (result)
        {
        case 1079:
            move.moveType = MOVE_PROMOTE_ROOK;
            break;
        case 1081:
            move.moveType = MOVE_PROMOTE_BISHOP;
            break;
        case 1082:
            move.moveType = MOVE_PROMOTE_KNIGHT;
            break;
        default:
            move.moveType = MOVE_PROMOTE_QUEEN;
            break;
        }
    }
    return move;
}

// FUNCTION: CHESS 0x0104f959
bool LocalPlayer::OnFrameMove(const GameRules& rules, const GameState& state, Move move)
{
    bool indicatorHandled = false;
    if (DXUTGetOverrideMediaCenter() && !m_active && m_indicatorVisible && !m_mouseDown && m_selectionX == -1)
    {
        m_indicatorX = m_selectionX;
        m_indicatorY = -1;
        indicatorHandled = true;
    }
    if (!indicatorHandled)
    {
        if (!m_active)
        {
            m_indicatorX = -1;
            m_indicatorY = -1;
        }
        else if (!m_indicatorVisible || m_mouseDown)
        {
            if (m_indicatorVisible && m_pressSelectionX != -1 && m_pressSelectionY != -2)
            {
                m_indicatorX = m_pressSelectionX;
                m_indicatorY = m_pressSelectionY;
            }
            else
            {
                m_indicatorX = -1;
                m_indicatorY = -1;
            }
        }
        else
        {
            m_indicatorX = m_selectionX;
            m_indicatorY = m_selectionY;
        }
    }
    if (m_active && m_actionState == 2)
    {
        m_highlightX = m_selectedX;
        m_highlightY = m_selectedY;
    }
    else
    {
        m_highlightX = -1;
        m_highlightY = -1;
    }
    if (m_active && rules.IsKingInCheck(state.GetBoard(), m_side, 0))
        state.GetBoard().GetKingLocation(&m_checkX, &m_checkY, m_side);
    else
    {
        m_checkX = -1;
        m_checkY = -1;
    }

    Move effective = move;
    if (!m_active)
        effective = Move();
    bool changed = m_prevIndicatorVisible != m_indicatorVisible;
    m_lastMove = effective;
    if (m_prevIndicatorX != m_indicatorX)
        changed = true;
    if (m_prevIndicatorY != m_indicatorY)
        changed = true;
    if (m_prevHighlightX != m_highlightX)
        changed = true;
    if (m_prevHighlightY != m_highlightY)
        changed = true;
    if (m_prevCheckX != m_checkX)
        changed = true;
    if (m_prevCheckY != m_checkY)
        changed = true;
    if (!(m_prevLastMove == m_lastMove))
        changed = true;
    m_prevIndicatorVisible = m_indicatorVisible;
    m_prevIndicatorX = m_indicatorX;
    m_prevIndicatorY = m_indicatorY;
    m_prevHighlightX = m_highlightX;
    m_prevHighlightY = m_highlightY;
    m_prevCheckX = m_checkX;
    m_prevCheckY = m_checkY;
    m_prevLastMove = m_lastMove;
    return changed;
}

// FUNCTION: CHESS 0x0104fc41
bool LocalPlayer::KeyboardProc(const Board& board, unsigned int key, bool down, bool alt, bool ctrl)
{
    (void)alt;
    if (!m_active || !down)
        return true;

    if (g_GameInfo.m_blackHuman && g_GameInfo.m_whiteHuman)
    {
        LPARAM extraInfo = GetMessageExtraInfo();
        if (extraInfo > 0)
        {
            int* slot;
            int other;
            if (m_side != SIDE_WHITE)
            {
                slot = &g_GameInfo.m_blackKeyExtraInfo;
                other = g_GameInfo.m_whiteKeyExtraInfo;
            }
            else
            {
                slot = &g_GameInfo.m_whiteKeyExtraInfo;
                other = g_GameInfo.m_blackKeyExtraInfo;
            }
            int previous = *slot;
            if (previous != extraInfo)
            {
                if (previous && previous != other)
                    return true;
                *slot = extraInfo;
            }
        }
    }

    if (m_selectionY == -2)
    {
        if (key != VK_UP && key != VK_DOWN && key != VK_LEFT && key != VK_RIGHT)
            return true;
        m_selectionY = 4;
        m_selectionX = 4;
        return true;
    }

    if (m_selectionY != -1)
    {
        if (key == VK_RETURN || key == VK_SPACE)
            return HandleAction(board);
        if (key == VK_LEFT)
        {
            if (!ctrl)
            {
                if (m_selectionX > 0)
                {
                    m_selectionX--;
                    return true;
                }
                return true;
            }
            if (m_selectionX < 7)
            {
                m_selectionX++;
                return true;
            }
            return true;
        }
        if (key == VK_UP)
        {
            if (!DXUTGetOverrideMediaCenter())
            {
                if (ctrl)
                {
                    if (m_selectionY < 7)
                    {
                        m_selectionY++;
                        return true;
                    }
                    return true;
                }
                if (m_selectionY > 0)
                {
                    m_selectionY--;
                    return true;
                }
                return true;
            }
            bool skipVerticalReset = false;
            if (ctrl)
            {
                if (m_selectionY != 7)
                    skipVerticalReset = true;
                else
                    m_selectionX = 7 - m_selectionX;
            }
            else if (m_selectionY != 0)
            {
                skipVerticalReset = true;
            }
            if (!skipVerticalReset)
                m_selectionY = -1;
            if (m_selectionY == -1)
            {
                if (m_selectionX >= 0)
                {
                    if (m_selectionX > 2)
                        m_selectionX = 2;
                }
                else
                {
                    m_selectionX = 0;
                }
                return true;
            }
            if (m_selectionY > 0)
            {
                m_selectionY--;
                return true;
            }
            return true;
        }
        if (key == VK_RIGHT)
        {
            if (ctrl)
            {
                if (m_selectionX > 0)
                {
                    m_selectionX--;
                    return true;
                }
                return true;
            }
            if (m_selectionX < 7)
            {
                m_selectionX++;
                return true;
            }
            return true;
        }
        if (key == VK_DOWN)
        {
            if (!ctrl)
            {
                if (m_selectionY < 7)
                {
                    m_selectionY++;
                    return true;
                }
                return true;
            }
            if (m_selectionY > 0)
            {
                m_selectionY--;
                return true;
            }
            return true;
        }
        return true;
    }

    if (key == VK_RETURN || key == VK_SPACE)
        return HandleAction(board);
    if (key == VK_LEFT)
    {
        if (m_selectionX > 0)
            m_selectionX--;
        return true;
    }
    if (key == VK_RIGHT)
    {
        if (m_selectionX < 2)
            m_selectionX++;
        return true;
    }
    if (key == VK_DOWN)
    {
        if (ctrl)
        {
            m_selectionY = 7;
            m_selectionX = 7 - m_selectionX;
        }
        else
        {
            m_selectionY = 0;
        }
        return true;
    }
    return true;
}

// FUNCTION: CHESS 0x0104ff18
void LocalPlayer::OnFrameRender(DecalMgr& decalMgr, const GameRules& rules, const GameState& state)
{
    if (m_indicatorX != -1 && m_indicatorY != -1)
    {
        D3DXVECTOR3 center;
        center.x = static_cast<float>(m_indicatorX) * 5.0f - 17.5f;
        center.y = 0.0f;
        center.z = static_cast<float>(m_indicatorY) * 5.0f - 17.5f;
        DecalVertex vertices[4];
        decalMgr.CreateDecalRadius(vertices, center, 3.125f, 1.0f);
        Str name(L"Select");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    if (m_highlightX != -1 && m_highlightY != -1)
    {
        Str square(L"SelectedSquare");
        decalMgr.AddDecal(square, m_highlightX, m_highlightY);
        if (!state.IsInputAllowed())
            return;
        MoveArray moves = rules.GetMoves(state.GetBoard(), m_highlightX, m_highlightY, true);
        for (int i = 0; i < moves.GetSize(); ++i)
        {
            const Move& move = moves[i];
            switch (move.moveType)
            {
            case MOVE_NORMAL:
                if (state.GetBoard().GetPiece(move.toX, move.toY))
                {
                    Str name(L"CaptureMove");
                    decalMgr.AddDecal(name, move.toX, move.toY);
                }
                else
                {
                    Str name(L"PassiveMove");
                    decalMgr.AddDecal(name, move.toX, move.toY);
                }
                break;
            case MOVE_ENPASSANT:
            case MOVE_CASTLE:
            case MOVE_PROMOTE_KNIGHT:
            case MOVE_PROMOTE_BISHOP:
            case MOVE_PROMOTE_ROOK:
            case MOVE_PROMOTE_QUEEN:
            {
                Str name(L"SpecialMove");
                decalMgr.AddDecal(name, move.toX, move.toY);
                break;
            }
            default:
                break;
            }
        }
    }
    if (m_checkX != -1 && m_checkY != -1)
    {
        Str name(L"Check");
        decalMgr.AddDecal(name, m_checkX, m_checkY);
    }
    if (m_lastMove.IsValid())
    {
        Str source(L"LastMoveSource");
        decalMgr.AddDecal(source, m_lastMove.fromX, m_lastMove.fromY);
        Str target(L"LastMoveTarget");
        decalMgr.AddDecal(target, m_lastMove.toX, m_lastMove.toY);
    }
}

// FUNCTION: CHESS 0x010502e9
bool LocalPlayer::MouseProc(const Board& board, bool left, bool right, bool middle, bool x1, bool x2, int unused, int x,
                            int y, const D3DXMATRIX& world, const D3DXMATRIX& projection)
{
    (void)right;
    (void)middle;
    (void)x1;
    (void)x2;
    (void)unused;
    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
    }
    bool hit = false;
    if (DXUTGetOverrideMediaCenter())
    {
        if (!m_active)
        {
            m_selectionX = -1;
            m_selectionY = -2;
        }
        for (int i = 0; i < 3; ++i)
        {
            if (m_hotspotX[i] * static_cast<float>(width) <= static_cast<float>(x) &&
                m_hotspotWidth[i] * static_cast<float>(width) > static_cast<float>(x) &&
                m_hotspotY[i] * static_cast<float>(width) <= static_cast<float>(y) &&
                m_hotspotHeight[i] * static_cast<float>(width) > static_cast<float>(y))
            {
                m_selectionY = -1;
                m_selectionX = i;
                hit = true;
                break;
            }
        }
    }

    if (m_active || (hit && (!g_GameInfo.m_blackHuman || !g_GameInfo.m_whiteHuman)))
    {
        CURSORINFO cursorInfo;
        cursorInfo.cbSize = sizeof(CURSORINFO);
        if (!GetCursorInfo(&cursorInfo) || (cursorInfo.flags & 1) != 0)
        {
            if (!hit)
            {
                float ndcX = static_cast<float>(x) / static_cast<float>(width) * 2.0f - 1.0f;
                float ndcY = -(2.0f * (static_cast<float>(y) / static_cast<float>(height)) - 1.0f);
                D3DXMATRIX combined;
                D3DXMatrixMultiply(&combined, &world, &projection);
                D3DXMATRIX inverse;
                D3DXMatrixInverse(&inverse, 0, &combined);
                D3DXVECTOR3 nearPoint(ndcX, ndcY, 0.0f);
                D3DXVECTOR3 farPoint(ndcX, ndcY, 1.0f);
                D3DXVECTOR3 nearWorld;
                D3DXVECTOR3 farWorld;
                D3DXVec3TransformCoord(&nearWorld, &nearPoint, &inverse);
                D3DXVec3TransformCoord(&farWorld, &farPoint, &inverse);
                D3DXVECTOR3 direction(farWorld.x - nearWorld.x, farWorld.y - nearWorld.y, farWorld.z - nearWorld.z);
                float t = -nearWorld.y / direction.y;
                float hitX = direction.x * t + nearWorld.x;
                float hitZ = direction.z * t + nearWorld.z;
                unsigned int tileX = static_cast<unsigned int>(static_cast<int>(_floorf(hitX / 5.0f + 4.0f)));
                unsigned int tileY = static_cast<unsigned int>(static_cast<int>(_floorf(hitZ / 5.0f + 4.0f)));
                if (tileX > 7 || tileY > 7)
                {
                    m_selectionX = -1;
                    m_selectionY = -2;
                }
                else
                {
                    m_selectionX = static_cast<int>(tileX);
                    m_selectionY = static_cast<int>(tileY);
                }
            }
            if (m_mouseDown != left)
            {
                m_mouseDown = left;
                if (left)
                {
                    m_pressSelectionX = m_selectionX;
                    m_pressSelectionY = m_selectionY;
                    if (m_selectionX == -1 && m_selectionY == -2)
                        return HandleAction(board);
                }
                else
                {
                    if (m_selectionX == m_pressSelectionX && m_selectionY == m_pressSelectionY && m_selectionX != -1 &&
                        m_selectionY != -2)
                        return HandleAction(board);
                }
            }
        }
    }
    return true;
}
