#include "game.h"
#include "decal.h"
#include "managers.h"
#include "button.h"
#include "tip.h"
#include "animationmgr.h"
#include "dialog.h"
#include "dxut.h"
#include "prefs.h"
#include <windows.h>

extern GameInfo g_GameInfo;
extern GamePrefs g_Prefs;
int __stdcall DXUTGetCurrentFrameNumber();
extern int ExitID;
extern int NewGHID;
extern int NewGCID;

// FUNCTION: CHESS 0x0104a150
void Game::OnFrameRenderDecal(DecalMgr& decalMgr)
{
    int selected = -1;
    if (m_animationEvents.GetSize() == 0)
    {
        m_whitePlayer->OnFrameRender(decalMgr, m_rules, m_state);
        m_blackPlayer->OnFrameRender(decalMgr, m_rules, m_state);
        ESide turn = m_state.GetTurn();
        if (turn == SIDE_WHITE)
        {
            if (m_whitePlayer->GetSelectionY() == -1)
                selected = m_whitePlayer->GetSelectionX();
        }
        else if (turn == SIDE_BLACK)
        {
            if (m_blackPlayer->GetSelectionY() == -1)
                selected = m_blackPlayer->GetSelectionX();
        }
        if (!m_state.IsActive() &&
            (g_GameInfo.m_gameResult == 2 || g_GameInfo.m_gameResult == 1 || g_GameInfo.m_gameResult == 7))
        {
            if (m_checkmateSquares[0][0] != -1)
            {
                Str name(L"Check");
                decalMgr.AddDecal(name, m_checkmateSquares[0][0], m_checkmateSquares[0][1]);
            }
            for (int i = 1; i < 16; ++i)
            {
                if (m_checkmateSquares[i][0] == -1)
                    break;
                Str name(L"CaptureMove");
                decalMgr.AddDecal(name, m_checkmateSquares[i][0], m_checkmateSquares[i][1]);
            }
        }
    }
    m_tip->OnFrameRenderDecal(decalMgr);
    if (DXUTGetOverrideMediaCenter())
    {
        if (m_buttons[0])
            m_buttons[0]->OnFrameRenderDecal(decalMgr, selected == NewGCID);
        if (m_buttons[1])
            m_buttons[1]->OnFrameRenderDecal(decalMgr, selected == NewGHID);
        if (m_buttons[2])
            m_buttons[2]->OnFrameRenderDecal(decalMgr, selected == ExitID);
    }
}

// FUNCTION: CHESS 0x0104a2e7
void Game::OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr)
{
    int selected = -1;
    if (m_animationEvents.GetSize() == 0)
    {
        ESide turn = m_state.GetTurn();
        if (turn == SIDE_WHITE)
        {
            if (m_whitePlayer->GetSelectionY() == -1)
                selected = m_whitePlayer->GetSelectionX();
        }
        else if (turn == SIDE_BLACK)
        {
            if (m_blackPlayer->GetSelectionY() == -1)
                selected = m_blackPlayer->GetSelectionX();
        }
    }
    m_tip->OnFrameRenderText(device, decalMgr);
    if (DXUTGetOverrideMediaCenter())
    {
        if (m_buttons[0])
            m_buttons[0]->OnFrameRenderText(device, decalMgr, selected == NewGCID);
        if (m_buttons[1])
            m_buttons[1]->OnFrameRenderText(device, decalMgr, selected == NewGHID);
        if (m_buttons[2])
            m_buttons[2]->OnFrameRenderText(device, decalMgr, selected == ExitID);
    }
}

