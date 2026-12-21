#include <math.h>
#include "stringconstants.h"
#include "state.h"
#include "nodebase.h"
#include "widgets.h"
#include "engine.h"
#include "timer.h"
#include "../oberlib/dialog.h"
#include "../oberlib/logging.h"
#include "xmlnode.h"
#include "../oberengine/sheet.h"
#include <d3d9.h>
#include <wchar.h>
#include <string.h>
#include <stdlib.h>

#pragma intrinsic(wcslen)

class Card;
class ButtonTool;
class XmlNode;

namespace
{
enum RuntimeAffect
{
    AffectCurrentFrame = 1,
    AffectAlpha,
    AffectScale,
    AffectXScale,
    AffectYScale,
    AffectXPosition,
    AffectYPosition
};

enum RuntimeAnimatorKind
{
    AnimatorAbsolute = 0,
    AnimatorRelative,
    AnimatorTargeted
};

struct RuntimeAnimatorResource
{
    int affect;
    int kind;
    int startValue;
    int endValue;
    float time;
    unsigned int messages[16];
    unsigned int messageCount;
    wchar_t* completeText;
};

struct RuntimeBlockResource
{
    int first;
    int count;
    float startTime;
    float duration;
};

struct RuntimeAnimationResource
{
    unsigned int id;
    bool sendComplete;
    float duration;
    RuntimeAnimatorResource* animators;
    unsigned int animatorCount;
    unsigned int animatorCapacity;
    RuntimeBlockResource* blocks;
    unsigned int blockCount;
    unsigned int blockCapacity;
    RuntimeAnimationResource* next;
};

struct RuntimeAnimatorState
{
    const RuntimeAnimatorResource* resource;
    float percent;
    float fractional;
    bool done;
};

struct RuntimeAnimationState
{
    NodeBase* owner;
    unsigned int handle;
    RuntimeAnimationResource* animation;
    float time;
    int blockIndex;
    bool playing;
    bool reverse;
    bool completed;
    bool suppressEvents;
    RuntimeAnimatorState* components;
    int componentCount;
    RuntimeAnimationState* next;
};

RuntimeAnimationState* g_runtimeAnimations;
RuntimeAnimationResource* g_runtimeAnimationResources;
unsigned int g_nextRuntimeAnimationHandle = 1;
unsigned int g_nextRuntimeResourceId = 1;

RuntimeAnimationState* FindRuntimeAnimation(NodeBase* owner, unsigned int handle)
{
    for (RuntimeAnimationState* state = g_runtimeAnimations; state; state = state->next)
    {
        if (state->owner == owner && state->handle == handle)
            return state;
    }
    return 0;
}

bool StateStillAlive(RuntimeAnimationState* state)
{
    for (RuntimeAnimationState* item = g_runtimeAnimations; item; item = item->next)
    {
        if (item == state)
            return true;
    }
    return false;
}

void DispatchAnimationFrame(NodeBase* owner, unsigned int handle, const wchar_t* text)
{
    Event_AnimationFrame event;
    event.animationTarget = owner;
    event.sender = owner;
    event.type = Event::AnimationFrame;
    event.animationId = handle;
    if (text)
        event.SetEventText(text);
    owner->HandleEvent(&event);
}

void DispatchAnimationComplete(NodeBase* owner, unsigned int handle)
{
    Event_AnimationComplete event;
    event.animationTarget = owner;
    event.sender = owner;
    event.type = Event::AnimationComplete;
    event.animationId = handle;
    owner->HandleEvent(&event);
}

void DispatchAnimationInt(NodeBase* owner, unsigned int handle, unsigned int value)
{
    Event_AnimationInt event;
    event.animationTarget = owner;
    event.sender = owner;
    event.type = Event::AnimationInt;
    event.animationId = handle;
    event.value = value;
    owner->HandleEvent(&event);
}

int AffectFromName(const wchar_t* name, unsigned int typeIndex)
{
    if (!wcscmp(name, L"CurrentFrame"))
        return AffectCurrentFrame;
    if (!wcscmp(name, L"Alpha"))
        return AffectAlpha;
    if (!wcscmp(name, L"Scale"))
        return AffectScale;
    if (!wcscmp(name, L"XScale"))
        return AffectXScale;
    if (!wcscmp(name, L"YScale"))
        return AffectYScale;
    if (!wcscmp(name, L"XPosition"))
        return AffectXPosition;
    if (!wcscmp(name, L"YPosition"))
        return AffectYPosition;
    if (!wcscmp(name, L"Position"))
        return typeIndex == 0 ? AffectXPosition : AffectYPosition;
    return 0;
}

unsigned int AffectCount(const wchar_t* name)
{
    if (!wcscmp(name, L"Position"))
        return 2;
    if (!wcscmp(name, L"CurrentFrame") || !wcscmp(name, L"Alpha") || !wcscmp(name, L"Scale") ||
        !wcscmp(name, L"XScale") || !wcscmp(name, L"YScale") || !wcscmp(name, L"XPosition") ||
        !wcscmp(name, L"YPosition"))
        return 1;
    return 0;
}

void AddAnimatorResource(RuntimeAnimationResource* desc, const RuntimeAnimatorResource& animator)
{
    if (desc->animatorCount == desc->animatorCapacity)
    {
        unsigned int capacity = desc->animatorCapacity ? desc->animatorCapacity * 2 : 8;
        RuntimeAnimatorResource* grown = new RuntimeAnimatorResource[capacity];
        for (unsigned int i = 0; i < desc->animatorCount; ++i)
            grown[i] = desc->animators[i];
        delete[] desc->animators;
        desc->animators = grown;
        desc->animatorCapacity = capacity;
    }
    desc->animators[desc->animatorCount++] = animator;
}

void AddBlockResource(RuntimeAnimationResource* desc, int first, int count)
{
    if (count <= 0)
        return;
    if (desc->blockCount == desc->blockCapacity)
    {
        unsigned int capacity = desc->blockCapacity ? desc->blockCapacity * 2 : 4;
        RuntimeBlockResource* grown = new RuntimeBlockResource[capacity];
        for (unsigned int i = 0; i < desc->blockCount; ++i)
            grown[i] = desc->blocks[i];
        delete[] desc->blocks;
        desc->blocks = grown;
        desc->blockCapacity = capacity;
    }
    RuntimeBlockResource& block = desc->blocks[desc->blockCount++];
    block.first = first;
    block.count = count;
    block.startTime = 0.0f;
    block.duration = 0.0f;
}

void ParseRuntimeAnimation(RuntimeAnimationResource* desc, const XmlNode* root)
{
    int blockStart = 0;
    unsigned int childCount = root->GetChildCount();
    for (unsigned int i = 0; i < childCount; ++i)
    {
        const XmlNode* node = root->GetChild(i);
        if (!node)
            continue;
        if (node->MatchName(L"WaitForComplete"))
        {
            AddBlockResource(desc, blockStart, static_cast<int>(desc->animatorCount) - blockStart);
            blockStart = static_cast<int>(desc->animatorCount);
            continue;
        }
        if (node->MatchName(L"SendAnimationComplete"))
        {
            desc->sendComplete = true;
            continue;
        }
        if (!node->MatchName(L"Animation"))
            continue;

        wchar_t affectName[64];
        const XmlNode* affectNode = node->XPathElementSearchSingle(L"/Affects");
        if (!affectNode || !affectNode->GetNodeValue(affectName, 64))
        {
            Log(0x200u, L"Malformed animation: missing Affects tag");
            continue;
        }
        unsigned int affectCount = AffectCount(affectName);
        if (!affectCount)
        {
            Log(0x200u, L"Invalid animation affector: %s", affectName);
            continue;
        }

        unsigned int typeCount = 0;
        const XmlNode** types = node->XPathElementSearch(L"/Type", &typeCount);
        if (!types || typeCount != affectCount)
        {
            Log(0x200u, L"Invalid animation type count when parsing %s", affectName);
            delete[] types;
            continue;
        }

        unsigned int messages[16];
        unsigned int messageCount = 0;
        if (affectCount == 1 && AffectFromName(affectName, 0) == AffectCurrentFrame)
        {
            unsigned int xmlMessageCount = 0;
            const XmlNode** messageNodes = node->XPathElementSearch(L"/IntMessage", &xmlMessageCount);
            if (messageNodes)
            {
                for (unsigned int m = 0; m < xmlMessageCount && messageCount < 16; ++m)
                {
                    wchar_t text[64];
                    if (!messageNodes[m] || !messageNodes[m]->GetNodeValue(text, 64))
                        continue;
                    messages[messageCount++] = static_cast<unsigned int>(wcstoul(text, 0, 10));
                }
                delete[] messageNodes;
            }
        }

        for (unsigned int t = 0; t < affectCount; ++t)
        {
            const XmlNode* type = types[t];
            wchar_t* typeName = type ? type->XPathAttributeSearchSingle(L"/@Name") : 0;
            if (!type || !typeName)
            {
                delete[] typeName;
                continue;
            }
            RuntimeAnimatorResource animator;
            memset(&animator, 0, sizeof(animator));
            animator.affect = AffectFromName(affectName, t);
            animator.completeText = 0;
            if (!wcscmp(typeName, L"LinearRelative"))
            {
                animator.kind = AnimatorRelative;
                animator.endValue = type->GetXmlInt(L"/Count", 0);
            }
            else if (!wcscmp(typeName, L"LinearAbsolute"))
            {
                animator.kind = AnimatorAbsolute;
                animator.startValue = type->GetXmlInt(L"/Start", 0);
                animator.endValue = type->GetXmlInt(L"/End", 0);
            }
            else if (!wcscmp(typeName, L"LinearTargeted"))
            {
                animator.kind = AnimatorTargeted;
                animator.endValue = type->GetXmlInt(L"/Target", 0);
            }
            else
            {
                Log(0x200u, L"Invalid animator type: %s", typeName);
                delete[] typeName;
                continue;
            }
            delete[] typeName;
            animator.time = type->GetXmlFloat(L"/Time", 0.0f);
            if (animator.time < 0.0f)
                animator.time = 0.0f;
            if (t == 0 && affectCount == 1 && animator.affect == AffectCurrentFrame)
            {
                animator.messageCount = messageCount;
                for (unsigned int m = 0; m < messageCount; ++m)
                    animator.messages[m] = messages[m];
            }
            if (t == 0)
                animator.completeText = node->GetXmlStringAlloc(L"/SendComplete");
            AddAnimatorResource(desc, animator);
        }
        delete[] types;
    }
    AddBlockResource(desc, blockStart, static_cast<int>(desc->animatorCount) - blockStart);

    float cursor = 0.0f;
    for (unsigned int b = 0; b < desc->blockCount; ++b)
    {
        RuntimeBlockResource& block = desc->blocks[b];
        float duration = 0.0f;
        for (int i = 0; i < block.count; ++i)
        {
            const RuntimeAnimatorResource& animator = desc->animators[block.first + i];
            if (animator.time > duration)
                duration = animator.time;
        }
        block.startTime = cursor;
        block.duration = duration;
        cursor += duration;
    }
    desc->duration = cursor > 0.0f ? cursor : 0.25f;
}

int GetAffectValue(NodeBase* owner, int affect)
{
    if (!owner)
        return 0;
    switch (affect)
    {
    case AffectCurrentFrame:
        return owner->InheritsFrom(SpriteNode) ? static_cast<int>(static_cast<NodeSprite*>(owner)->currentFrame) : 0;
    case AffectAlpha:
        return owner->InheritsFrom(SpriteNode) ? static_cast<NodeSprite*>(owner)->alpha : 0;
    case AffectScale:
        return static_cast<int>(owner->scale);
    case AffectXScale:
        return static_cast<int>(owner->xScale);
    case AffectYScale:
        return static_cast<int>(owner->yScale);
    case AffectXPosition:
        return owner->x;
    case AffectYPosition:
        return owner->y;
    default:
        return 0;
    }
}

void SetAffectValue(NodeBase* owner, int affect, int value)
{
    if (!owner)
        return;
    switch (affect)
    {
    case AffectCurrentFrame:
        if (owner->InheritsFrom(SpriteNode))
            static_cast<NodeSprite*>(owner)->SetCurrentFrame(static_cast<unsigned int>(value));
        break;
    case AffectAlpha:
        if (owner->InheritsFrom(SpriteNode))
            static_cast<NodeSprite*>(owner)->SetAlpha(value);
        break;
    case AffectScale:
        owner->SetScale(value < 0 ? 0 : static_cast<unsigned int>(value));
        break;
    case AffectXScale:
        owner->SetXScale(value < 0 ? 0 : static_cast<unsigned int>(value));
        break;
    case AffectYScale:
        owner->SetYScale(value < 0 ? 0 : static_cast<unsigned int>(value));
        break;
    case AffectXPosition:
        owner->SetPosition(value, owner->y);
        break;
    case AffectYPosition:
        owner->SetPosition(owner->x, value);
        break;
    default:
        break;
    }
}

bool AnimatorHasMessage(const RuntimeAnimatorResource* resource, unsigned int value)
{
    for (unsigned int i = 0; i < resource->messageCount; ++i)
    {
        if (resource->messages[i] == value)
            return true;
    }
    return false;
}

void ApplyAnimatorDelta(RuntimeAnimationState* state, RuntimeAnimatorState* component, float delta)
{
    const RuntimeAnimatorResource* resource = component->resource;
    NodeBase* owner = state->owner;
    float accumulator = component->fractional + delta;
    component->fractional = accumulator;
    while (component->fractional >= 1.0f)
    {
        int value = GetAffectValue(owner, resource->affect) + 1;
        SetAffectValue(owner, resource->affect, value);
        if (!state->suppressEvents && AnimatorHasMessage(resource, static_cast<unsigned int>(value)))
        {
            DispatchAnimationInt(owner, state->handle, static_cast<unsigned int>(value));
            if (!StateStillAlive(state))
                return;
        }
        component->fractional -= 1.0f;
    }
    while (component->fractional <= -1.0f)
    {
        int value = GetAffectValue(owner, resource->affect) - 1;
        SetAffectValue(owner, resource->affect, value);
        if (!state->suppressEvents && AnimatorHasMessage(resource, static_cast<unsigned int>(value)))
        {
            DispatchAnimationInt(owner, state->handle, static_cast<unsigned int>(value));
            if (!StateStillAlive(state))
                return;
        }
        component->fractional += 1.0f;
    }
}

void ResetAnimationBlock(RuntimeAnimationState* state, int blockIndex)
{
    delete[] state->components;
    state->components = 0;
    state->componentCount = 0;
    state->blockIndex = blockIndex;
    RuntimeAnimationResource* animation = state->animation;
    if (!animation || blockIndex < 0 || static_cast<unsigned int>(blockIndex) >= animation->blockCount)
    {
        state->completed = true;
        return;
    }
    const RuntimeBlockResource& block = animation->blocks[blockIndex];
    state->componentCount = block.count;
    if (block.count > 0)
    {
        state->components = new RuntimeAnimatorState[block.count];
        for (int i = 0; i < block.count; ++i)
        {
            RuntimeAnimatorState& component = state->components[i];
            component.resource = &animation->animators[block.first + i];
            component.percent = state->reverse ? 100000.0f : 0.0f;
            component.fractional = 0.0f;
            component.done = false;
        }
    }
    state->time = block.startTime + (state->reverse ? block.duration : 0.0f);
}

void ResetAnimationState(RuntimeAnimationState* state)
{
    RuntimeAnimationResource* animation = state->animation;
    int blockIndex = 0;
    if (animation && animation->blockCount && state->reverse)
        blockIndex = static_cast<int>(animation->blockCount) - 1;
    state->completed = false;
    ResetAnimationBlock(state, blockIndex);
}

void UpdateAnimationState(RuntimeAnimationState* state)
{
    if (!state->playing || state->completed || !state->animation)
        return;
    const float tick = 1.0f / 30.0f;
    state->time += state->reverse ? -tick : tick;
    bool allDone = true;
    unsigned int handle = state->handle;
    NodeBase* owner = state->owner;
    for (int i = 0; i < state->componentCount; ++i)
    {
        RuntimeAnimatorState* component = &state->components[i];
        const RuntimeAnimatorResource* resource = component->resource;
        if (component->done)
            continue;
        float ticks = resource->time * 30.0f;
        if (ticks < 1.0f)
            ticks = 1.0f;
        float change = 100000.0f / ticks;
        if (state->reverse)
        {
            component->percent -= change;
            if (component->percent <= 0.0f)
            {
                component->percent = 0.0f;
                component->done = true;
            }
        }
        else
        {
            component->percent += change;
            if (component->percent >= 100000.0f)
            {
                component->percent = 100000.0f;
                component->done = true;
            }
        }

        switch (resource->kind)
        {
        case AnimatorAbsolute:
        {
            float progress = component->percent / 100000.0f;
            float desired = static_cast<float>(resource->startValue) +
                            static_cast<float>(resource->endValue - resource->startValue) * progress;
            int current = GetAffectValue(owner, resource->affect);
            ApplyAnimatorDelta(state, component, desired - static_cast<float>(current));
            break;
        }
        case AnimatorRelative:
        {
            float delta = static_cast<float>(resource->endValue) / ticks;
            if (state->reverse)
                delta = -delta;
            ApplyAnimatorDelta(state, component, delta);
            break;
        }
        case AnimatorTargeted:
        {
            float remaining = resource->time - component->percent / 100000.0f * resource->time;
            int current = GetAffectValue(owner, resource->affect);
            float delta;
            if (remaining >= 0.0001f)
                delta = static_cast<float>(resource->endValue - current) / (remaining * 30.0f);
            else
                delta = static_cast<float>(resource->endValue - current);
            ApplyAnimatorDelta(state, component, delta);
            break;
        }
        default:
            break;
        }
        if (!StateStillAlive(state) || state->owner != owner)
            return;
        if (component->done && resource->completeText && !state->suppressEvents)
        {
            DispatchAnimationFrame(owner, handle, resource->completeText);
            if (!StateStillAlive(state) || state->owner != owner)
                return;
        }
        if (!component->done)
            allDone = false;
    }

    if (!allDone)
        return;
    RuntimeAnimationResource* animation = state->animation;
    int nextBlock = state->reverse ? state->blockIndex - 1 : state->blockIndex + 1;
    if (nextBlock < 0 || static_cast<unsigned int>(nextBlock) >= animation->blockCount)
    {
        state->completed = true;
        state->playing = false;
        if (animation->sendComplete && !state->suppressEvents)
            DispatchAnimationComplete(owner, handle);
    }
    else
    {
        ResetAnimationBlock(state, nextBlock);
    }
}

void UpdateNodeAnimations(NodeBase* owner, float deltaTime)
{
    if (deltaTime <= 0.0f)
        return;
    Array<unsigned int> handles;
    for (RuntimeAnimationState* state = g_runtimeAnimations; state; state = state->next)
    {
        if (state->owner == owner && state->playing && !state->completed)
            handles.Add(state->handle);
    }
    for (unsigned int i = 0; i < handles.count; ++i)
    {
        RuntimeAnimationState* state = FindRuntimeAnimation(owner, handles.data[i]);
        if (state)
            UpdateAnimationState(state);
    }
}

RuntimeAnimationResource* FindRuntimeResource(unsigned int id)
{
    for (RuntimeAnimationResource* resource = g_runtimeAnimationResources; resource; resource = resource->next)
    {
        if (resource->id == id)
            return resource;
    }
    return 0;
}

void RemoveNodeAnimations(NodeBase* owner)
{
    RuntimeAnimationState** link = &g_runtimeAnimations;
    while (*link)
    {
        RuntimeAnimationState* state = *link;
        if (state->owner == owner)
        {
            *link = state->next;
            delete[] state->components;
            operator delete(state);
        }
        else
        {
            link = &state->next;
        }
    }
}
}
unsigned int __stdcall ResourceAnimation::Create(const wchar_t* name, unsigned int length)
{
    (void)length;
    RuntimeAnimationResource* desc = new RuntimeAnimationResource;
    memset(desc, 0, sizeof(RuntimeAnimationResource));
    desc->id = g_nextRuntimeResourceId++;
    desc->sendComplete = true;
    desc->duration = 0.25f;
    if (g_pXmlManager && name)
    {
        const XmlNode* root = g_pXmlManager->GetXml(name);
        if (root)
            ParseRuntimeAnimation(desc, root);
        else
            Log(0x200u, L"Invalid animation Xml: %s", name);
    }
    desc->next = g_runtimeAnimationResources;
    g_runtimeAnimationResources = desc;
    return desc->id;
}

