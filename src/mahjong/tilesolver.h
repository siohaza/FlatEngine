#pragma once
#include "../purbleplace/containers.h"

class TileGrid;

struct SolitaireMatch;
struct TileHash
{
    unsigned int bits[5];
};

class TileSolver
{
  public:
    TileSolver() throw();
    void SetTileGrid(TileGrid* grid);

  private:
    void GetSolveState(TileHash& state);
    void SetSolveState(TileHash& state);
    void DeleteMatches(Array<SolitaireMatch*>& matches);
    bool SolveLayoutHelper(unsigned int depth, bool show);

  public:
    bool SolveLayout(bool show);

    bool m_aborted;
    Array<TileHash> m_visited;
    unsigned int m_depth;
    TileGrid* m_tileGrid;
};