// FUNCTION: CHESS 0x0104a3ad
void Game::RenderBoard(IDirect3DDevice9* device, MeshMgr& meshMgr, AnimationMgr& animationMgr, DecalMgr& decalMgr,
                       Texture& texture, IDirect3DTexture9* envMap, const D3DXMATRIX& world,
                       const D3DXMATRIX& projection, bool useEnvironment, bool useReflections, bool flatMode)
{
    (void)animationMgr;
    m_worldMatrix = world;
    m_projectionMatrix = projection;
    if (!flatMode)
    {
        Str name(L"ChessBoard");
        D3DXVECTOR3 translation(0.0f, 0.0f, 0.0f);
        D3DXQUATERNION rotation(0.0f, 0.0f, 0.0f, 1.0f);
        meshMgr.OnFrameRender(name, device, texture, envMap, world, projection, translation, rotation, false, false,
                              useReflections, 1.0f, false);
        name = L"ChessTrim";
        meshMgr.OnFrameRender(name, device, texture, envMap, world, projection, translation, rotation, false,
                              useEnvironment, useReflections, 1.0f, false);
        name = L"ChessTable";
        meshMgr.OnFrameRender(name, device, texture, envMap, world, projection, translation, rotation, false, false,
                              useReflections, 1.0f, false);
        return;
    }

    D3DXVECTOR3 center(0.0f, 0.0f, 0.0f);
    DecalVertex vertices[4];
    decalMgr.CreateDecalRadius(vertices, center, 20.0f, 1.0f);
    int boardStyle = g_Prefs.m_boardStyle;
    if (boardStyle == 0)
    {
        Str name(L"BoardPorcelain");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    else if (boardStyle == 1)
    {
        Str name(L"BoardMarble");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    else if (boardStyle == 2)
    {
        Str name(L"BoardWood");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    decalMgr.CreateDecalRadius(vertices, center, 20.3125f, 1.0f);
    {
        Str name(L"ChessTrim");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    decalMgr.CreateDecalRadius(vertices, center, 30.0f, 1.0f);
    if (boardStyle == 0)
    {
        Str name(L"TablePorcelain");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    else if (boardStyle == 1)
    {
        Str name(L"TableMarble");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    else if (boardStyle == 2)
    {
        Str name(L"TableWood");
        decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
    }
}

// FUNCTION: CHESS 0x0104c0ec
void Game::RenderPieces(IDirect3DDevice9* device, MeshMgr& meshMgr, AnimationMgr& animationMgr, DecalMgr& decalMgr,
                        Texture& texture, const D3DXMATRIX& world, const D3DXMATRIX& projection, bool shadowPass,
                        bool mirrorView, bool useEnvironment, bool flatMode, bool transparentPass, bool flatExtraPass)
{
    if (flatMode && (!shadowPass || mirrorView))
        return;

    if (m_animationEvents.GetSize() > 0)
    {
        for (int i = 0; i < m_animationEvents.GetSize(); ++i)
        {
            AnimationEvent& event = m_animationEvents.GetAt(i);
            if (event.m_type != ANIMATION_FADE_OUT)
                continue;
            Str meshName = GetMeshName(event.m_piece, false);
            float length = animationMgr.GetLength(event.m_toX - event.m_fromX, event.m_toY - event.m_fromY);
            float time = event.m_time;
            if (length < time)
                time = length;
            float alpha = 1.0f;
            if (time > length - 0.5f)
            {
                if (length <= 0.5f)
                    alpha = 1.0f - time / length;
                else
                    alpha = 1.0f - (time - (length - 0.5f)) * 2.0f;
            }
            D3DXVECTOR3 position(static_cast<float>(event.m_toX * 5) - 17.5f, 0.0f,
                                 static_cast<float>(event.m_toY * 5) - 17.5f);
            D3DXQUATERNION orientation;
            if (event.m_piece->GetSide() == SIDE_WHITE)
                orientation = D3DXQUATERNION(1.0f, 0.0f, 0.0f, 0.0f);
            else
                orientation = D3DXQUATERNION(0.0f, 0.0f, 0.0f, 1.0f);
            if (flatMode)
            {
                if (!flatExtraPass)
                    continue;
                float radius = IsFlatFlipped() ? -2.5f : 2.5f;
                DecalVertex vertices[4];
                decalMgr.CreateDecalRadius(vertices, position, radius, alpha);
                Str name(meshName);
                decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
            }
            else if (!shadowPass)
            {
                device->SetRenderState(D3DRS_COLORWRITEENABLE, 0);
                meshMgr.OnFrameRender(meshName, device, texture, 0, world, projection, position, orientation,
                                      mirrorView, useEnvironment, false, alpha, transparentPass);
                device->SetRenderState(D3DRS_COLORWRITEENABLE, 15);
                device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                meshMgr.OnFrameRender(meshName, device, texture, 0, world, projection, position, orientation,
                                      mirrorView, useEnvironment, false, alpha, transparentPass);
                device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
            }
            else
            {
                float radius = event.m_piece->GetShadowRadius();
                DecalVertex vertices[4];
                decalMgr.CreateDecalRadius(vertices, position, radius, alpha);
                Str name(L"Shadow");
                decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
            }
        }
    }

    const Board& board = m_state.GetBoard();
    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
        {
            const IPiece* piece = board.GetPiece(x, y);
            if (!piece)
                continue;
            Str meshName = GetMeshName(piece, false);
            int eventIndex = -1;
            for (int i = 0; i < m_animationEvents.GetSize(); ++i)
            {
                if (m_animationEvents.GetAt(i).m_piece == piece)
                {
                    eventIndex = i;
                    break;
                }
            }
            D3DXVECTOR3 position;
            D3DXQUATERNION orientation;
            bool hasEvent = eventIndex >= 0;
            if (hasEvent)
            {
                AnimationEvent& event = m_animationEvents.GetAt(eventIndex);
                if (event.m_type == ANIMATION_KEY_FRAMED_PAWN)
                    meshName = GetMeshName(piece, true);
                if (event.m_type != ANIMATION_KEY_FRAMED && event.m_type != ANIMATION_KEY_FRAMED_PAWN)
                {
                    position = D3DXVECTOR3(x * 5.0f - 17.5f, 0.0f, y * 5.0f - 17.5f);
                    orientation = piece->GetSide() == SIDE_WHITE ? D3DXQUATERNION(0.0f, 1.0f, 0.0f, 0.0f)
                                                                 : D3DXQUATERNION(0.0f, 0.0f, 0.0f, 1.0f);
                }
                else
                {
                    float length = animationMgr.GetLength(event.m_toX - event.m_fromX, event.m_toY - event.m_fromY);
                    float time = event.m_time;
                    if (length < time)
                        time = length;
                    float sx = event.m_fromX * 5.0f - 17.5f;
                    float sz = event.m_fromY * 5.0f - 17.5f;
                    D3DXQUATERNION pieceOrientation = piece->GetSide() == SIDE_WHITE
                                                          ? D3DXQUATERNION(0.0f, 1.0f, 0.0f, 0.0f)
                                                          : D3DXQUATERNION(0.0f, 0.0f, 0.0f, 1.0f);
                    if (!flatMode)
                    {
                        position = D3DXVECTOR3(sx, 0.0f, sz);
                        D3DXQUATERNION animationRotation;
                        D3DXVECTOR3 animationTranslation;
                        animationMgr.GetTransformation(event.m_toX - event.m_fromX, event.m_toY - event.m_fromY, time,
                                                       animationRotation, animationTranslation,
                                                       piece->GetSide() == SIDE_WHITE);
                        position.x += animationTranslation.x;
                        position.y += animationTranslation.y;
                        position.z += animationTranslation.z;
                        D3DXQuaternionMultiply(&orientation, &animationRotation, &pieceOrientation);
                    }
                    else
                    {
                        float ex = event.m_toX * 5.0f - 17.5f;
                        float ez = event.m_toY * 5.0f - 17.5f;
                        float t = time / length;
                        float ease;
                        if (t <= 0.5f)
                            ease = 1.0f - t * (t + t);
                        else
                            ease = (1.0f - t) * (1.0f - t + 1.0f - t);
                        float progress = 1.0f - ease;
                        position.x = sx * ease + ex * progress;
                        position.y = 0.0f;
                        position.z = sz * ease + ez * progress;
                        orientation = pieceOrientation;
                    }
                }
            }
            else
            {
                position = D3DXVECTOR3(x * 5.0f - 17.5f, 0.0f, y * 5.0f - 17.5f);
                orientation = piece->GetSide() == SIDE_WHITE ? D3DXQUATERNION(0.0f, 1.0f, 0.0f, 0.0f)
                                                             : D3DXQUATERNION(0.0f, 0.0f, 0.0f, 1.0f);
            }
            if (flatMode)
            {
                if (hasEvent == flatExtraPass)
                {
                    float radius = IsFlatFlipped() ? -2.5f : 2.5f;
                    DecalVertex vertices[4];
                    decalMgr.CreateDecalRadius(vertices, position, radius, 1.0f);
                    Str name(meshName);
                    decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
                }
            }
            else if (!shadowPass)
            {
                meshMgr.OnFrameRender(meshName, device, texture, 0, world, projection, position, orientation,
                                      mirrorView, useEnvironment, false, 1.0f, transparentPass);
            }
            else
            {
                DecalVertex vertices[4];
                decalMgr.CreateDecalRadius(vertices, position, piece->GetShadowRadius(), 1.0f);
                Str name(L"Shadow");
                decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
            }
        }
    }

    int whiteCount = 0;
    int blackCount = 0;
    for (int i = 0; i < board.m_capturedCount; ++i)
    {
        const IPiece* piece = board.m_captured[i];
        if (!piece)
            continue;
        Str meshName = GetMeshName(piece, false);
        CDXUTTimer* timer = DXUTGetGlobalTimer();
        double elapsed = timer->GetAbsoluteTime() - piece->m_captureTime;
        float alpha = 1.0f;
        if (elapsed < 0.5)
            alpha = static_cast<float>(elapsed + elapsed);
        DXUTGetCurrentFrameNumber();
        bool black = piece->GetSide() != SIDE_WHITE;
        float px;
        float pz;
        if (flatMode)
        {
            if (black)
            {
                int count = blackCount;
                if (count >= 9)
                {
                    int n = count - 9;
                    int parity = n & 0x80000001;
                    px = 27.700001f;
                    pz = static_cast<float>(1 - 2 * parity) * static_cast<float>(n + 1 - parity) * 2.400000095367432f;
                }
                else
                {
                    int offset = (count + count % 2) * (1 - 2 * (count % 2));
                    px = 23.4f;
                    pz = static_cast<float>(offset) * 2.400000095367432f;
                }
            }
            else
            {
                int count = whiteCount;
                if (count >= 9)
                {
                    int n = count - 9;
                    int parity = n & 0x80000001;
                    px = -27.700001f;
                    pz = static_cast<float>(1 - 2 * parity) * static_cast<float>(n + 1 - parity) * 2.400000095367432f;
                }
                else
                {
                    int offset = (count + count % 2) * (1 - 2 * (count % 2));
                    px = -23.4f;
                    pz = static_cast<float>(offset) * 2.400000095367432f;
                }
            }
        }
        else
        {
            if (black)
            {
                int count = blackCount;
                if (count >= 11)
                {
                    int n = count - 11;
                    int parity = n & 0x80000001;
                    px = 27.0f;
                    pz = static_cast<float>(1 - 2 * parity) * static_cast<float>(n + 1 - parity) * 1.850000023841858f;
                }
                else
                {
                    int offset = (count + count % 2) * (1 - 2 * (count % 2));
                    px = 23.299999f;
                    pz = static_cast<float>(offset) * 1.850000023841858f;
                }
            }
            else
            {
                int count = whiteCount;
                if (count >= 11)
                {
                    int n = count - 11;
                    int parity = n & 0x80000001;
                    px = -27.0f;
                    pz = static_cast<float>(1 - 2 * parity) * static_cast<float>(n + 1 - parity) * 1.850000023841858f;
                }
                else
                {
                    int offset = (count + count % 2) * (1 - 2 * (count % 2));
                    px = -23.299999f;
                    pz = static_cast<float>(offset) * 1.850000023841858f;
                }
            }
        }
        D3DXVECTOR3 position(px, 0.0f, pz);
        D3DXQUATERNION orientation =
            black ? D3DXQUATERNION(0.0f, 1.0f, 0.0f, 0.0f) : D3DXQUATERNION(0.0f, 0.0f, 0.0f, 1.0f);
        if (flatMode)
        {
            if (!flatExtraPass)
            {
                float radius = IsFlatFlipped() ? -2.5f : 2.5f;
                DecalVertex vertices[4];
                decalMgr.CreateDecalRadius(vertices, position, radius, 1.0f);
                Str name(meshName);
                decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
            }
        }
        else if (!shadowPass)
        {
            meshMgr.OnFrameRender(meshName, device, texture, 0, world, projection, position, orientation, mirrorView,
                                  useEnvironment, false, alpha, transparentPass);
        }
        else
        {
            float radius = piece->GetShadowRadius();
            DecalVertex vertices[4];
            decalMgr.CreateDecalRadius(vertices, position, radius, 1.0f);
            Str name(L"Shadow");
            decalMgr.AddQuad(name, vertices[0], vertices[1], vertices[2], vertices[3]);
        }
        if (black)
            ++blackCount;
        else
            ++whiteCount;
    }
}
