#pragma once
#include "../purbleplace/containers.h"
#include "../purbleplace/state.h"
#include "types.h"
#include "game.h"

class Board;
class UITile;
class XmlNode;
class NodeBase;
class NodeSprite;
class NodeLabel;
class TipManager;
class DelayedExplosion;
class DelayedExplosionCheck;
class Event;
class Str;

void __stdcall PlayNewBoardSound();

// VTABLE: MINESWEEPER 0x01008514
class UIBoardCanvas : public IEventListener
{
  public:
    UIBoardCanvas();
    virtual ~UIBoardCanvas();
    virtual void HandleEvent(Event* event);

    UITile* getTile(unsigned int x, unsigned int y);
    void PlayTileRevealSound(int numTilesRevealed);
    void ToggleFlag(UITile* tile);
    void ShowTipMessage(wchar_t* message);
    void HideTip();
    void ClearHighlightTile();
    void SetHighlightTile(UITile* tile);
    bool DoRevealAction(UITile* tile);
    UITile* FindTileWithBack(NodeBase* node);
    void DoDisarmAction();
    bool IsDisarmComplete();
    bool IsMineTripComplete();
    void RefreshLabels();
    void GetBoardExtents(int& x1, int& x2, int& y1, int& y2);
    void ShowHideUnrevealedNeighborTop(unsigned int x, unsigned int y, bool visible);
    void setCanvasNodeAttributes(NodeBase* node, int x, int y, EDifficulty difficulty);
    void ClearAnimations();
    bool DoSecondaryRevealAction(UITile* tile);
    void CheckForMineDisarm();
    void SetAllTilesTopAlpha(unsigned int alpha);
    void Refresh(bool force);
    void MakeAllTilesDirty();
    void SetShowMines(bool show);
    void ShowTopsOnAllCoveredSquaresExcept(UITile* tile);
    bool IsMineUnexplodedDuringEnd();
    void ShowHideUnrevealedNeighborTops(UITile* tile, bool visible);
    void Update();
    void DoMineExplodeAction();
    bool CreateAllTiles(struct UITileConstructionInfo& info, int width, int height);
    void UpdateSecondaryRevealPreview(UITile* tile);
    bool Reset(Board* board, const XmlNode* boardStyleXml, const XmlNode* gameStyleXml, EDifficulty difficulty,
               const XmlNode* xml, bool reload);
    bool Initialize(const XmlNode* xml, NodeBase* scene, Board* board, const XmlNode* boardStyleXml,
                    const XmlNode* gameStyleXml);
    int GetMaxMinesAllowed(int width, int height);

  protected:
    NodeSprite* createChildPanelBackSprite(Str& path);
    bool attachCustomBack(unsigned int tileSize);
    void cleanupTiles();
    void cleanupBoardObjects();
    void disarmTilesAtYPos(int y);
    void doDelayedMineExplosion(int x, int y);
    void removeDelayedExplosionChecker(DelayedExplosionCheck* checker);
    void removeDelayedExplosion(DelayedExplosion* explosion);
    void removeAnimatingTile(UITile* tile);
    void addExplosionChecker(int x, int y, int distance);
    void doMineExplosion(int x, int y, bool startChain);
    void clearExplosionCheckers();
    bool explodeMinesWithDist(int x, int y, int distance);
    void disarmAnimationCompleted(UITile* tile);
    friend class DelayedExplosion;
    friend class DelayedExplosionCheck;
    friend class UITile;

  public:
    Array<Array<UITile*>*> tiles;
    const XmlNode* baseXml;
    unsigned int font;
    unsigned int loseTileColor;
    unsigned int scanBarAnimationHandle;
    Board* board;
    bool showMines;
    NodeSprite* scanBar;
    NodeBase* timeLabelBack;
    NodeBase* minesLabelBack;
    NodeBase* mineImage;
    NodeBase* timeImage;
    NodeBase* boardRoot;
    NodeBase* customBackRoot;
    NodeBase* boardOrigin;
    NodeBase* tipsRoot;
    NodeBase* overlayRoot;
    NodeBase* statusPanel;
    NodeLabel* minesLabel;
    NodeLabel* timeLabel;
    Array<NodeBase*> customBackPieces;
    unsigned int scanBarAnimation;
    int minBoardHeight;
    int maxBoardHeight;
    int minBoardWidth;
    int maxBoardWidth;
    int minMines;
    int maxMines;
    int maxMinesPercent;
    UITile* highlightedTile;
    UITile* explodeTile;
    UITile* secondaryRevealPreviewTile;
    TipManager* tipManager;
    int tileSize;
    bool needsRefresh;
    bool largeBoardLoseSound;
    Array<DelayedExplosionCheck*> delayedExplosionChecks;
    Array<DelayedExplosion*> delayedExplosions;
    Array<UITile*> animatingTiles;
    double explosionStartTime;
};