static unsigned int CreateFrameAnimationResource(const NodeSprite::Animation& clip, unsigned int fps)
{
    RuntimeAnimationResource* desc = new RuntimeAnimationResource;
    memset(desc, 0, sizeof(RuntimeAnimationResource));
    desc->id = g_nextRuntimeResourceId++;
    desc->sendComplete = true;
    unsigned int frames = clip.frameCount ? clip.frameCount : 1;
    float duration = fps ? static_cast<float>(frames) / static_cast<float>(fps) : 0.25f;
    if (duration <= 0.0f)
        duration = 0.25f;
    desc->duration = duration;
    RuntimeAnimatorResource animator;
    memset(&animator, 0, sizeof(animator));
    animator.affect = AffectCurrentFrame;
    animator.kind = AnimatorAbsolute;
    animator.startValue = 0;
    animator.endValue = static_cast<int>(frames - 1);
    animator.time = duration;
    AddAnimatorResource(desc, animator);
    AddBlockResource(desc, 0, 1);
    desc->blocks[0].startTime = 0.0f;
    desc->blocks[0].duration = duration;
    desc->next = g_runtimeAnimationResources;
    g_runtimeAnimationResources = desc;
    return desc->id;
}

static NodeSprite* LoadStyleSprite(const XmlNode* style, const wchar_t* key, NodeBase* parent)
{
    if (!style || !parent)
        return 0;
    wchar_t* path = style->GetXmlStringAlloc(key);
    if (!path)
        return 0;
    NodeBase* node = NodeBase::Create(path, parent);
    delete[] path;
    if (!node || !node->InheritsFrom(SpriteNode))
        return 0;
    return static_cast<NodeSprite*>(node);
}

static NodeButton* LoadStyleButton(const XmlNode* style, const wchar_t* key, NodeBase* parent)
{
    if (!style || !parent)
        return 0;
    wchar_t* path = style->GetXmlStringAlloc(key);
    if (!path)
        return 0;
    NodeBase* node = NodeBase::Create(path, parent);
    delete[] path;
    if (!node || !node->InheritsFrom(SpriteNode))
        return 0;
    return static_cast<NodeButton*>(node);
}

static bool ReadLocalizedStyleText(const XmlNode* style, const wchar_t* path, wchar_t* out, unsigned int capacity)
{
    if (!style || !out || !capacity)
        return false;
    wchar_t* raw = style->GetXmlStringAlloc(path);
    if (!raw)
        return false;
    wchar_t* localized = LocalizeMessage(raw);
    delete[] raw;
    if (!localized)
    {
        out[0] = 0;
        return false;
    }
    wcsncpy_s(out, capacity, localized, _TRUNCATE);
    LocalFree(localized);
    return true;
}

