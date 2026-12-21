#pragma once
#include "animation.h"
#include "sortedlist.h"

struct IDirect3DDevice9;

class AnimationMgr
{
  public:
    struct AnimationInfo
    {
        Animation* m_animation;
        int m_fromPieceType;
        int m_toPieceType;
        AnimationInfo(Animation* animation, int fromPieceType, int toPieceType)
            : m_animation(animation), m_fromPieceType(fromPieceType), m_toPieceType(toPieceType)
        {
        }
    };

    AnimationMgr();
    ~AnimationMgr();
    long OnCreateDevice(IDirect3DDevice9* device);
    void OnDestroyDevice();
    long OnResetDevice(IDirect3DDevice9* device);
    void AddAnimation(const Str& name, const Str& fileName, int fromPieceType, int toPieceType);
    float GetLength(int first, int second);
    void GetTransformation(int first, int second, float time, D3DXQUATERNION& rotation, D3DXVECTOR3& translation,
                           bool flipped);

  private:
    AnimationInfo* FindSuitableAnimation(int fromPieceType, int toPieceType, bool& swapped, bool& firstNegated,
                                         bool& secondNegated);

    SortedListW<AnimationInfo*> m_animations;
};

extern AnimationMgr g_AnimationMgr;
