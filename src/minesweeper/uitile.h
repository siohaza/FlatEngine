#pragma once
#include "../purbleplace/containers.h"
#include "../purbleplace/state.h"
#include "../runtime/oberlib/str.h"
#include "types.h"
#include "game.h"

class UIBoardCanvas;
class NodeSprite;
class NodeBase;
class Event;
class Str;

struct UITileConstructionInfo
{
    UITileConstructionInfo();
    ~UITileConstructionInfo();

    NodeBase* parent;
    UIBoardCanvas* canvas;
    int rowCount;
    Str path0;
    Str path1;
    Str path2;
    Str path3;
    Str path4;
    Str path5;
    Str path6;
    Str path7;
    Str path8;
    Str path9;
    int tileWidth;
    int tileSize;
    int frameOffsetX;
    int frameOffsetY;
    int mineExplodeXOffset;
    int mineExplodeYOffset;
    int labelXOffset;
    int labelYOffset;
    int labelWidth;
    int labelHeight;
};

// VTABLE: MINESWEEPER 0x0100a520
class UITile : public IEventListener
{
  public:
    UITile(UITileConstructionInfo& info, int column, int row);
    virtual ~UITile();
    virtual void HandleEvent(Event* event);

    static void __stdcall DestroyBaseNodes();
    void SetHighlight(bool visible);
    static void __stdcall HandleEsc();
    static void __stdcall ClearRumble();
    static void __stdcall StartRumble(bool left);
    static void __stdcall EndRumble(bool left);
    bool IsNumberVisible();
    void QuickFadeOutFlag();
    void RemoveDisarmAnimation();
    void RemoveExplosionAnimation();
    void RemoveInvalidMoveAnimation();
    void StartInvalidMoveAnimation();
    void StartDisarmAnimation();
    void StartExplosionAnimation();
    NodeSprite* ShowBadGuess();
    void RemoveBadGuess();
    NodeSprite* ShowFlag();
    void RemoveFlag();
    NodeSprite* ShowMine();
    void RemoveMine();
    NodeSprite* ShowNumber(ETileStatus status);
    void RemoveNumber();
    NodeSprite* ShowQuestionMark();
    void RemoveQuestionMark();
    NodeSprite* ShowLeftShadow(int alpha);
    void RemoveLeftShadow();
    NodeSprite* ShowUpperShadow(int alpha);
    void RemoveUpperShadow();
    void SetTopVisible(bool visible);
    void SetTopAlpha(int alpha);
    static void __stdcall MoveBackRowsToBack(UITileConstructionInfo& info);
    static void __stdcall ResetBase();
    void Refresh(ETileStatus status, bool isMine, bool showMines, EGameState gameState);

  private:
    static NodeSprite* __stdcall createChildTileSprite(NodeBase* parent, Str& path);

  public:
    static bool __stdcall InitBaseNodes(UITileConstructionInfo& info, Str& explosionSprite, Str& disarmSprite,
                                        Str& disarmFrameAnim, Str& alphaPulseAnim, Str& alphaFadeInAnim,
                                        Str& alphaFadeOutAnim, Str& explosionAnim);

    NodeSprite* highlight;
    NodeSprite* top;
    NodeSprite* focusNode;
    NodeSprite* explosionAnimationBase;
    NodeSprite* disarmAnimationBase;
    int column;
    int row;
    bool explosionQueued;
    bool dirty;
    UIBoardCanvas* canvas;
    NodeSprite* mine;
    NodeSprite* flag;
    NodeSprite* badGuess;
    NodeSprite* questionMark;
    NodeSprite* number;
    NodeSprite* upperShadow;
    NodeSprite* leftShadow;
    bool covered;
    unsigned int invalidMoveAnimationId;
    unsigned int explosionAnimationId;
    unsigned int disarmAnimationId;
    unsigned int alphaFadeInAnimationId;

  private:
    static bool _bothButtonsWereDown;
    static bool _mouseDownWasCanceled;
    static UITile* _pMouseEnterNode;
    static int _leftRumbleCount;
    static int _rightRumbleCount;
    static int _tileWidth;
    static int _tileSize;
    static unsigned int _alphaQuickPulseAnimationId;
    static unsigned int _alphaQuickFadeOutAnimationId;
    static unsigned int _alphaQuickFadeInAnimationId;
    static unsigned int _disarmFrameControlAnimationId;
    static unsigned int _explosionControlAnimationId;
    static int _mineExplodeXOffset;
    static int _mineExplodeYOffset;
    static UITile* _mouseDragNode;
    static NodeSprite* _pExplosionAnimatedSpriteBase;
    static NodeSprite* _pDisarmAnimatedSpriteBase;
    static NodeSprite* _pHighlightSpriteBase;
    static NodeSprite* _pTopSpriteBase;
    static NodeSprite* _pFlagSpriteBase;
    static NodeSprite* _pMineSpriteBase;
    static NodeSprite* _pBadGuessSpriteBase;
    static NodeSprite* _pQuestionMarkSpriteBase;
    static NodeSprite* _pNumberSpriteBase;
    static NodeSprite* _pUpperShadowBase;
    static NodeSprite* _pLeftShadowBase;
    static NodeBase* _pShadowLayerContainer;
    static NodeBase* _pLabelLayerContainer;
    static NodeBase* _pTopLayerContainer;
    static NodeBase* _pHighlightLayerContainer;
    static NodeBase* _pFlagLayerContainer;
    static NodeBase* _pXLayerContainer;
    static NodeBase* _pAnimLayerContainer;
    static Array<NodeBase*> _backContainerRows;
    static Array<NodeSprite*> _backSpriteRowBases;
    static Array<NodeSprite*> _accessibilityGroups;
};