static int ReadLocalizedStyleInt(const XmlNode* style, const wchar_t* path, int fallback)
{
    wchar_t text[128];
    if (!ReadLocalizedStyleText(style, path, text, 128))
        return fallback;
    return static_cast<int>(wcstol(text, 0, 10));
}

static unsigned int CreateStyleFont(const XmlNode* style, const wchar_t* facePath, const wchar_t* sizePath,
                                    const wchar_t* boldPath, int defaultSize, const wchar_t* defaultFace)
{
    wchar_t face[128];
    if (!ReadLocalizedStyleText(style, facePath, face, 128))
        wcsncpy_s(face, 128, defaultFace, _TRUNCATE);
    int size = ReadLocalizedStyleInt(style, sizePath, defaultSize);
    if (size < 1)
        size = 1;

    bool bold = style->GetXmlInt(boldPath, -1) > 0;
    unsigned int font = 0;
    if (g_pTextRenderer)
        g_pTextRenderer->CreateDXFont(&font, static_cast<unsigned int>(size), face, bold, false, false);
    return font;
}

static void SetTipHitTest(NodeBase* node, bool enabled)
{
    if (!node)
        return;
    node->interactive = enabled;
    for (unsigned int i = 0; i < node->children.count; ++i)
        SetTipHitTest(node->children.data[i], enabled);
}

static void SetTipAlphaRecursive(NodeBase* node, int alpha)
{
    if (!node)
        return;
    if (node->InheritsFrom(SpriteNode))
        static_cast<NodeSprite*>(node)->SetAlpha(alpha);
    for (unsigned int i = 0; i < node->children.count; ++i)
        SetTipAlphaRecursive(node->children.data[i], alpha);
}

Tip::Tip(NodeBase* tipOwner)
    : owner(tipOwner), container(0), back(0), leftBorder(0), rightBorder(0), topBorder(0), bottomBorder(0), ulCorner(0),
      urCorner(0), llCorner(0), lrCorner(0), titleLabel(0), bodyLabel(0), infoSprite(0), closeButton(0),
      customSprite(0), width(0), height(0), titleOffsetX(5), titleOffsetY(0), bodyOffsetX(5), bodyOffsetY(0),
      closeButtonOffsetX(6), closeButtonOffsetY(6), imageWidth(0), imageHeight(0), minWidth(0), minHeight(0),
      maxWidth(0), maxHeight(0), fadeAlpha(255), timerEvent(0), rolloverDisabled(false)
{
}

Tip::~Tip()
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (container)
    {
        container->SetVisible(false);
        if (closeButton)
            closeButton->RemoveListener(this);
        container->RemoveListener(this);
        if (g_pRenderManager)
            g_pRenderManager->UnregisterTopLevelNode(container);
        if (g_pUserInterface)
        {
            container->DeleteAllChildren();
            container->DeleteSelf();
        }
        else
        {
            delete container;
        }
        container = 0;
    }
    closeButton = 0;
    back = 0;
    leftBorder = rightBorder = topBorder = bottomBorder = 0;
    ulCorner = urCorner = llCorner = lrCorner = 0;
    titleLabel = bodyLabel = 0;
    infoSprite = customSprite = 0;
}

bool Tip::Initialize(const Tip::TipSource* source, bool pinResources)
{
    if (!source || !source->parent || !source->stylePath || !g_pXmlManager)
        return false;
    const XmlNode* style = g_pXmlManager->GetXml(source->stylePath);
    if (!style)
    {
        Log(0x2000u, L"Invalid style xml: %s", source->stylePath);
        return false;
    }

    container = NodeBase::CreateFromType(ConUI::baseNodeType, source->parent, true);
    if (!container)
        return false;
    container->SetAccessName(L"|896|");
    container->SetAccessible(true, 0x10);

    back = LoadStyleSprite(style, L"/Back", container);
    leftBorder = LoadStyleSprite(style, L"/LeftBorder", container);
    rightBorder = LoadStyleSprite(style, L"/RightBorder", container);
    topBorder = LoadStyleSprite(style, L"/TopBorder", container);
    bottomBorder = LoadStyleSprite(style, L"/BottomBorder", container);
    ulCorner = LoadStyleSprite(style, L"/ULCorner", container);
    urCorner = LoadStyleSprite(style, L"/URCorner", container);
    llCorner = LoadStyleSprite(style, L"/LLCorner", container);
    lrCorner = LoadStyleSprite(style, L"/LRCorner", container);
    if (!back)
        return false;

    titleLabel = static_cast<NodeLabel*>(NodeBase::CreateFromType(L"Label", container, true));
    if (!titleLabel)
        return false;
    titleLabel->SetText(source->title ? source->title : L"");
    titleLabel->SetAccessName(L"|895|");

    bodyLabel = static_cast<NodeLabel*>(NodeBase::CreateFromType(L"Label", container, true));
    if (!bodyLabel)
        return false;
    bodyLabel->SetJustify(0x80);
    bodyLabel->SetText(source->message ? source->message : L"");
    bodyLabel->SetAccessName(L"|894|");

    infoSprite = LoadStyleSprite(style, L"/InfoSprite", container);
    closeButton = LoadStyleButton(style, L"/CloseButton", container);
    if (closeButton)
    {
        closeButton->SetAccessName(L"|885|");
        closeButton->SetAccessDefaultAction(L"|886|");
        closeButton->SetAccessDescription(L"|887|");
        closeButton->AddListener(this);
    }

    unsigned int titleFont =
        CreateStyleFont(style, L"/TitleFontFace", L"/TitleFontSize", L"/TitleFontBold", 12, L"Segoe UI");
    unsigned int bodyFont =
        CreateStyleFont(style, L"/BodyFontFace", L"/BodyFontSize", L"/BodyFontBold", 8, L"Segoe UI");
    unsigned int titleColor = style->GetXmlHex(L"/TitleFontColor", 0x014D9C);
    unsigned int bodyColor = style->GetXmlHex(L"/BodyFontColor", 0x494A4D);
    titleLabel->SetFont(titleFont);
    titleLabel->SetColor(titleColor);
    bodyLabel->SetFont(bodyFont);
    bodyLabel->SetColor(bodyColor);

    titleOffsetX = style->GetXmlUInt(L"/TitleOffsetX", 5);
    titleOffsetY = style->GetXmlUInt(L"/TitleOffsetY", 0);
    bodyOffsetX = style->GetXmlUInt(L"/BodyOffsetX", 5);
    bodyOffsetY = style->GetXmlUInt(L"/BodyOffsetY", 0);
    closeButtonOffsetX = style->GetXmlUInt(L"/CloseButtonOffsetX", 6);
    closeButtonOffsetY = style->GetXmlUInt(L"/CloseButtonOffsetY", 6);
    imageWidth = source->imageWidth;
    imageHeight = source->imageHeight;
    minWidth = source->minWidth;
    minHeight = source->minHeight;
    maxWidth = source->maxWidth;
    maxHeight = source->maxHeight;

    if (source->sprite)
    {
        customSprite = source->sprite;
        NodeBase* spriteParent = back ? static_cast<NodeBase*>(back) : container;
        if (customSprite->parent)
            spriteParent->ImportNode(customSprite);
        else
        {
            customSprite->parent = spriteParent;
            spriteParent->children.Add(customSprite);
        }
        SetTipHitTest(customSprite, false);
    }

    SetTipHitTest(back, false);
    SetTipHitTest(leftBorder, false);
    SetTipHitTest(rightBorder, false);
    SetTipHitTest(topBorder, false);
    SetTipHitTest(bottomBorder, false);
    SetTipHitTest(ulCorner, false);
    SetTipHitTest(urCorner, false);
    SetTipHitTest(llCorner, false);
    SetTipHitTest(lrCorner, false);
    SetTipHitTest(titleLabel, false);
    SetTipHitTest(bodyLabel, false);
    SetTipHitTest(infoSprite, false);
    container->interactive = true;
    container->hitTestEnabled = true;

    container->AddListener(this);

    if (pinResources)
    {
        if (back)
            back->Pin();
        if (leftBorder)
            leftBorder->Pin();
        if (rightBorder)
            rightBorder->Pin();
        if (topBorder)
            topBorder->Pin();
        if (bottomBorder)
            bottomBorder->Pin();
        if (ulCorner)
            ulCorner->Pin();
        if (urCorner)
            urCorner->Pin();
        if (llCorner)
            llCorner->Pin();
        if (lrCorner)
            lrCorner->Pin();
        if (infoSprite)
            infoSprite->Pin();
        if (closeButton)
            closeButton->Pin();
    }

    Arrange();
    if (g_pRenderManager)
        g_pRenderManager->RegisterTopLevelNode(container);
    if (customSprite)
        customSprite->MoveToFront();
    if (closeButton)
        closeButton->MoveToFront();
    return true;
}

