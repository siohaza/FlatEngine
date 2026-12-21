#include "../purbleplace/containers.h"
#include "stash.h"

class HighScore;
class GameStat;
class SolitaireTileInfo;
class NodeBase;

template class Array<Stash::Buffer*>;
template class Array<GameStat*>;
template class Array<HighScore*>;
template class Array<SolitaireTileInfo*>;
template class SortedListW<NodeBase*>;
