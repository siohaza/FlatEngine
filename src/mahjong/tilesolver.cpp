#include "tilesolver.h"
#include "../runtime/oberlib/str_ops.h"
#include "tilegrid.h"
#include "solitairetileinfo.h"
#include <string.h>
#include "../purbleplace/engine.h"
#include "../runtime/oberlib/logging.h"

Str __stdcall ToString(int value);

extern "C" float __stdcall _floorf(float value);

int __stdcall operator==(const TileHash& left, const TileHash& right)
{
    for (unsigned int i = 0; i < 5; ++i)
    {
        if (left.bits[i] != right.bits[i])
            return 0;
    }
    return 1;
}

// FUNCTION: MAHJONG 0x01016e1a
TileSolver::TileSolver() throw() {}

// FUNCTION: MAHJONG 0x0102054d
void TileSolver::SetTileGrid(TileGrid* grid)
{
    m_tileGrid = grid;
}

// FUNCTION: MAHJONG 0x010205ef
void TileSolver::GetSolveState(TileHash& state)
{
    memset(&state, 0, sizeof(state));
    for (unsigned int i = 0; i < 144; ++i)
    {
        int word = static_cast<int>(_floorf(static_cast<float>(i) * 0.03125));
        int bit = static_cast<int>(_floorf(i & 0x1F));
        if (m_tileGrid->m_tiles.data[i]->removed)
            state.bits[word] |= 1 << bit;
        else
            state.bits[word] |= 0 << bit;
    }
}

// FUNCTION: MAHJONG 0x0102068f
void TileSolver::SetSolveState(TileHash& state)
{
    for (unsigned int i = 0; i < 144; ++i)
    {
        int bit = static_cast<int>(_floorf(i & 0x1F));
        if (((1 << bit) & state.bits[static_cast<int>(_floorf(static_cast<float>(i) * 0.03125))]) != 0)
            m_tileGrid->m_tiles.data[i]->removed = true;
        else
            m_tileGrid->m_tiles.data[i]->removed = false;
    }
}

// FUNCTION: MAHJONG 0x01020743
void TileSolver::DeleteMatches(Array<SolitaireMatch*>& matches)
{
    for (unsigned int i = 0; i < matches.count; ++i)
    {
        delete matches.data[i];
        matches.data[i] = 0;
    }
    matches.count = 0;
}

// FUNCTION: MAHJONG 0x01020774
bool TileSolver::SolveLayoutHelper(unsigned int depth, bool show)
{
    if (m_depth > 500)
        return false;
    int saved = m_tileGrid->m_tilesRemaining;
    if (!saved)
        return true;
    TileHash state;
    GetSolveState(state);
    if (m_visited.Find(state) != static_cast<unsigned int>(-1))
        return false;
    m_visited.Push(state);
    Array<SolitaireMatch*> matches;
    m_tileGrid->FindAllAvailableMatches(matches, false);
    for (unsigned int i = 0; i < matches.count; ++i)
    {
        if (++m_depth > 500)
            break;
        if (m_tileGrid->AttemptMatch(matches.data[i], show, false))
        {
            m_aborted = true;
            DeleteMatches(matches);
            return true;
        }
        if (show && !m_aborted)
        {
            m_tileGrid->Update(0.0f);
            g_pRenderManager->Render(true);
        }
        if (SolveLayoutHelper(depth + 1, show) || m_aborted)
        {
            DeleteMatches(matches);
            return true;
        }
        SetSolveState(state);
        m_tileGrid->m_tilesRemaining = saved;
        if (show && !m_aborted)
        {
            m_tileGrid->Update(0.0f);
            g_pRenderManager->Render(true);
        }
    }
    DeleteMatches(matches);
    return false;
}

// FUNCTION: MAHJONG 0x010208e6
bool TileSolver::SolveLayout(bool show)
{
    m_aborted = false;
    TileHash state;
    GetSolveState(state);
    m_visited.count = 0;
    m_tileGrid->m_effectsEnabled = false;
    m_depth = 0;
    bool result = SolveLayoutHelper(0, show);
    if (result && show)
        return true;
    m_tileGrid->m_effectsEnabled = true;
    SetSolveState(state);
    if (!show)
        m_tileGrid->m_tilesRemaining = 144;
    if (result)
        Log(0x40, (L"Solved layout in " + ToString(m_depth) + L" matches.").text);
    else
        Log(0x40, (L"Unable to solved layout in " + ToString(m_depth) + L" matches.").text);
    return result;
}