void Tip::Arrange()
{
    if (!container)
        return;

    unsigned int titleW = 0, titleH = 0;
    if (titleLabel)
        titleLabel->GetTextSize(&titleW, &titleH);

    int leftW = leftBorder ? leftBorder->width : 0;
    int rightW = rightBorder ? rightBorder->width : 0;
    int topH = topBorder ? static_cast<int>(topBorder->height) : 0;
    int bottomH = bottomBorder ? static_cast<int>(bottomBorder->height) : 0;
    int ulW = ulCorner ? ulCorner->width : 0;
    int ulH = ulCorner ? static_cast<int>(ulCorner->height) : 0;
    int urW = urCorner ? urCorner->width : 0;
    int urH = urCorner ? static_cast<int>(urCorner->height) : 0;
    int llW = llCorner ? llCorner->width : 0;
    int llH = llCorner ? static_cast<int>(llCorner->height) : bottomH;
    int lrW = lrCorner ? lrCorner->width : 0;

    int iconW = 0;
    int iconH = 0;
    if (customSprite)
    {
        int nativeW = customSprite->width;
        int nativeH = static_cast<int>(customSprite->height);
        iconW = imageWidth > 0 ? imageWidth : (nativeW > 0 ? nativeW : 64);
        iconH = imageHeight > 0 ? imageHeight : (nativeH > 0 ? nativeH : iconW);
        if (iconW <= 0)
            iconW = 64;
        if (iconH <= 0)
            iconH = iconW;
        if (nativeW > 0 && nativeH > 0 && iconW > 0 && iconH > 0)
        {
            float ratioX = static_cast<float>(nativeW) / static_cast<float>(iconW);
            float ratioY = static_cast<float>(nativeH) / static_cast<float>(iconH);
            float ratio = ratioX > ratioY ? ratioX : ratioY;
            int scale = 100;
            if (ratio > 0.0f)
                scale = static_cast<int>(100.0f / ratio);
            if (scale < 1)
                scale = 1;
            customSprite->SetScale(static_cast<unsigned int>(scale));
        }
    }

    int width = leftW + rightW + static_cast<int>(titleW) + static_cast<int>(titleOffsetX) * 2;
    if (customSprite)
        width += iconW;
    if (minWidth > 0 && width < minWidth)
        width = minWidth;
    if (maxWidth > 0 && width > maxWidth)
        width = maxWidth;

    if (customSprite)
        customSprite->SetPosition(width - iconW / 2 - urW - static_cast<int>(closeButtonOffsetX), iconH / 2);

    int bodyWidth;
    if (customSprite)
        bodyWidth = customSprite->x - iconW / 2 - leftW - static_cast<int>(bodyOffsetX);
    else
        bodyWidth = width - rightW - leftW - static_cast<int>(bodyOffsetX) * 2;
    if (bodyWidth < 0)
        bodyWidth = 0;

    unsigned int wrappedW = 0, bodyH = 0;
    if (bodyLabel)
        bodyLabel->GetTextWrappedHeight(static_cast<unsigned int>(bodyWidth), &bodyH, &wrappedW);
    if (static_cast<int>(wrappedW) > bodyWidth)
    {
        width = leftW + rightW + static_cast<int>(wrappedW) + static_cast<int>(bodyOffsetX) * 2;
        bodyWidth = static_cast<int>(wrappedW);
    }

    int contentH = static_cast<int>(titleH) + static_cast<int>(bodyH);
    if (customSprite && iconH > contentH)
        contentH = iconH;
    int height = bottomH + static_cast<int>(bodyOffsetY) * 2 + topH + contentH + static_cast<int>(titleOffsetY);
    if (maxHeight > 0 && height > maxHeight)
        height = maxHeight;

    int finalBodyH = height - bottomH - static_cast<int>(bodyOffsetY) * 2 - topH - static_cast<int>(titleOffsetY) -
                     static_cast<int>(titleH);
    if (finalBodyH < 0)
        finalBodyH = 0;

    container->SetSize(static_cast<unsigned int>(width), static_cast<unsigned int>(height));

    if (titleLabel)
    {
        titleLabel->SetPosition(leftW + static_cast<int>(titleOffsetX), topH + static_cast<int>(titleOffsetY));
        int titleWidth = width - leftW - rightW - static_cast<int>(titleOffsetX) * 2;
        if (titleWidth < 0)
            titleWidth = 0;
        titleLabel->SetSize(static_cast<unsigned int>(titleWidth), titleH ? titleH : 1);
    }
    if (bodyLabel)
    {
        bodyLabel->SetPosition(leftW + static_cast<int>(bodyOffsetX), topH + static_cast<int>(titleOffsetY) +
                                                                          static_cast<int>(bodyOffsetY) +
                                                                          static_cast<int>(titleH));
        bodyLabel->SetSize(static_cast<unsigned int>(bodyWidth), static_cast<unsigned int>(finalBodyH));
    }
    if (leftBorder)
    {
        leftBorder->SetPosition(0, ulH);
        int h = height - llH - ulH;
        if (h < 0)
            h = 0;
        leftBorder->SetSize(leftBorder->width, static_cast<unsigned int>(h));
    }
    if (rightBorder)
    {
        rightBorder->SetPosition(width - rightW, urH);
        int h = height - llH - ulH;
        if (h < 0)
            h = 0;
        rightBorder->SetSize(rightBorder->width, static_cast<unsigned int>(h));
    }
    if (topBorder)
    {
        topBorder->SetPosition(ulW, 0);
        int w = width - ulW - urW;
        if (w < 0)
            w = 0;
        topBorder->SetSize(static_cast<unsigned int>(w), topBorder->height);
    }
    if (bottomBorder)
    {
        bottomBorder->SetPosition(llW, height - bottomH);
        int w = width - ulW - urW;
        if (w < 0)
            w = 0;
        bottomBorder->SetSize(static_cast<unsigned int>(w), bottomBorder->height);
    }
    if (ulCorner)
        ulCorner->SetPosition(0, 0);
    if (llCorner)
        llCorner->SetPosition(0, height - llH);
    if (urCorner)
        urCorner->SetPosition(width - urW, 0);
    if (lrCorner)
        lrCorner->SetPosition(width - lrW, height - llH);
    if (back)
    {
        int backW = width - leftW - rightW;
        int backH = height - topH - bottomH;
        if (backW < 0)
            backW = 0;
        if (backH < 0)
            backH = 0;
        back->SetPosition(leftW, topH);
        back->SetSize(static_cast<unsigned int>(backW), static_cast<unsigned int>(backH));
    }
    if (closeButton)
    {
        int closeX;
        int closeY;
        if (IsRTL())
        {
            closeX = static_cast<int>(closeButtonOffsetX);
            closeY = urH - static_cast<int>(closeButton->height) + static_cast<int>(closeButtonOffsetY);
        }
        else
        {
            closeX = width - urW - static_cast<int>(closeButtonOffsetX);
            closeY = urH - static_cast<int>(closeButton->height) + static_cast<int>(closeButtonOffsetY);
        }
        closeButton->SetPosition(closeX, closeY);
    }
    if (infoSprite)
        infoSprite->SetVisible(false);

    if (customSprite)
        customSprite->MoveToFront();
    if (topBorder)
        topBorder->MoveToBack();
    if (bottomBorder)
        bottomBorder->MoveToBack();

    this->width = static_cast<unsigned int>(width);
    this->height = static_cast<unsigned int>(height);
    container->UpdateZero();
    if (g_pRenderManager)
        g_pRenderManager->MarkSceneDirty();
}

unsigned int Tip::GetHeight() const
{
    return height;
}

void Tip::Show()
{
    if (container)
        container->SetVisible(true);
    fadeAlpha = 255;
    if (container && g_pRenderManager)
    {
        SetTipAlphaRecursive(container, 255);
        g_pRenderManager->MarkSceneDirty();
    }
}

void Tip::SetRolloverDisabled()
{
    rolloverDisabled = true;
}

void Tip::OnTipFadedOut()
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (container)
        container->SetVisible(false);
    NodeBase* own = owner;
    if (own && own->tip == this)
        own->tip = 0;
    delete this;
}

void Tip::TickFade()
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    fadeAlpha -= 12;
    if (fadeAlpha <= 0)
    {
        if (container && g_pRenderManager)
            SetTipAlphaRecursive(container, 0);
        OnTipFadedOut();
        return;
    }
    if (container && g_pRenderManager)
        SetTipAlphaRecursive(container, fadeAlpha);
    if (g_pTimer)
        timerEvent = g_pTimer->CreateTimerEvent(this, 0.01f, 0);
    else
        OnTipFadedOut();
}

void Tip::Close(bool animate)
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (!animate || !g_pTimer)
    {
        OnTipFadedOut();
        return;
    }
    fadeAlpha = 255;
    timerEvent = g_pTimer->CreateTimerEvent(this, 0.01f, 0);
}

void Tip::HandleEvent(Event* event)
{
    if (!event)
        return;
    switch (event->type)
    {
    case Event::MouseDown:
        if (event->sender == container || event->sender == closeButton)
            Close(true);
        break;
    case Event::ButtonClick:
        if (event->sender == closeButton)
            Close(true);
        break;
    case Event::DoDefaultAction:
        if (event->sender == closeButton)
            Close(true);
        break;
    case Event::Timer:
        if (timerEvent && static_cast<Event_Timer*>(event)->eventId == timerEvent)
            TickFade();
        break;
    case Event::DpiChange:
        Arrange();
        break;
    case Event::MouseEnter:
    case Event::MouseLeave:
        break;
    default:
        break;
    }
}

bool NodeBase::ShowTip(const Tip::TipSource* source, bool pin)
{
    if (tip)
    {
        Tip* old = tip;
        tip = 0;
        delete old;
    }
    Tip* created = new Tip(this);
    if (!created)
        return false;
    tip = created;
    if (!created->Initialize(source, pin))
    {
        tip = 0;
        delete created;
        return false;
    }
    created->Show();
    return true;
}

void NodeBase::HideTip(bool animate)
{
    if (tip)
        tip->Close(animate);
}

void NodeBase::DestroyTip()
{
    if (tip)
    {
        Tip* old = tip;
        tip = 0;
        delete old;
    }
}

void NodeBase::SetTipRolloverDisabled()
{
    if (tip)
        tip->SetRolloverDisabled();
}

const wchar_t* NodeBase::GetAccessDefaultAction() const
{
    return accessDefaultAction;
}

unsigned int NodeBase::GetTabIndex() const
{
    return tabIndex;
}

const wchar_t* NodeBase::GetAccessDescription() const
{
    return accessDescription;
}

const wchar_t* NodeBase::GetAccessKeyShortcut() const
{
    return accessKeyShortcut;
}

const wchar_t* NodeBase::GetAccessName() const
{
    return accessName;
}

unsigned int NodeBase::GetAccessRole() const
{
    return accessRole;
}

const wchar_t* NodeBase::GetAccessValue() const
{
    return accessValue;
}

void NodeBase::GetLayoutLocation(int* x, int* y) const
{
    g_pUserInterface->UpdateLayout();
    *x = left;
    *y = top;
}

void NodeBase::GetLayoutSize(unsigned int* w, unsigned int* h) const
{
    g_pUserInterface->UpdateLayout();
    *w = right - left;
    *h = bottom - top;
}

const wchar_t* NodeBase::GetName() const
{
    return name;
}

void NodeBase::GetOverriddenBoundingBox(int& x, int& y, unsigned int& w, unsigned int& h) const
{
    x = boxX;
    y = boxY;
    w = boxWidth;
    h = boxHeight;
}

void NodeBase::SetOverriddenBoundingBox(int x, int y, unsigned int w, unsigned int h)
{
    boxX = x;
    boxY = y;
    boxWidth = w;
    boxHeight = h;
    boundsOverridden = true;
}

bool NodeBase::IsDescendentOf(NodeBase* ancestor) const
{
    for (NodeBase* node = parent; node; node = node->parent)
    {
        if (node == ancestor)
            return true;
    }
    return false;
}

void NodeBase::SetAccessible(bool value, unsigned int role)
{
    if (accessible != value)
    {
        accessible = value;
        accessRole = role;
        if (value)
            g_pUserInterface->Access_OnNodeAccessible(this);
        else
            g_pUserInterface->Access_ClipNode(this);
    }
}

void NodeBase::SetAccessDefaultAction(const wchar_t* text)
{
    LocalFree(accessDefaultAction);
    accessDefaultAction = LocalizeMessage(text);
}

void NodeBase::SetAccessDescription(const wchar_t* text)
{
    LocalFree(accessDescription);
    accessDescription = LocalizeMessage(text);
}

void NodeBase::SetAccessKeyShortcut(const wchar_t* text)
{
    LocalFree(accessKeyShortcut);
    accessKeyShortcut = LocalizeMessage(text);
}

void NodeBase::SetAccessName(const wchar_t* text)
{
    LocalFree(accessName);
    accessName = LocalizeMessage(text);
}

void NodeBase::SetAccessRole(unsigned int role)
{
    accessRole = role;
}

void NodeBase::SetAccessValue(const wchar_t* text)
{
    LocalFree(accessValue);
    accessValue = LocalizeMessage(text);
}

void NodeBase::SetName(const wchar_t* text)
{
    delete[] name;
    unsigned int length = static_cast<unsigned int>(wcslen(text)) + 1;
    name = new wchar_t[length];
    memcpy(name, text, sizeof(wchar_t) * length);
}

