#include "animationmgr.h"

// FUNCTION: CHESS 0x0102df71
long AnimationMgr::OnCreateDevice(IDirect3DDevice9* device)
{
    if (!m_animations.count)
        return 0;
    unsigned int i = 0;
    while (m_animations.values[i]->m_animation->OnCreateDevice(device) >= 0)
    {
        if (++i >= m_animations.count)
            return 0;
    }
    return E_FAIL;
}

// FUNCTION: CHESS 0x0102dfaa
void AnimationMgr::OnDestroyDevice()
{
    for (unsigned int i = 0; i < m_animations.count; ++i)
        m_animations.values[i]->m_animation->OnDestroyDevice();
}

// FUNCTION: CHESS 0x0102dfcd
AnimationMgr::AnimationInfo* AnimationMgr::FindSuitableAnimation(int fromPieceType, int toPieceType, bool& swapped,
                                                                 bool& firstNegated, bool& secondNegated)
{
    firstNegated = false;
    if (fromPieceType < 0)
    {
        firstNegated = true;
        fromPieceType = -fromPieceType;
    }

    secondNegated = false;
    if (toPieceType < 0)
    {
        secondNegated = true;
        toPieceType = -toPieceType;
    }

    swapped = false;
    if (toPieceType < fromPieceType)
    {
        swapped = true;
        int temp = fromPieceType;
        fromPieceType = toPieceType;
        toPieceType = temp;
    }

    for (unsigned int i = 0; i < m_animations.count; ++i)
    {
        AnimationInfo* info = m_animations.values[i];
        if (info->m_fromPieceType == fromPieceType && info->m_toPieceType == toPieceType)
            return info;
    }
    return 0;
}

// FUNCTION: CHESS 0x0102e032
AnimationMgr::AnimationMgr() : m_animations(16) {}

// FUNCTION: CHESS 0x0102e042
AnimationMgr::~AnimationMgr()
{
    for (unsigned int i = 0; i < m_animations.count; ++i)
    {
        AnimationInfo* info = m_animations.values[i];
        delete info->m_animation;
        info->m_animation = 0;
        delete info;
    }
}

// FUNCTION: CHESS 0x0102e08f
void AnimationMgr::AddAnimation(const Str& name, const Str& fileName, int fromPieceType, int toPieceType)
{
    Animation* animation = new Animation(fileName);
    AnimationInfo* info = new AnimationInfo(animation, fromPieceType, toPieceType);
    m_animations.Add(name.text, info);
}

// FUNCTION: CHESS 0x0102e0f8
float AnimationMgr::GetLength(int first, int second)
{
    bool swapped;
    bool firstNegated;
    bool secondNegated;
    AnimationInfo* info = FindSuitableAnimation(first, second, swapped, firstNegated, secondNegated);
    if (info && info->m_animation)
        return info->m_animation->GetLength();
    return 0.0f;
}

// FUNCTION: CHESS 0x0102e12e
void AnimationMgr::GetTransformation(int first, int second, float time, D3DXQUATERNION& rotation,
                                     D3DXVECTOR3& translation, bool flipped)
{
    bool swapped = false;
    bool firstNegated = false;
    bool secondNegated = false;
    AnimationInfo* info = FindSuitableAnimation(first, second, swapped, firstNegated, secondNegated);
    if (info && info->m_animation)
    {
        info->m_animation->GetTransformation(time, rotation, translation);
        if (swapped)
        {
            float temp = rotation.x;
            rotation.x = rotation.z;
            rotation.z = temp;
            temp = translation.x;
            translation.x = translation.z;
            translation.z = temp;
            rotation.z = -rotation.z;
            rotation.x = -rotation.x;
        }
        if (firstNegated)
        {
            rotation.z = -rotation.z;
            translation.x = -translation.x;
        }
        if (secondNegated)
        {
            rotation.x = -rotation.x;
            translation.z = -translation.z;
        }
        if (flipped)
        {
            rotation.x = -rotation.x;
            rotation.z = -rotation.z;
        }
    }
    else
    {
        translation.x = 0.0f;
        translation.y = 0.0f;
        translation.z = 0.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        rotation.w = 1.0f;
    }
}

// FUNCTION: CHESS 0x0104276b
long AnimationMgr::OnResetDevice(IDirect3DDevice9* device)
{
    return 0;
}
