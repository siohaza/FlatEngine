#pragma once
#include "../purbleplace/containers.h"
#include "tileanimationmgr.h"
#include "uicanvas.h"
#include "gamesolitaire.h"
#include "../runtime/oberlib/str.h"

class SolitaireTileInfo;
class NodeBase;
class NodeSprite;
class SerialXML;
class XmlNode;
struct SolitaireMatch
{
    int tile1;
    int tile2;
    int score;
};

class TileGrid : public UICanvas
{
    friend class MahjongBoardView;

  public:
    enum EBlockType
    {
        BlockTypeBlocked = 0,
        BlockTypeCovered = 1,
        BlockTypeInvalid = 2,
        BlockTypeFree = 3
    };

    TileGrid();
    virtual ~TileGrid();
    virtual void HandleEvent(Event* event);
    virtual bool Load(const XmlNode* node, NodeBase* parent);
    virtual void Update(float elapsed);
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    int GetScore() const;
    void CacheSounds();
    void FinishMovementAnimations();
    void SelectFirstAvailableTile();
    void ClearSelectedTile();
    void SetTimerEnabled(bool enabled);
    void UpdateTile(unsigned int index);
    static void __stdcall OnSecondElapsed();
    void UpdateStatusBar(bool force);
    bool StopAllAnimations(bool stop, bool render);
    void UpdateTileAppearance();
    void PositionOverlaysBasedOnMainTile(SolitaireTileInfo* tile);
    void UpdateBackgroundAppearance(bool createBackground, bool applyStyle);
    bool IsTileMovementAnimating();
    bool CanUndo();
    void TakeHintPenalty();
    void IncrementTimeElapsed(float elapsed);
    SolitaireTileInfo* GetTileFromXYZ(int x, int y, int z);
    SolitaireTileInfo* GetTopTileAtXY(int x, int y);

    bool Reset(bool chooseLayout, bool forceCreateLayout, bool findMatches);
    void InitSolitaireTiles();
    void ShowAllTiles(bool show);
    void StartNewGameFallInMovementAnimations();
    void UpdateAccessibility();
    void SetSolitaireState(ESolitaireState state);
    bool DoAutoSolveSingle(bool first);
    bool AttemptMatch(SolitaireMatch* match, bool playSound, bool updateMenu);
    void UndoMatch(SolitaireMatch* match);
    void SelectTile(SolitaireTileInfo* tile, bool select);
    bool UpdateTileMovementAnimation(unsigned int index, float elapsed);
    void UpdateTileMovementAnimations(float elapsed);
    bool PerformHintMatch();
    void PerformUndo();
    void ToggleHints();
    void FindAllAvailableMatches(Array<SolitaireMatch*>& matches, bool updateMenu);
    void FindAvailableMatches(SolitaireTileInfo* tile, Array<int>& matches, Array<int>& processed);
    bool FindSolvableLayout();
    bool IsAutoFinishable();
    void UpdateAllTiles();
    void UpdateAllTileFrames();
    void AnimateFrom(int tileIndex, float delay, int startX, int startY);
    bool CreateLayout(bool autoSolve);
    void AddTileToGrid(NodeSprite* shadow, NodeSprite* mainSprite, NodeSprite* selectSprite, NodeSprite* overSprite,
                       NodeSprite* hintSprite, unsigned int depth);
    bool IsFree(SolitaireTileInfo* tile, EBlockType* blockType);
    unsigned int GetBlockingTileCount(unsigned int index);
    int ScoreMatch(SolitaireMatch* match);
    int AssignPickPlayableTile();
    bool AssignPlaceTile();
    void AssignAddTileToPlayable(int tileIndex);
    void AssignAllTilesInLayerToPlayable(unsigned int layer);
    void PlayTileFlashAnimation(unsigned int index);
    static int __cdecl SortByXAndY(const void* first, const void* second);

    bool m_hintVisible;
    int m_hintIndex;
    bool m_noPartnerHint;
    int m_hintTileIndex;
    int m_originX;
    int m_originY;
    bool m_effectsEnabled;
    unsigned int m_tileAlphaAnimation;
    unsigned int m_tileHideDelayAnimation;
    TileAnimationMgr m_animationMgr;
    bool m_won;
    bool m_lost;
    NodeBase* m_backgroundNode;
    NodeBase* m_skipAnimationNode;
    Str m_statusTimeText;
    Str m_statusMatchesText;
    Str m_statusTilesText;
    Str m_statusScoreText;
    Array<SolitaireTileInfo*> m_tiles;
    int m_tileIndices[36][30][10];
    int m_selectedTile;
    Array<int> m_firstFaces;
    Array<int> m_secondFaces;
    Array<int> m_playableIndices;
    Array<TileAnimationInfo*> m_movementAnimations;
    bool m_playFallSound;
    Array<SolitaireMatch*> m_availableMatches;
    Array<SolitaireMatch*> m_undoMatches;
    int m_tilesRemaining;
    int m_score;
    int m_undoCount;
    float m_elapsed;
    float m_autoSolveDelay;
    bool m_timerStopped;
    NodeBase* m_newGameButton;
    NodeBase* m_exitGameButton;
    NodeBase* m_newGameLabel;
    NodeBase* m_exitGameLabel;
    SolitaireTileInfo* m_hoveredTile;
    bool m_modified;
    bool m_timerEnabled;
    bool m_autoFinishTipShown;
    bool m_autoSolveAttempted;
    Array<NodeBase*> m_flashNodes;

  protected:
    friend class SolitaireTileInfo;
    void GeneratePurtyBrownBorder(NodeBase* node);
    bool IsCompletelyCovered(SolitaireTileInfo* tile);
    bool HasLowerRightNeighbor(SolitaireTileInfo* tile);
};