void NodeBase::SetPosition(int x, int y)
{
    if (x != this->x || y != this->y)
    {
        this->x = x;
        this->y = y;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetRotation(float angle)
{
    if (rotation != angle)
    {
        rotation = angle;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetSize(unsigned int w, unsigned int h)
{
    if (width != w || height != h)
    {
        width = w;
        height = h;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetScale(unsigned int value)
{
    if (scale != value)
    {
        scale = value;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetXScale(unsigned int value)
{
    if (xScale != value)
    {
        xScale = value;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetYScale(unsigned int value)
{
    if (yScale != value)
    {
        yScale = value;
        g_pRenderManager->MarkSceneDirty();
        g_pUserInterface->MarkLayoutDirty();
    }
}

void NodeBase::SetVisible(bool value)
{
    if (visible != value)
    {
        visible = value;
        g_pRenderManager->MarkSceneDirty();
    }
}

bool NodeBase::TreeVisible()
{
    NodeBase* node = this;
    do
    {
        if (!node->visible)
            return false;
        node = node->parent;
    } while (node);
    return true;
}

void NodeBase::SetMaterial(unsigned int material)
{
    materialClass = material;
}

void NodeBase::SetMaterial(const Material* material)
{
    materialClass = g_pRenderManager->MaterialClassFromPtr(material);
}

void NodeBase::AddListener(IEventListener* listener)
{
    listeners.Add(listener);
}

void NodeBase::HandleEvent(Event* event)
{
    event->sender = this;
    for (unsigned int i = 0; i < listeners.count; ++i)
        listeners.data[i]->HandleEvent(event);
}

void NodeBase::HandleEventRecursive(Event* event)
{
    HandleEvent(event);
    for (unsigned int i = 0; i < children.count; ++i)
        children.data[i]->HandleEventRecursive(event);
}

void NodeBase::MoveToBack()
{
    if (!parent)
        return;
    unsigned int index = parent->children.Find(this);
    if (index == static_cast<unsigned int>(-1))
    {
        Log(0x100u, L"Couldn't find ourselves in our paren't child list. Not good.");
        return;
    }
    parent->children.Remove(index);
    parent->children.Insert(0, this);
}

void NodeBase::MoveToFront()
{
    if (!parent)
        return;
    unsigned int index = parent->children.Find(this);
    if (index == static_cast<unsigned int>(-1))
    {
        Log(0x100u, L"Couldn't find ourselves in our paren't child list. Not good.");
        return;
    }
    parent->children.Remove(index);
    parent->children.Add(this);
}

void NodeBase::RemoveAllListeners()
{
    listeners.RemoveAll();
}

void NodeBase::RemoveListener(IEventListener* listener)
{
    unsigned int index = listeners.Find(listener);
    if (index == static_cast<unsigned int>(-1))
    {
        Log(0x100u, L"RemoveListener(), event did not exist");
        return;
    }
    listeners.Remove(index);
}

__declspec(noinline) void NodeBase::RenderChildren(unsigned int layer)
{
    for (unsigned int i = 0; i < children.count; ++i)
    {
        NodeBase* child = children.data[i];
        if (!child->topLevel)
            child->Render(layer);
    }
}

__declspec(noinline) void NodeBase::UpdateChildren(float deltaTime)
{
    for (unsigned int i = 0; i < children.count; ++i)
        children.data[i]->Update(deltaTime);
}

void NodeBase::DeleteAllChildren()
{
    for (unsigned int i = 0; i < children.count; ++i)
    {
        NodeBase* child = children.data[i];
        if (!child)
            continue;
        child->listeners.count = 0;
        if (g_pUserInterface)
            g_pUserInterface->AddToDeleteList(child);
    }
    children.count = 0;
}

void NodeBase::DeleteChild(NodeBase* child)
{
    unsigned int count = children.count;
    unsigned int index = 0;
    if (count)
    {
        NodeBase** current = children.data;
        while (*current != child)
        {
            ++index;
            ++current;
            if (index >= count)
                return;
        }
        g_pUserInterface->AddToDeleteList(children.data[index]);
        children.data[index]->listeners.count = 0;
        children.Remove(index);
    }
}

void NodeBase::DeleteSelf()
{
    parent->DeleteChild(this);
}
void NodeBase::Render(unsigned int layer)
{
    if (visible)
        RenderChildren(layer);
}

__declspec(noinline) void NodeBase::SetAnimationTime(unsigned int animation, float time)
{
    RuntimeAnimationState* state = FindRuntimeAnimation(this, animation);
    if (!state)
        return;
    float oldTime = state->time;
    bool oldPlaying = state->playing;
    bool oldReverse = state->reverse;
    bool oldSuppress = state->suppressEvents;
    state->suppressEvents = true;
    state->playing = true;
    if (oldTime <= time)
    {
        state->reverse = false;
        while (time > state->time && !state->completed)
            UpdateAnimationState(state);
    }
    else
    {
        state->reverse = true;
        while (state->time > time && !state->completed)
            UpdateAnimationState(state);
    }
    if (StateStillAlive(state))
    {
        state->playing = oldPlaying;
        state->suppressEvents = oldSuppress;
        state->reverse = oldReverse;
    }
}

__declspec(noinline) void NodeBase::SetAnimationTimeToEnd(unsigned int animation)
{
    SetAnimationTime(animation, 99999.0f);
}

__declspec(noinline) void NodeBase::SetAnimationReverse(unsigned int animation, bool reverse)
{
    RuntimeAnimationState* state = FindRuntimeAnimation(this, animation);
    if (state)
        state->reverse = reverse;
}

__declspec(noinline) void NodeBase::ResumeAnimation(unsigned int animation)
{
    RuntimeAnimationState* state = FindRuntimeAnimation(this, animation);
    if (!state)
        return;
    if (state->completed)
        ResetAnimationState(state);
    state->playing = true;
}

__declspec(noinline) void NodeBase::StopAnimation(unsigned int animation)
{
    RuntimeAnimationState* state = FindRuntimeAnimation(this, animation);
    if (state)
        state->playing = false;
}

__declspec(noinline) void NodeBase::CompleteAnimation(unsigned int animation, bool suppressEvents)
{
    RuntimeAnimationState* state = FindRuntimeAnimation(this, animation);
    if (!state)
        return;
    state->playing = true;
    state->suppressEvents = suppressEvents;
    while (StateStillAlive(state) && !state->completed)
        UpdateAnimationState(state);
    if (StateStillAlive(state))
        state->suppressEvents = false;
}

__declspec(noinline) void NodeBase::RemoveAllAnimations()
{
    RemoveNodeAnimations(this);
}

__declspec(noinline) unsigned int NodeBase::AddAnimation(unsigned int animation, bool reverse)
{
    if (!animation)
        return 0;
    RuntimeAnimationResource* resource = FindRuntimeResource(animation);
    if (!resource)
    {
        Log(0x100u, L"Couldn't find animation id %d", animation);
        return 0;
    }
    RuntimeAnimationState* state = static_cast<RuntimeAnimationState*>(operator new(sizeof(RuntimeAnimationState)));
    if (!state)
        return 0;
    memset(state, 0, sizeof(RuntimeAnimationState));
    state->owner = this;
    state->handle = g_nextRuntimeAnimationHandle++;
    state->animation = resource;
    state->reverse = reverse;
    state->playing = true;
    ResetAnimationState(state);
    RuntimeAnimationState** link = &g_runtimeAnimations;
    while (*link)
        link = &(*link)->next;
    *link = state;
    return state->handle;
}

__declspec(noinline) bool NodeBase::IsAnimationPlaying(unsigned int animation) const
{
    RuntimeAnimationState* state = FindRuntimeAnimation(const_cast<NodeBase*>(this), animation);
    return state && state->playing;
}

__declspec(noinline) const AnimationState* NodeBase::GetAnimationState(unsigned int animation) const
{
    return reinterpret_cast<const AnimationState*>(FindRuntimeAnimation(const_cast<NodeBase*>(this), animation));
}

NodeBase* NodeBase::CreateNodeByType(const wchar_t* type)
{
    if (!type)
        return 0;
    if (wcscmp(type, L"Base") == 0)
        return new NodeBase;
    if (wcscmp(type, L"Sprite") == 0)
        return new NodeSprite;
    if (wcscmp(type, L"Button") == 0)
        return new NodeButton;
    if (wcscmp(type, L"Label") == 0)
        return new NodeLabel;
    if (wcscmp(type, L"Emitter") == 0)
        return new NodeEmitter;
    if (wcscmp(type, L"Number") == 0)
        return new NodeNumber;
    if (wcscmp(type, L"Shot") == 0)
        return new NodeShot;
    return 0;
}

void NodeBase::FinishNodeCreation(NodeBase* node, NodeBase* parent)
{
    if (parent)
        parent->children.Add(node);
    node->parent = parent;
    node->materialClass = 3;
    node->Update(0.0f);
    Event* event = Event::CreateGameEvent(Event::InitComplete);
    if (event)
    {
        node->HandleEvent(event);
        event->Delete();
    }
}

__declspec(noinline)
NodeBase* __stdcall NodeBase::CreateFromType(const wchar_t* type, NodeBase* parent, bool directCreate)
{
    NodeBase* node = 0;
    if (!type)
    {
        Log(0x100u, L"Zero passed in for type in CreateFromType");
    }
    else
    {
        if (!parent && g_pRenderManager)
            parent = g_pRenderManager->root;
        node = CreateNodeByType(type);
        if (!node)
        {
            Log(0x100u, L"Could not create node from type - type %s not found", type);
        }
        else if (!node->Load(0))
        {
            Log(0x100u, L"Load(0) failed for CreateFromType: %s", type);
            delete node;
            node = 0;
        }
        else
        {
            FinishNodeCreation(node, parent);
        }
    }
    if (directCreate && !node)
    {
        DialogHelper::ShowMessageBox(0x1788u, 0x178Au, 1u, MAKEINTRESOURCEW(0xFFFE), 0, 0, true);
        ExitProcess(0);
    }
    return node;
}

__declspec(noinline) NodeBase* __stdcall NodeBase::Create(const wchar_t* path, NodeBase* parent)
{
    const XmlNode* xml = g_pXmlManager->GetXml(path);
    return NodeBase::CreateFromXmlNode(xml, parent);
}

__declspec(noinline) NodeBase* __stdcall NodeBase::CreateFromXmlNode(const XmlNode* xml, NodeBase* parent)
{
    if (!xml)
        return 0;
    wchar_t* type = xml->XPathAttributeSearchSingle(L"/@Type");
    if (!type)
        return 0;
    if (!parent && g_pRenderManager)
        parent = g_pRenderManager->root;
    NodeBase* node = CreateNodeByType(type);
    if (!node)
    {
        Log(0x100u, L"Unknown node type: %s", type);
    }
    else if (!node->Load(xml))
    {
        Log(0x100u, L"Node Load() failed for type: %s", type);
        delete node;
        node = 0;
    }
    else
    {
        FinishNodeCreation(node, parent);
    }
    delete[] type;
    return node;
}

void NodeBase::ImportNode(NodeBase* node)
{
    if (!node)
        return;
    NodeBase* oldParent = node->parent;
    if (!oldParent)
        return;
    if (!oldParent->children.count)
        return;
    for (unsigned int i = 0; i < oldParent->children.count; ++i)
    {
        if (oldParent->children.data[i] != node)
            continue;
        oldParent->children.Remove(i);
        children.Add(node);
        node->parent = this;
        if (g_pUserInterface)
            g_pUserInterface->Access_OnNodeImport(this, node, oldParent);
        return;
    }
}

int NodeBase::GetMyChildIndex()
{
    if (!parent)
        return 0;
    for (unsigned int i = 0; i < parent->children.count; ++i)
    {
        if (parent->children.data[i] == this)
            return static_cast<int>(i);
    }
    return 0;
}

void NodeBase::SortSiblings(int(__cdecl* compare)(const void*, const void*))
{
    if (parent && parent->children.count > 1 && compare)
        qsort(parent->children.data, parent->children.count, sizeof(NodeBase*), compare);
}

void NodeSprite::ForceLoadResources(bool load)
{
    if (!load || !g_pXmlManager || !g_pRenderManager || !g_pRenderManager->device)
        return;
    for (unsigned int i = 0; i < animationCount; ++i)
    {
        NodeSprite::Animation::Texture* texture = animations[i].texture;
        if (texture && !texture->sheet)
            texture->sheet = g_pXmlManager->LoadSheet(*g_pRenderManager->device, texture->path);
    }
}

void NodeSprite::SetCurrentFrame(unsigned int frame)
{
    if (frame != currentFrame)
    {
        currentFrame = frame;
        g_pRenderManager->MarkSceneDirty();
    }
}

void NodeSprite::SetClipping(bool enabled)
{
    if (clipping != enabled)
    {
        clipping = enabled;
        g_pRenderManager->MarkSceneDirty();
    }
}

NodeBase::NodeBase()
    : x(0), y(0), width(0), height(0), scale(100), xScale(100), yScale(100), rotation(0), topLevel(false),
      visible(true), boundsOverridden(false), useOriginalBoundsForHitTest(false), boxX(0), boxY(0), boxWidth(0),
      boxHeight(0), renderLayer(0), hitTestEnabled(true), renderHandle(0), interactive(true),
      handlesDirectionalFocus(false), tabStop(false), name(0), parent(0), accessible(false), accessDefaultAction(0),
      accessDescription(0), accessKeyShortcut(0), accessName(0), accessValue(0), accessRole(0), selected(false),
      selectable(false), tabIndex(0), tip(0), left(0), top(0), right(0), bottom(0), layoutRotation(0), materialClass(3),
      animationContext(0)
{
    types.Add(BaseNode);
}

bool NodeBase::Load(const XmlNode* xml)
{
    (void)xml;
    return true;
}

NodeBase::~NodeBase()
{
    if (g_pUserInterface)
        g_pUserInterface->UnRegisterNodeForFocus(this);
    DestroyTip();
    RemoveAllAnimations();
    delete[] name;
    name = 0;
}

bool NodeBase::InheritsFrom(NodeType type)
{
    for (unsigned int i = 0; i < types.count; ++i)
        if (types.data[i] == type)
            return true;
    return false;
}

NodeSprite::NodeSprite()
    : currentFrame(0), registrationX(0), registrationY(0), alpha(255), color(0xFFFFFFFFu), clipping(false),
      upperLeft(false), looping(true), animating(true), animations(0), animationCount(0), animationIndex(0),
      uvLeft(0.0f), uvTop(0.0f), uvRight(1.0f), uvBottom(1.0f), animationTime(0.0f), sourceWidth(0), sourceHeight(0),
      secondsPerFrame(1.0f / 30), loadedFromXml(false)
{
    types.Add(SpriteNode);
}

void NodeSprite::Update(float deltaTime)
{
    NodeBase::Update(deltaTime);
    if (!animating || secondsPerFrame <= 0.0f)
        return;
    animationTime += deltaTime;
    while (animationTime >= secondsPerFrame)
    {
        animationTime -= secondsPerFrame;
        unsigned int oldFrame = currentFrame;
        ++currentFrame;
        if (animations && animationIndex >= 0 && static_cast<unsigned int>(animationIndex) < animationCount)
        {
            unsigned int frames = animations[animationIndex].frameCount;
            if (currentFrame >= frames)
            {
                animating = looping;
                if (looping)
                    currentFrame = 0;
                else
                    currentFrame = frames ? frames - 1 : 0;
            }
        }
        else
        {
            animating = false;
        }
        if (currentFrame != oldFrame && g_pRenderManager)
            g_pRenderManager->MarkSceneDirty();
        if (!animating)
            break;
    }
}

NodeSprite::~NodeSprite()
{
    for (unsigned int i = 0; i < animationCount; ++i)
    {
        Animation::Texture* texture = animations[i].texture;
        if (texture && --texture->references == 0)
        {
            delete[] texture->path;
            delete texture;
        }
    }
    delete[] animations;
}

NodeShot::NodeShot()
{
    types.Add(ShotNode);
}

NodeShot::~NodeShot() {}

void NodeSprite::SetULRegistration(bool enabled)
{
    if (upperLeft != enabled)
    {
        upperLeft = enabled;
        g_pRenderManager->MarkSceneDirty();
    }
}

NodeSprite* NodeSprite::Copy()
{
    NodeSprite* sprite = static_cast<NodeSprite*>(CreateFromType(L"Sprite", parent, true));
    if (!sprite)
        return 0;

    sprite->x = x;
    sprite->y = y;
    sprite->visible = visible;
    sprite->width = width;
    sprite->height = height;
    sprite->rotation = rotation;
    sprite->materialClass = materialClass;
    sprite->left = left;
    sprite->top = top;
    sprite->right = right;
    sprite->bottom = bottom;
    sprite->currentFrame = currentFrame;
    sprite->looping = looping;
    sprite->secondsPerFrame = secondsPerFrame;
    sprite->animationIndex = animationIndex;
    sprite->animating = animating;
    sprite->alpha = alpha;
    sprite->registrationX = registrationX;
    sprite->registrationY = registrationY;
    sprite->sourceWidth = sourceWidth;
    sprite->sourceHeight = sourceHeight;
    sprite->loadedFromXml = loadedFromXml;
    sprite->animationCount = animationCount;
    if (animationCount)
    {
        sprite->animations = new Animation[animationCount];
        memcpy(sprite->animations, animations, sizeof(Animation) * animationCount);
        for (unsigned int i = 0; i < animationCount; ++i)
            if (animations[i].texture)
                ++animations[i].texture->references;
    }
    return sprite;
}

bool NodeSprite::Load(const XmlNode* xml)
{
    if (!xml)
        return true;
    loadedFromXml = true;
    sourceWidth = xml->GetXmlUInt(L"/SourceWidth", -1);
    sourceHeight = xml->GetXmlUInt(L"/SourceHeight", -1);
    registrationX = xml->GetXmlInt(L"/RegistrationX", 0);
    registrationY = xml->GetXmlInt(L"/RegistrationY", 0);
    SetSize(sourceWidth, sourceHeight);

    const XmlNode** sources = xml->XPathElementSearch(L"/Animation", &animationCount);
    if (!sources)
        return false;
    animations = new Animation[animationCount]();
    for (unsigned int i = 0; i < animationCount; ++i)
    {
        const XmlNode* source = sources[i];
        wchar_t* path = source->GetXmlStringAlloc(L"/Texture");
        if (!path)
        {
            delete[] sources;
            return false;
        }
        Animation& clip = animations[i];
        clip.texture = new Animation::Texture;
        clip.texture->sheet = 0;
        clip.texture->path = path;
        clip.texture->references = 1;
        clip.texture->pins = 0;
        clip.texture->depthSensitive = source->GetXmlInt(L"/DepthSensitive", -1) > 0;
        clip.offsetX = source->GetXmlUInt(L"/RegistrationOffsetX", 0);
        clip.offsetY = source->GetXmlUInt(L"/RegistrationOffsetY", 0);
        clip.sheetX = source->GetXmlUInt(L"/SheetOffsetX", -1);
        clip.sheetY = source->GetXmlUInt(L"/SheetOffsetY", -1);
        clip.frameCount = source->GetXmlUInt(L"/FrameCount", -1);
        clip.framesPerRow = source->GetXmlUInt(L"/FramesPerRow", -1);
        clip.filtered = source->GetXmlInt(L"/PreppedForFilter", -1) > 0;
    }
    delete[] sources;
    return animationCount != 0;
}

NodeButton::NodeButton()
    : buttonFPS(30), state(0), downAnimationHandle(0), downAnimationResource(0), enterAnimationHandle(0),
      enterAnimationResource(0), downFeedbackEnabled(true), downAnimated(true), hoverFeedbackEnabled(true),
      hoverAnimated(true), hoverReverseAnimated(true), hiddenUntilFocus(false), mouseOver(false)
{
    animating = false;
    types.Add(ButtonNode);
}

NodeButton::~NodeButton()
{
    if (g_pUserInterface)
        g_pUserInterface->UnRegisterNodeForFocus(this);
}

static void DispatchButtonClick(NodeButton* button)
{
    Event* event = Event::CreateGameEvent(Event::ButtonClick);
    if (!event)
        return;
    Event_ButtonClick* click = static_cast<Event_ButtonClick*>(event);
    click->button = button;
    click->keyboard = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    button->NodeBase::HandleEvent(event);
    event->Delete();
}

void NodeButton::HandleEvent(Event* event)
{
    if (!event)
        return;
    if (event->type == Event::FocusCheck)
    {
        if (TreeVisible() && interactive)
            static_cast<Event_FocusCheck*>(event)->accepted = true;
    }
    NodeBase::HandleEvent(event);

    NodeBase* uiCapture = g_pUserInterface ? g_pUserInterface->captureNode : 0;
    switch (event->type)
    {
    case Event::MouseEnter:
        mouseOver = true;
        if (uiCapture == this && downFeedbackEnabled)
        {
            SetAnimation(2, true, true);
            ResumeAnimation(downAnimationHandle);
        }
        break;
    case Event::MouseLeave:
        mouseOver = false;
        if (uiCapture == this && hoverFeedbackEnabled)
        {
            if (animationIndex == 1)
            {
                SetAnimationReverse(enterAnimationHandle, false);
            }
            else
            {
                SetAnimation(1, true, true);
                ResumeAnimation(enterAnimationHandle);
            }
        }
        break;
    case Event::MouseDown:
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
        if (mouse->button == 0 && hoverReverseAnimated && hoverAnimated && downAnimated)
        {
            if (g_pUserInterface)
                g_pUserInterface->SetCaptureNode(this);
        }
        break;
    }
    case Event::AnimationComplete:
        if (state == 0x12)
        {
            SetAnimation(0, true, true);
            if (hiddenUntilFocus)
                SetAlpha(0);
            state = 0;
        }
        else if (state == 0x14)
        {
            if (!hoverFeedbackEnabled)
                break;
            if (hiddenUntilFocus)
                SetAlpha(0xff);
            SetAnimation(1, true, true);
            unsigned int frames = animations[1].frameCount;
            SetCurrentFrame(frames ? frames - 1 : 0);
            Update(0.0f);
            state = 0;
        }
        break;
    case Event::FocusGot:
        if (!hoverFeedbackEnabled)
            break;
        SetAnimation(1, true, true);
        if (hiddenUntilFocus)
            SetAlpha(0xff);
        SetAnimationReverse(enterAnimationHandle, false);
        if (hoverAnimated)
        {
            ResumeAnimation(enterAnimationHandle);
        }
        else
        {
            StopAnimation(enterAnimationHandle);
            unsigned int frames = animations[1].frameCount;
            SetCurrentFrame(frames ? frames - 1 : 0);
        }
        Update(0.0f);
        state = 0;
        break;
    case Event::FocusLost:
        if (g_pUserInterface && g_pUserInterface->captureNode == this)
            g_pUserInterface->ReleaseCaptureNode();
        if (animationIndex == 1)
        {
            if (hoverFeedbackEnabled)
            {
                SetAnimationReverse(enterAnimationHandle, true);
                if (hoverReverseAnimated)
                {
                    ResumeAnimation(enterAnimationHandle);
                }
                else
                {
                    StopAnimation(enterAnimationHandle);
                    SetCurrentFrame(0);
                }
            }
            state = 0x12;
            break;
        }
        if (hoverFeedbackEnabled)
        {
            if (hiddenUntilFocus)
                SetAlpha(0xff);
            SetAnimation(1, true, true);
            if (hoverReverseAnimated)
            {
                unsigned int frames = animations[1].frameCount;
                unsigned int frame = frames >= 2 ? frames - 2 : 0;
                SetCurrentFrame(frame);
            }
            SetAnimationReverse(enterAnimationHandle, true);
        }
        state = 0x12;
        if (hoverReverseAnimated)
        {
            float time = buttonFPS ? static_cast<float>(currentFrame) / static_cast<float>(buttonFPS) : 0.0f;
            SetAnimationTime(enterAnimationHandle, time);
            ResumeAnimation(enterAnimationHandle);
        }
        else
        {
            StopAnimation(enterAnimationHandle);
            SetCurrentFrame(0);
        }
        Update(0.0f);
        break;
    case Event::FocusSelect:
        if (hoverFeedbackEnabled)
            CompleteAnimation(enterAnimationHandle, false);
        if (downFeedbackEnabled)
        {
            SetAnimationReverse(downAnimationHandle, false);
            if (hiddenUntilFocus)
                SetAlpha(0xff);
            SetAnimation(2, true, true);
            ResumeAnimation(downAnimationHandle);
        }
        state = 0;
        break;
    case Event::FocusUnSelect:
    {
        bool stillFocused = static_cast<Event_FocusUnSelect*>(event)->stillFocused;
        if (g_pUserInterface)
            g_pUserInterface->ReleaseCaptureNode();
        if (!stillFocused)
            break;
        if (downFeedbackEnabled)
        {
            if (hiddenUntilFocus)
                SetAlpha(0xff);
            SetAnimation(2, true, true);
            if (downAnimated)
            {
                unsigned int frames = animations[2].frameCount;
                SetCurrentFrame(frames ? frames - 1 : 0);
                SetAnimationReverse(downAnimationHandle, true);
            }
            else
            {
                SetCurrentFrame(0);
            }
        }
        state = 0x14;
        if (downFeedbackEnabled)
        {
            if (downAnimated)
            {
                float time = buttonFPS ? static_cast<float>(currentFrame) / static_cast<float>(buttonFPS) : 0.0f;
                SetAnimationTime(downAnimationHandle, time);
                ResumeAnimation(downAnimationHandle);
            }
            else
            {
                StopAnimation(downAnimationHandle);
                SetCurrentFrame(0);
            }
            Update(0.0f);
        }
        DispatchButtonClick(this);
        break;
    }
    case Event::InitComplete:
        SetAccessible(true, 0x2b);
        break;
    case Event::DoDefaultAction:
        DispatchButtonClick(this);
        break;
    default:
        break;
    }
}

bool NodeButton::Load(const XmlNode* xml)
{
    if (!xml || !NodeSprite::Load(xml))
        return false;
    buttonFPS = xml->GetXmlUInt(L"/ButtonFPS", 30);
    if (animationCount != 3)
    {
        Log(0x100u, L"Button xml doesn't contain 3 sources (%d found)", animationCount);
        return false;
    }
    enterAnimationResource = CreateFrameAnimationResource(animations[1], buttonFPS);
    if (!enterAnimationResource)
    {
        Log(0x100u, L"Couldn't create enter animation resource");
        return false;
    }
    downAnimationResource = CreateFrameAnimationResource(animations[2], buttonFPS);
    if (!downAnimationResource)
    {
        Log(0x100u, L"Couldn't create down animation resource");
        return false;
    }
    downAnimationHandle = AddAnimation(downAnimationResource, false);
    enterAnimationHandle = AddAnimation(enterAnimationResource, false);
    StopAnimation(downAnimationHandle);
    StopAnimation(enterAnimationHandle);
    if (g_pUserInterface)
        g_pUserInterface->RegisterNodeForFocus(this);
    if (hiddenUntilFocus)
        SetAlpha(0);
    return true;
}

bool NodeSprite::Pin()
{
    ForceLoadResources(true);
    for (unsigned int i = 0; i < animationCount; ++i)
    {
        if (!animations[i].texture)
            return false;
        ++animations[i].texture->pins;
    }
    return true;
}

void NodeSprite::Unpin()
{
    for (unsigned int i = 0; i < animationCount; ++i)
    {
        Animation::Texture* texture = animations[i].texture;
        if (texture && texture->pins)
            --texture->pins;
    }
}

__declspec(noinline) void NodeSprite::SetRegistrationPoint(int x, int y)
{
    if (x != registrationX || y != registrationY)
    {
        registrationX = x;
        registrationY = y;
        g_pRenderManager->MarkSceneDirty();
    }
}

void NodeBase::Update(float deltaTime)
{
    UpdateNodeAnimations(this, deltaTime);
    UpdateChildren(deltaTime);
}

void NodeBase::UpdateCurrentPositions()
{
    struct Local
    {
        static void __stdcall RotateVector(int& x, int& y, float angle)
        {
            const float cosine = cosf(angle);
            const float sine = sinf(angle);
            const float dx = static_cast<float>(x);
            const float dy = static_cast<float>(y);
            x = static_cast<int>(dx * cosine - dy * sine);
            y = static_cast<int>(dx * sine + dy * cosine);
        }
    };

    left = x;
    top = y;
    layoutRotation = rotation;
    right = left + width * scale * xScale / 10000;
    bottom = top + height * scale * yScale / 10000;
    if (parent)
    {
        int dx = left;
        int dy = top;
        const int scaledWidth = right - left;
        const int scaledHeight = bottom - top;
        layoutRotation += parent->layoutRotation;
        Local::RotateVector(dx, dy, parent->layoutRotation);
        left = parent->left + dx;
        top = parent->top + dy;
        right = left + scaledWidth;
        bottom = top + scaledHeight;
    }
}

void NodeSprite::UpdateZero()
{
    NodeBase::UpdateZero();
    int dx = registrationX * static_cast<int>(xScale) * static_cast<int>(scale) / 10000;
    int dy = registrationY * static_cast<int>(yScale) * static_cast<int>(scale) / 10000;
    if (animationCount && animations)
    {
        const Animation& clip = animations[animationIndex];
        dx += clip.offsetX;
        dy += clip.offsetY;
    }
    left -= dx;
    top -= dy;
    right -= dx;
    bottom -= dy;
}

void NodeBase::UpdateZero()
{
    UpdateCurrentPositions();
    for (unsigned int i = 0; i < children.count; ++i)
        children.data[i]->UpdateZero();
}

unsigned int NodeBase::GetAccessState()
{
    enum
    {
        StateUnavailable = 0x1,
        StateSelected = 0x2,
        StateFocused = 0x4,
        StateInvisible = 0x8000,
        StateFocusable = 0x100000,
        StateSelectable = 0x200000
    };
    unsigned int state = 0;
    if (g_pUserInterface && g_pUserInterface->GetCurrentFocus() == this)
        state |= StateFocused;
    Event_FocusCheck* event = static_cast<Event_FocusCheck*>(Event::CreateGameEvent(Event::FocusCheck));
    if (!event)
        return state;
    event->accepted = false;
    event->blocked = false;
    event->covered = false;
    HandleEvent(event);
    if (event->accepted)
        state |= StateFocusable;
    if (!visible || event->covered)
        state |= StateInvisible;
    if ((InheritsFrom(ButtonNode) && !interactive) || event->blocked)
        state |= StateUnavailable;
    event->Delete();
    if (selected)
        state |= StateSelected;
    if (selectable)
        state |= StateSelectable;
    return state;
}

NodeBase* NodeBase::HitTestChildren(int px, int py)
{
    if (!children.count)
        return 0;
    for (unsigned int i = children.count - 1; i <= children.count; --i)
    {
        NodeBase* hit = children.data[i]->HitTest(px, py, false);
        if (hit)
            return hit;
    }
    return 0;
}

NodeBase* NodeBase::HitTest(int px, int py, bool includeHidden)
{
    if ((!TreeVisible() && !includeHidden) || !hitTestEnabled)
        return 0;
    NodeBase* hit = HitTestChildren(px, py);
    if (hit || !interactive)
        return hit;

    if (boundsOverridden && !useOriginalBoundsForHitTest)
    {
        const int savedX = x, savedY = y;
        const unsigned int savedWidth = width, savedHeight = height;
        x = boxX;
        y = boxY;
        width = boxWidth;
        height = boxHeight;
        UpdateZero();
        const bool inside = px >= left && px < right && py >= top && py < bottom;
        x = savedX;
        y = savedY;
        width = savedWidth;
        height = savedHeight;
        UpdateZero();
        return inside ? this : 0;
    }
    return px >= left && px < right && py >= top && py < bottom ? this : 0;
}

__declspec(noinline) void NodeSprite::SetColor(unsigned int value)
{
    if (color != value)
    {
        color = value;
        g_pRenderManager->MarkSceneDirty();
    }
}

namespace
{
HFONT CreateLabelFont(unsigned int fontId)
{
    int size = 14;
    wchar_t face[64] = L"Arial";
    bool bold = false, italic = false, underline = false;
    if (!GetTextFontDescription(fontId, &size, face, 64, &bold, &italic, &underline))
    {
        size = 14;
        wcscpy_s(face, 64, L"Arial");
    }
    if (size < 1)
        size = 1;
    return CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, italic ? TRUE : FALSE, underline ? TRUE : FALSE,
                       FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, face);
}

UINT LabelJustifyFlags(int justify)
{
    UINT flags = 0;
    if (justify & 0x01)
        flags |= DT_SINGLELINE | DT_BOTTOM;
    if (justify & 0x04)
        flags |= DT_RIGHT;
    if (justify & 0x08)
        flags |= DT_SINGLELINE;
    if (justify & 0x10)
        flags |= DT_SINGLELINE;
    if (justify & 0x20)
        flags |= DT_VCENTER | DT_SINGLELINE;
    if (justify & 0x40)
        flags |= DT_CENTER;
    if (justify & 0x80)
        flags |= DT_WORDBREAK;
    return flags;
}

struct WrappedLine
{
    const wchar_t* text;
    unsigned int length;
};

unsigned int WrapLabelText(HDC dc, const wchar_t* text, int maxWidth, WrappedLine* lines, unsigned int maxLines)
{
    if (!dc || !text || !lines || !maxLines)
        return 0;
    unsigned int count = 0;
    const wchar_t* p = text;
    while (*p && count < maxLines)
    {
        const wchar_t* segmentEnd = p;
        while (*segmentEnd && *segmentEnd != L'\n' && *segmentEnd != L'\r')
            ++segmentEnd;
        const wchar_t* lineStart = p;
        const wchar_t* lineEnd = p;
        const wchar_t* wordStart = p;
        while (wordStart < segmentEnd)
        {
            while (wordStart < segmentEnd && (*wordStart == L' ' || *wordStart == L'\t'))
                ++wordStart;
            if (wordStart >= segmentEnd)
                break;
            const wchar_t* wordEnd = wordStart;
            while (wordEnd < segmentEnd && *wordEnd != L' ' && *wordEnd != L'\t')
                ++wordEnd;
            if (lineStart == lineEnd)
            {
                lineStart = wordStart;
                lineEnd = wordEnd;
            }
            else
            {
                const wchar_t* candidateEnd = wordEnd;
                SIZE extent = {};
                GetTextExtentPoint32W(dc, lineStart, static_cast<int>(candidateEnd - lineStart), &extent);
                if (extent.cx > maxWidth)
                {
                    lines[count].text = lineStart;
                    lines[count].length = static_cast<unsigned int>(lineEnd - lineStart);
                    ++count;
                    if (count >= maxLines)
                        break;
                    lineStart = wordStart;
                    lineEnd = wordEnd;
                }
                else
                {
                    lineEnd = wordEnd;
                }
            }
            wordStart = wordEnd;
        }
        if (count < maxLines && lineEnd > lineStart)
        {
            lines[count].text = lineStart;
            lines[count].length = static_cast<unsigned int>(lineEnd - lineStart);
            ++count;
        }
        p = segmentEnd;
        while (*p == L'\r' || *p == L'\n')
            ++p;
    }
    return count;
}

void MeasureLabelText(const NodeLabel* label, unsigned int* width, unsigned int* height)
{
    if (width)
        *width = 0;
    if (height)
        *height = 0;
    if (!label || !label->text || !label->text[0])
        return;
    HDC dc = CreateCompatibleDC(0);
    if (!dc)
        return;
    HFONT font = CreateLabelFont(static_cast<unsigned int>(label->font));
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : 0;
    SIZE size = {0, 0};
    if (GetTextExtentPoint32W(dc, label->text, static_cast<int>(wcslen(label->text)), &size))
    {
        int measuredWidth = size.cx;
        int measuredHeight = size.cy;
        if (g_bDoubleDPI)
        {
            measuredWidth >>= 1;
            measuredHeight >>= 1;
        }
        if (width)
            *width = static_cast<unsigned int>(measuredWidth);
        if (height)
            *height = static_cast<unsigned int>(measuredHeight);
    }
    if (oldFont)
        SelectObject(dc, oldFont);
    if (font)
        DeleteObject(font);
    DeleteDC(dc);
}

IDirect3DTexture9* BuildLabelTexture(NodeLabel* label, unsigned int width, unsigned int height)
{
    if (!label || !label->text || !label->text[0] || !width || !height || !g_pRenderManager ||
        !g_pRenderManager->device)
        return 0;
    if (width > 2048)
        width = 2048;
    if (height > 2048)
        height = 2048;
    HDC dc = CreateCompatibleDC(0);
    if (!dc)
        return 0;
    const unsigned int scale = g_bDoubleDPI ? 2 : 1;
    const unsigned int texWidth = width * scale;
    const unsigned int texHeight = height * scale;
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = static_cast<LONG>(texWidth);
    info.bmiHeader.biHeight = -static_cast<LONG>(texHeight);
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = 0;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, 0, 0);
    if (!bitmap || !pixels)
    {
        if (bitmap)
            DeleteObject(bitmap);
        DeleteDC(dc);
        return 0;
    }
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    memset(pixels, 0, texWidth * texHeight * 4);
    HFONT font = CreateLabelFont(static_cast<unsigned int>(label->font));
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : 0;
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    TEXTMETRICW metrics = {};
    GetTextMetricsW(dc, &metrics);
    const int lineHeight = metrics.tmHeight + metrics.tmExternalLeading;
    if (label->wrappedLineCount > 0)
    {
        WrappedLine lines[32];
        const unsigned int count = WrapLabelText(dc, label->text, static_cast<int>(texWidth), lines, 32);
        for (unsigned int i = 0; i < count && i < label->wrappedLineCount; ++i)
        {
            if (!lines[i].length || lines[i].length >= 1024)
                continue;
            wchar_t lineBuffer[1024];
            wcsncpy_s(lineBuffer, 1024, lines[i].text, _TRUNCATE);
            lineBuffer[lines[i].length < 1023 ? lines[i].length : 1023] = 0;
            RECT lineRect = {0, static_cast<LONG>(i * lineHeight), static_cast<LONG>(texWidth),
                             static_cast<LONG>((i + 1) * lineHeight)};
            DrawTextW(dc, lineBuffer, -1, &lineRect,
                      LabelJustifyFlags(label->justify) | DT_SINGLELINE | DT_BOTTOM | DT_NOCLIP | DT_NOPREFIX);
        }
    }
    else
    {
        UINT flags = LabelJustifyFlags(label->justify) | DT_NOPREFIX;
        RECT rect = {0, 0, static_cast<LONG>(texWidth), static_cast<LONG>(texHeight)};
        if ((flags & DT_VCENTER) && (flags & DT_SINGLELINE))
        {
            flags &= ~(DT_VCENTER | DT_BOTTOM);
            flags |= DT_TOP;
            LONG top = (static_cast<LONG>(texHeight) - metrics.tmHeight) / 2;
            rect.top = top;
            rect.bottom = top + static_cast<LONG>(texHeight);
        }
        DrawTextW(dc, label->text, -1, &rect, flags);
    }
    GdiFlush();
    IDirect3DTexture9* texture = 0;
    HRESULT hr = g_pRenderManager->device->CreateTexture(texWidth, texHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
                                                         &texture, 0);
    if (SUCCEEDED(hr) && texture)
    {
        D3DLOCKED_RECT locked;
        if (SUCCEEDED(texture->LockRect(0, &locked, 0, 0)))
        {
            const unsigned char* source = static_cast<const unsigned char*>(pixels);
            unsigned char* target = static_cast<unsigned char*>(locked.pBits);
            for (unsigned int y = 0; y < texHeight; ++y)
            {
                const unsigned char* srcRow = source + y * texWidth * 4;
                DWORD* dstRow = reinterpret_cast<DWORD*>(target + y * locked.Pitch);
                for (unsigned int x = 0; x < texWidth; ++x)
                {
                    unsigned int g = srcRow[x * 4 + 1];
                    unsigned int a = (g * g + 127) / 255;
                    dstRow[x] = D3DCOLOR_ARGB(a, g, g, g);
                }
            }
            texture->UnlockRect(0);
        }
        else
        {
            texture->Release();
            texture = 0;
        }
    }
    else
    {
        texture = 0;
    }
    if (oldFont)
        SelectObject(dc, oldFont);
    if (font)
        DeleteObject(font);
    SelectObject(dc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(dc);
    return texture;
}
}

NodeLabel::NodeLabel()
{
    types.Add(LabelNode);
    font = -1;
    justify = 2;
    text = 0;
    textCapacity = 0;
    textWidth = 0;
    textHeight = 0;
    textSheet = 0;
    sheetWidth = 0;
    sheetHeight = 0;
    textDirty = true;
    wrappedLineCount = 0;
    wrappedWidth = 0;
    SetText(L"", 1);
}

NodeLabel::~NodeLabel()
{
    delete[] text;
    text = 0;
    if (textSheet)
    {
        textSheet->Release();
        textSheet = 0;
    }
}

NodeNumber::NodeNumber() {}

NodeNumber::~NodeNumber() {}

bool NodeNumber::Load(const XmlNode* xml)
{
    (void)xml;
    return true;
}

bool NodeLabel::Load(const XmlNode* xml)
{
    return NodeSprite::Load(xml);
}

void NodeLabel::UpdateZero()
{
    NodeSprite::UpdateZero();
    if (static_cast<unsigned int>(width) != sheetWidth || height != sheetHeight)
        textDirty = true;
}

void NodeLabel::HandleEvent(Event* event)
{
    NodeBase::HandleEvent(event);
    if (event && event->type == 0x17)
        SetAccessible(true, 0x29);
}

unsigned int NodeLabel::GetAccessState()
{
    return NodeBase::GetAccessState() | 0x40;
}

const wchar_t* NodeLabel::GetAccessValue() const
{
    return text;
}

void NodeLabel::Render(unsigned int layer)
{
    if (visible && g_pRenderManager && !g_pRenderManager->suppressSprites && renderLayer == layer && alpha &&
        g_pRenderManager->device)
    {
        if (textDirty || !textSheet || sheetWidth != static_cast<unsigned int>(width) || sheetHeight != height)
        {
            if (textSheet)
            {
                textSheet->Release();
                textSheet = 0;
            }
            sheetWidth = static_cast<unsigned int>(width);
            sheetHeight = height;
            textDirty = false;
            textSheet = BuildLabelTexture(this, sheetWidth, sheetHeight);
        }
        if (textSheet)
        {
            OberEngine::DrawTextureQuad(*g_pRenderManager->device, *textSheet, left, top, right, bottom, alpha, color,
                                        layoutRotation, upperLeft);
        }
    }
    if (visible)
        NodeBase::Render(layer);
}

void NodeLabel::SetFont(unsigned int value)
{
    if (font != static_cast<int>(value))
    {
        font = static_cast<int>(value);
        textDirty = true;
        if (g_pRenderManager)
            g_pRenderManager->MarkSceneDirty();
    }
}

void NodeLabel::SetJustify(int value)
{
    if (justify != value)
    {
        justify = value;
        textDirty = true;
        if (g_pRenderManager)
            g_pRenderManager->MarkSceneDirty();
    }
}

void NodeLabel::GetTextSize(unsigned int* width, unsigned int* height) const
{
    MeasureLabelText(this, width, height);
}

void NodeLabel::GetTextWrappedHeight(unsigned int width, unsigned int* outHeight, unsigned int* outWidth)
{
    if (outHeight)
        *outHeight = 0;
    if (outWidth)
        *outWidth = 0;
    if (!text || !text[0] || !width)
        return;
    HDC dc = CreateCompatibleDC(0);
    if (!dc)
        return;
    HFONT font = CreateLabelFont(static_cast<unsigned int>(this->font));
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : 0;
    unsigned int measureWidth = width;
    if (g_bDoubleDPI)
        measureWidth *= 2;
    TEXTMETRICW metrics = {};
    GetTextMetricsW(dc, &metrics);
    WrappedLine lines[32];
    const unsigned int lineCount = WrapLabelText(dc, text, static_cast<int>(measureWidth), lines, 32);
    if (lineCount)
    {
        wrappedLineCount = lineCount;
        wrappedWidth = width;
        unsigned int wrappedHeight =
            lineCount * static_cast<unsigned int>(metrics.tmHeight + metrics.tmExternalLeading);
        if (g_bDoubleDPI)
            wrappedHeight >>= 1;
        if (outHeight)
            *outHeight = wrappedHeight;
        if (outWidth)
            *outWidth = width;
    }
    if (oldFont)
        SelectObject(dc, oldFont);
    if (font)
        DeleteObject(font);
    DeleteDC(dc);
}

void NodeLabel::SetText(const wchar_t* source)
{
    if (!source)
    {
        SetText(L"", 1);
        return;
    }
    SetText(source, static_cast<unsigned int>(wcslen(source)) + 1);
}

void NodeLabel::SetText(const wchar_t* source, unsigned int length)
{
    if (!source)
        return;
    const wchar_t* input = source;
    wchar_t* localized = 0;
    const wchar_t* copySource = input;
    unsigned int copyLength = length;
    if (input[0] == L'|')
    {
        localized = LocalizeMessage(input, length);
        if (localized)
        {
            copySource = localized;
            copyLength = static_cast<unsigned int>(wcslen(localized)) + 1;
        }
    }
    if (!copyLength)
        copyLength = 1;
    if (textCapacity < copyLength || !text)
    {
        delete[] text;
        text = new wchar_t[copyLength];
        textCapacity = text ? copyLength : 0;
    }
    if (text)
    {
        wcsncpy_s(text, textCapacity, copySource, _TRUNCATE);
        text[textCapacity - 1] = 0;
    }
    if (localized)
        LocalFree(localized);
    wrappedLineCount = 0;
    wrappedWidth = 0;
    textDirty = true;
    if (g_pRenderManager)
        g_pRenderManager->MarkSceneDirty();
}

unsigned int NodeSprite::GetCurrentMaxFrames() const
{
    if (animationIndex == -1)
        return 0;
    return animations[animationIndex].frameCount;
}

void NodeSprite::SetAlpha(int value)
{
    if (value != alpha)
    {
        alpha = value;
        g_pRenderManager->MarkSceneDirty();
    }
}

__declspec(noinline) void NodeSprite::SetAnimation(unsigned int animation, bool resetTime, bool resetFrame)
{
    if (animation >= animationCount)
        return;

    bool changed = animationIndex != static_cast<int>(animation);
    animationIndex = static_cast<int>(animation);
    if (resetTime)
    {
        changed = changed || animationTime > 0.000001f;
        animationTime = 0.0f;
    }
    if (resetFrame)
    {
        changed = changed || currentFrame != 0;
        currentFrame = 0;
    }
    if (changed && g_pRenderManager)
        g_pRenderManager->MarkSceneDirty();
}

void NodeSprite::SetFPS(unsigned int fps)
{
    secondsPerFrame = fps ? 1.0 / fps : 1.0e11f;
}
