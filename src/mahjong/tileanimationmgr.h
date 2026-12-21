#pragma once
#include "../purbleplace/state.h"
#include "../purbleplace/containers.h"

class AnimationState;
class NodeEmitter;
class NodeBase;
class UICanvas;

void __stdcall FireworkUpdate(float time, NodeEmitter* emitter, bool streak, bool trail);
void __stdcall TrailCreation(NodeEmitter* emitter, float value);
void __stdcall ExplosionCreation(NodeEmitter* emitter, float value, bool playSound);

class TileAnimationInfo
{
  public:
    TileAnimationInfo(int tileIndex, float delay, int fromX, int fromY, int toX, int toY) throw();

    int tileIndex;
    float fromX;
    float currentY;
    int toX;
    int toY;
    float delay;
    float velocityY;
    float accelerationX;
    float accelerationY;
};

enum ETileAnimationType
{
    TileAnimationRemove = 0,
    TileAnimationWin = 1
};

class TileAnimationMgr : public IEventListener
{
  public:
    TileAnimationMgr();
    virtual ~TileAnimationMgr();
    virtual void HandleEvent(Event* event);
    void Reset();
    void Init(UICanvas* canvas);
    void PlayWinAnimation();
    void PlayTileRemoveAnimation(unsigned int tile);
    void KillAllAnimations(bool killEffects);
    void UpdateAnimations(float time);
    void Cleanup();
    bool IsAnimationPlaying(ETileAnimationType type) const;
    bool IsAnyAnimationPlaying() const;
    bool HasAnyAnimationPlayed();

  private:
    void SetAnimationTypePlaying(ETileAnimationType type, bool playing);
    void CreateFireworkEffect();

  public:
    int m_matchAnimationCount;
    int m_winAnimationCount;
    int m_finishedAnimationCount;
    NodeBase* m_node;
    unsigned int m_starAnimation;
    unsigned int m_flameAnimation;
    unsigned int m_flowerAnimation;
    unsigned int m_bubbleAnimation;
    float m_winAnimationElapsed;
    float m_fireworkDelay;
    bool m_playing[2];
    bool m_played[2];
    Array<NodeBase*> m_nodes;
};
